/*
 * EMS4000 MEMS Sensor Data Acquisition
 * Raw I2C approach: BMP280 + AHT20
 *
 * Sensors:
 * - BMP280 Pressure Sensor (I2C raw, 0x77) - Pressure & Temperature
 * - AHT20 Temperature/Humidity (I2C raw, 0x38)
 *
 * Samples at 1 Hz for 5 minutes (300 samples)
 * Outputs CSV format to UART console
 */

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/i2c.h>
#include <stdio.h>
#include <stdlib.h>

/* Device nodes */
#define I2C1_NODE DT_NODELABEL(i2c1)

/* AHT20 Configuration */
#define AHT20_ADDR 0x38
#define AHT20_CMD_INIT       0xBE  /* Initialization command */
#define AHT20_CMD_TRIGGER    0xAC  /* Trigger measurement */
#define AHT20_CMD_SOFTRESET  0xBA  /* Soft reset */
#define AHT20_STATUS_BUSY    0x80  /* Busy bit in status byte */
#define AHT20_STATUS_CALIBRATED 0x08  /* Calibration bit */

/* BMP280 Configuration */
#define BMP280_ADDR 0x77
#define BMP280_REG_ID        0xD0
#define BMP280_REG_CTRL_MEAS 0xF4
#define BMP280_REG_CONFIG    0xF5
#define BMP280_REG_CALIB     0x88
#define BMP280_REG_PRESS_MSB 0xF7

/* Sampling configuration */
#define SAMPLE_INTERVAL_MS 1000

/* BMP280 calibration data */
struct bmp280_calib {
    uint16_t dig_T1;
    int16_t  dig_T2;
    int16_t  dig_T3;
    uint16_t dig_P1;
    int16_t  dig_P2;
    int16_t  dig_P3;
    int16_t  dig_P4;
    int16_t  dig_P5;
    int16_t  dig_P6;
    int16_t  dig_P7;
    int16_t  dig_P8;
    int16_t  dig_P9;
};

static struct bmp280_calib calib;
static int32_t t_fine; /* Fine temperature for pressure compensation */

/* Read BMP280 calibration data */
static int bmp280_read_calibration(const struct device *i2c_dev)
{
    uint8_t calib_data[24];
    int ret;

    ret = i2c_burst_read(i2c_dev, BMP280_ADDR, BMP280_REG_CALIB, calib_data, 24);
    if (ret < 0) {
        return ret;
    }

    calib.dig_T1 = (calib_data[1] << 8) | calib_data[0];
    calib.dig_T2 = (calib_data[3] << 8) | calib_data[2];
    calib.dig_T3 = (calib_data[5] << 8) | calib_data[4];
    calib.dig_P1 = (calib_data[7] << 8) | calib_data[6];
    calib.dig_P2 = (calib_data[9] << 8) | calib_data[8];
    calib.dig_P3 = (calib_data[11] << 8) | calib_data[10];
    calib.dig_P4 = (calib_data[13] << 8) | calib_data[12];
    calib.dig_P5 = (calib_data[15] << 8) | calib_data[14];
    calib.dig_P6 = (calib_data[17] << 8) | calib_data[16];
    calib.dig_P7 = (calib_data[19] << 8) | calib_data[18];
    calib.dig_P8 = (calib_data[21] << 8) | calib_data[20];
    calib.dig_P9 = (calib_data[23] << 8) | calib_data[22];

    return 0;
}

/* Compensate temperature (returns degrees C * 100) */
static int32_t bmp280_compensate_temp(int32_t adc_T)
{
    int32_t var1, var2, T;

    var1 = ((((adc_T >> 3) - ((int32_t)calib.dig_T1 << 1))) * ((int32_t)calib.dig_T2)) >> 11;
    var2 = (((((adc_T >> 4) - ((int32_t)calib.dig_T1)) * ((adc_T >> 4) - ((int32_t)calib.dig_T1))) >> 12) * ((int32_t)calib.dig_T3)) >> 14;
    t_fine = var1 + var2;
    T = (t_fine * 5 + 128) >> 8;
    
    return T;
}

