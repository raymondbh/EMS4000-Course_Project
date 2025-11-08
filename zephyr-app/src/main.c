/*
 * EMS4000 MEMS Sensor Data Acquisition
 * Arduino Sensor Kit with Zephyr RTOS on STM32 Nucleo-F401RE
 * 
 * Sensors:
 * - MMA7660FC Accelerometer (I2C, 0x4C)
 * - BMP280 Pressure Sensor (I2C, 0x76)
 * - DHT11 Temperature/Humidity (Digital pin D3 / PB3)
 * 
 * Samples at 1 Hz for 5 minutes (300 samples)
 * Outputs CSV format to UART console
 */

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/drivers/gpio.h>
#include <stdio.h>

/* Sensor device nodes */
#define ACCEL_NODE DT_NODELABEL(accel)
#define PRESSURE_NODE DT_NODELABEL(pressure)
#define DHT11_NODE DT_PATH(dht11)

/* Sampling configuration */
#define SAMPLE_INTERVAL_MS 1000  /* 1 second */
#define TOTAL_SAMPLES 300        /* 5 minutes */

/* Thread configuration */
#define STACK_SIZE 2048
#define THREAD_PRIORITY 7

/* Function prototypes */
static void sensor_read_thread(void *, void *, void *);
static int read_accelerometer(const struct device *dev, 
                              double *x, double *y, double *z);
static int read_pressure(const struct device *dev, 
                        double *pressure_val, double *temp_val);
static int read_dht11(const struct device *dev,
                     double *temp_val, double *humidity_val);

/* Define thread */
K_THREAD_DEFINE(sensor_thread_id, STACK_SIZE,
                sensor_read_thread, NULL, NULL, NULL,
                THREAD_PRIORITY, 0, 0);

int main(void)
{
    printk("\n");
    printk("========================================\n");
    printk("EMS4000 MEMS Sensor Data Acquisition\n");
    printk("========================================\n");
    printk("Board: STM32 Nucleo-F401RE\n");
    printk("RTOS: Zephyr %s\n", KERNEL_VERSION_STRING);
    printk("Sensors:\n");
    printk("  - MMA7660FC Accelerometer (I2C)\n");
    printk("  - BMP280 Pressure Sensor (I2C)\n");
    printk("  - DHT11 Temp/Humidity (Digital)\n");
    printk("Sampling: 1 Hz for 5 minutes\n");
    printk("========================================\n\n");
    
    /* Wait a moment for sensors to initialize */
    k_msleep(1000);
    
    /* Print CSV header */
    printk("Timestamp,AccelX,AccelY,AccelZ,Temperature,Humidity,Pressure\n");
    
    return 0;
}

static void sensor_read_thread(void *arg1, void *arg2, void *arg3)
{
    ARG_UNUSED(arg1);
    ARG_UNUSED(arg2);
    ARG_UNUSED(arg3);
    
    const struct device *accel_dev = NULL;
    const struct device *pressure_dev = NULL;
    const struct device *dht11_dev = NULL;
    
    /* Get sensor devices */
#if DT_NODE_EXISTS(ACCEL_NODE)
    accel_dev = DEVICE_DT_GET(ACCEL_NODE);
    if (!device_is_ready(accel_dev)) {
        printk("WARNING: Accelerometer (MMA7660FC) not ready\n");
        accel_dev = NULL;
    }
#else
    printk("WARNING: Accelerometer not defined in device tree\n");
#endif

#if DT_NODE_EXISTS(PRESSURE_NODE)
    pressure_dev = DEVICE_DT_GET(PRESSURE_NODE);
    if (!device_is_ready(pressure_dev)) {
        printk("WARNING: Pressure sensor (BMP280) not ready\n");
        pressure_dev = NULL;
    }
#else
    printk("WARNING: Pressure sensor not defined in device tree\n");
#endif

#if DT_NODE_EXISTS(DHT11_NODE)
    dht11_dev = DEVICE_DT_GET(DHT11_NODE);
    if (!device_is_ready(dht11_dev)) {
        printk("WARNING: DHT11 sensor not ready\n");
        dht11_dev = NULL;
    }
#else
    printk("WARNING: DHT11 not defined in device tree\n");
#endif
    
    /* Main sampling loop */
    for (int sample = 0; sample < TOTAL_SAMPLES; sample++) {
        uint32_t timestamp = k_uptime_get_32();
        double accel_x = 0, accel_y = 0, accel_z = 0;
        double temperature = 0, humidity = 0;
        double pressure = 0, press_temp = 0;
        
        /* Read accelerometer */
        if (accel_dev != NULL) {
            read_accelerometer(accel_dev, &accel_x, &accel_y, &accel_z);
        }
        
        /* Read DHT11 (temperature & humidity) */
        if (dht11_dev != NULL) {
            read_dht11(dht11_dev, &temperature, &humidity);
        }
        
        /* Read pressure sensor (also has temperature) */
        if (pressure_dev != NULL) {
            read_pressure(pressure_dev, &pressure, &press_temp);
            /* If DHT11 failed, use pressure sensor temperature */
            if (temperature == 0 && press_temp != 0) {
                temperature = press_temp;
            }
        }
        
        /* Print CSV line: Timestamp,AccelX,AccelY,AccelZ,Temperature,Humidity,Pressure */
        printk("%u,%.3f,%.3f,%.3f,%.2f,%.1f,%.2f\n",
               timestamp,
               accel_x, accel_y, accel_z,
               temperature,
               humidity,
               pressure);
        
        /* Wait for next sample */
        k_msleep(SAMPLE_INTERVAL_MS);
    }
    
    printk("\n========================================\n");
    printk("Data acquisition complete!\n");
    printk("Collected %d samples\n", TOTAL_SAMPLES);
    printk("========================================\n");
}

static int read_accelerometer(const struct device *dev,
                              double *x, double *y, double *z)
{
    struct sensor_value accel[3];
    int ret;
    
    ret = sensor_sample_fetch(dev);
    if (ret < 0) {
        *x = *y = *z = 0.0;
        return ret;
    }
    
    ret = sensor_channel_get(dev, SENSOR_CHAN_ACCEL_XYZ, accel);
    if (ret < 0) {
        *x = *y = *z = 0.0;
        return ret;
    }
    
    /* Convert to m/s² */
    *x = sensor_value_to_double(&accel[0]);
    *y = sensor_value_to_double(&accel[1]);
    *z = sensor_value_to_double(&accel[2]);
    
    return 0;
}

static int read_dht11(const struct device *dev,
                     double *temp_val, double *humidity_val)
{
    struct sensor_value temp, humidity;
    int ret;
    
    ret = sensor_sample_fetch(dev);
    if (ret < 0) {
        *temp_val = *humidity_val = 0.0;
        return ret;
    }
    
    ret = sensor_channel_get(dev, SENSOR_CHAN_AMBIENT_TEMP, &temp);
    if (ret < 0) {
        *temp_val = 0.0;
    } else {
        *temp_val = sensor_value_to_double(&temp);
    }
    
    ret = sensor_channel_get(dev, SENSOR_CHAN_HUMIDITY, &humidity);
    if (ret < 0) {
        *humidity_val = 0.0;
    } else {
        *humidity_val = sensor_value_to_double(&humidity);
    }
    
    return 0;
}

static int read_pressure(const struct device *dev,
                        double *pressure_val, double *temp_val)
{
    struct sensor_value pressure, temp;
    int ret;
    
    ret = sensor_sample_fetch(dev);
    if (ret < 0) {
        *pressure_val = *temp_val = 0.0;
        return ret;
    }
    
    ret = sensor_channel_get(dev, SENSOR_CHAN_PRESS, &pressure);
    if (ret < 0) {
        *pressure_val = 0.0;
    } else {
        /* Convert to kPa */
        *pressure_val = sensor_value_to_double(&pressure);
    }
    
    ret = sensor_channel_get(dev, SENSOR_CHAN_AMBIENT_TEMP, &temp);
    if (ret < 0) {
        *temp_val = 0.0;
    } else {
        *temp_val = sensor_value_to_double(&temp);
    }
    
    return 0;
}