/* Compensate pressure (returns Pa) */
static uint32_t bmp280_compensate_press(int32_t adc_P)
{
    int64_t var1, var2, p;

    var1 = ((int64_t)t_fine) - 128000;
    var2 = var1 * var1 * (int64_t)calib.dig_P6;
    var2 = var2 + ((var1 * (int64_t)calib.dig_P5) << 17);
    var2 = var2 + (((int64_t)calib.dig_P4) << 35);
    var1 = ((var1 * var1 * (int64_t)calib.dig_P3) >> 8) + ((var1 * (int64_t)calib.dig_P2) << 12);
    var1 = (((((int64_t)1) << 47) + var1)) * ((int64_t)calib.dig_P1) >> 33;

    if (var1 == 0) {
        return 0;
    }

    p = 1048576 - adc_P;
    p = (((p << 31) - var2) * 3125) / var1;
    var1 = (((int64_t)calib.dig_P9) * (p >> 13) * (p >> 13)) >> 25;
    var2 = (((int64_t)calib.dig_P8) * p) >> 19;
    p = ((p + var1 + var2) >> 8) + (((int64_t)calib.dig_P7) << 4);

    return (uint32_t)(p >> 8);
}

/* Read BMP280 data */
static int read_bmp280(const struct device *i2c_dev, int32_t *pressure, int32_t *temperature)
{
    uint8_t data[6];
    int ret;

    ret = i2c_burst_read(i2c_dev, BMP280_ADDR, BMP280_REG_PRESS_MSB, data, 6);
    if (ret < 0) {
        return ret;
    }

    int32_t adc_P = (data[0] << 12) | (data[1] << 4) | (data[2] >> 4);
    int32_t adc_T = (data[3] << 12) | (data[4] << 4) | (data[5] >> 4);

    *temperature = bmp280_compensate_temp(adc_T);
    *pressure = bmp280_compensate_press(adc_P);

    return 0;
}

/* AHT20 Initialization */
static int aht20_init(const struct device *i2c_dev)
{
    uint8_t cmd[3];
    int ret;

    /* Soft reset */
    cmd[0] = AHT20_CMD_SOFTRESET;
    ret = i2c_write(i2c_dev, cmd, 1, AHT20_ADDR);
    if (ret < 0) {
        return ret;
    }
    k_msleep(20);  /* Wait for reset */

    /* Initialize sensor */
    cmd[0] = AHT20_CMD_INIT;
    cmd[1] = 0x08;  /* Calibration enable */
    cmd[2] = 0x00;
    ret = i2c_write(i2c_dev, cmd, 3, AHT20_ADDR);
    if (ret < 0) {
        return ret;
    }
    k_msleep(10);  /* Wait for initialization */

    /* Read status to verify calibration */
    uint8_t status;
    ret = i2c_read(i2c_dev, &status, 1, AHT20_ADDR);
    if (ret < 0) {
        return ret;
    }

    if (!(status & AHT20_STATUS_CALIBRATED)) {
        printk("WARNING: AHT20 not calibrated (status=0x%02X)\n", status);
        return -EIO;
    }

    return 0;
}

/* Read AHT20 temperature and humidity */
static int read_aht20(const struct device *i2c_dev, int32_t *temp, int32_t *humidity)
{
    uint8_t cmd[3];
    uint8_t data[7];
    int ret;
    uint32_t raw_temp, raw_hum;

    /* Trigger measurement */
    cmd[0] = AHT20_CMD_TRIGGER;
    cmd[1] = 0x33;  /* Data acquisition parameters */
    cmd[2] = 0x00;
    ret = i2c_write(i2c_dev, cmd, 3, AHT20_ADDR);
    if (ret < 0) {
        return ret;
    }

    /* Wait for measurement (max 80ms) */
    k_msleep(80);

    /* Read status + data (7 bytes total) */
    ret = i2c_read(i2c_dev, data, 7, AHT20_ADDR);
    if (ret < 0) {
        return ret;
    }

    /* Check if busy */
    if (data[0] & AHT20_STATUS_BUSY) {
        printk("DEBUG: AHT20 still busy\n");
        return -EBUSY;
    }

    /* Extract 20-bit humidity value (bits 12-31 of data bytes 1-5) */
    raw_hum = ((uint32_t)data[1] << 12) | ((uint32_t)data[2] << 4) | ((data[3] >> 4) & 0x0F);
    
    /* Extract 20-bit temperature value (bits 0-19 of data bytes 3-5) */
    raw_temp = (((uint32_t)data[3] & 0x0F) << 16) | ((uint32_t)data[4] << 8) | data[5];

    /* Convert to actual values
     * Humidity (%) = (raw / 2^20) * 100
     * Temperature (°C) = (raw / 2^20) * 200 - 50
     * We return values * 100 for 2 decimal precision
     */
    *humidity = (int32_t)((raw_hum * 10000ULL) / 1048576);  /* % * 100 */
    *temp = (int32_t)(((raw_temp * 20000ULL) / 1048576) - 5000);  /* °C * 100 */

    return 0;
}

/* Main sensor thread */
static void sensor_read_thread(void *arg1, void *arg2, void *arg3)
{
    const struct device *i2c_dev;
    int32_t pressure, bmp_temp, dht_temp, humidity;
    int ret;
    bool bmp280_ok = false;

    /* Initialize I2C for BMP280 */
    i2c_dev = DEVICE_DT_GET(I2C1_NODE);
    if (device_is_ready(i2c_dev)) {
        uint8_t chip_id_reg = BMP280_REG_ID;
        uint8_t chip_id;
        
        /* Read chip ID using write_read */
        ret = i2c_write_read(i2c_dev, BMP280_ADDR, &chip_id_reg, 1, &chip_id, 1);
        if (ret == 0 && chip_id == 0x58) {
            /* Configure BMP280: normal mode, temp x2, press x16 */
            uint8_t ctrl_meas_cmd[2] = {BMP280_REG_CTRL_MEAS, 0x57};
            uint8_t config_cmd[2] = {BMP280_REG_CONFIG, 0x00};
            
            ret = i2c_write(i2c_dev, ctrl_meas_cmd, 2, BMP280_ADDR);
            ret |= i2c_write(i2c_dev, config_cmd, 2, BMP280_ADDR);
            
            /* Read calibration */
            if (bmp280_read_calibration(i2c_dev) == 0) {
                bmp280_ok = true;
                printk("INFO: BMP280 initialized (chip ID: 0x%02X)\n", chip_id);
            }
        } else {
            printk("DEBUG: Chip ID read failed or wrong ID (ret=%d, id=0x%02X)\n", ret, chip_id);
        }
    }
    if (!bmp280_ok) {
        printk("WARNING: BMP280 not available\n");
    }

    /* Initialize AHT20 */
    bool aht20_ok = false;
    ret = aht20_init(i2c_dev);
    if (ret == 0) {
        aht20_ok = true;
        printk("INFO: AHT20 initialized (0x38)\n");
    } else {
        printk("WARNING: AHT20 initialization failed (ret=%d)\n", ret);
    }

    k_sleep(K_MSEC(100)); /* Let sensors stabilize */

    /* Data collection loop - runs continuously */
    while (true) {
        uint32_t timestamp = k_uptime_get_32();

        /* Read BMP280 */
        if (bmp280_ok) {
            ret = read_bmp280(i2c_dev, &pressure, &bmp_temp);
            if (ret < 0) {
                pressure = 0;
                bmp_temp = 0;
            }
        } else {
            pressure = 0;
            bmp_temp = 0;
        }

        /* Read AHT20 */
        if (aht20_ok) {
            ret = read_aht20(i2c_dev, &dht_temp, &humidity);
            if (ret < 0) {
                /* Read failed, reset values */
                dht_temp = 0;
                humidity = 0;
            }
        } else {
            dht_temp = 0;
            humidity = 0;
        }

        /* Print CSV: Timestamp,Pressure,BMP_Temp,AHT_Temp,Humidity */
        printk("%u,%d.%02d,%d.%02d,%d.%02d,%d.%02d\n",
               timestamp,
               pressure / 100, pressure % 100,
               bmp_temp / 100, bmp_temp % 100,
               dht_temp / 100, abs(dht_temp % 100),
               humidity / 100, humidity % 100);

        k_sleep(K_MSEC(SAMPLE_INTERVAL_MS));
    }
}

K_THREAD_DEFINE(sensor_thread_id, 2048,
                sensor_read_thread, NULL, NULL, NULL,
                7, 0, 0);

int main(void)
{
    printk("\n");
    printk("========================================\n");
    printk("EMS4000 MEMS Sensor Data Acquisition\n");
    printk("========================================\n");
    printk("Board: STM32 Nucleo-F401RE\n");
    printk("RTOS: Zephyr RTOS\n");
    printk("Sensors:\n");
    printk("  - BMP280 Pressure Sensor (I2C raw)\n");
    printk("  - AHT20 Temp/Humidity (I2C raw)\n");
    printk("Sampling: 1 Hz continuous\n");
    printk("========================================\n\n");

    printk("Timestamp,Pressure,BMP_Temp,AHT_Temp,Humidity\n");

    return 0;
}
