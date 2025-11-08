/*
 * EMS4000 MEMS Sensor Data Acquisition
 * 
 * This application reads data from three I2C sensors:
 * - Accelerometer
 * - Temperature/Humidity sensor
 * - Pressure sensor
 * 
 * Data is sampled once per second for 5 minutes (300 samples)
 * and printed to the console in CSV format.
 */

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/drivers/i2c.h>
#include <stdio.h>

/* Sensor device pointers - update these based on your device tree */
#define ACCEL_NODE DT_NODELABEL(adxl345)
#define TEMP_HUM_NODE DT_NODELABEL(sht3xd)
#define PRESSURE_NODE DT_NODELABEL(bmp280)

/* Sampling configuration */
#define SAMPLE_INTERVAL_MS 1000  /* 1 second */
#define TOTAL_SAMPLES 300        /* 5 minutes */

/* Thread stack size */
#define STACK_SIZE 2048

/* Function prototypes */
static void sensor_read_thread(void *, void *, void *);
static int read_accelerometer(const struct device *dev);
static int read_temp_humidity(const struct device *dev);
static int read_pressure(const struct device *dev);

/* Define thread */
K_THREAD_DEFINE(sensor_thread_id, STACK_SIZE,
                sensor_read_thread, NULL, NULL, NULL,
                7, 0, 0);

int main(void)
{
    printk("\n=== EMS4000 MEMS Sensor Data Acquisition ===\n");
    printk("Board: STM32 Nucleo-F401RE\n");
    printk("RTOS: Zephyr %s\n", KERNEL_VERSION_STRING);
    printk("Sampling: 1 Hz for 5 minutes (300 samples)\n\n");
    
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
    const struct device *temp_hum_dev = NULL;
    const struct device *pressure_dev = NULL;
    
    /* Get sensor devices */
#if DT_NODE_EXISTS(ACCEL_NODE)
    accel_dev = DEVICE_DT_GET(ACCEL_NODE);
    if (!device_is_ready(accel_dev)) {
        printk("ERROR: Accelerometer device not ready\n");
        accel_dev = NULL;
    }
#endif

#if DT_NODE_EXISTS(TEMP_HUM_NODE)
    temp_hum_dev = DEVICE_DT_GET(TEMP_HUM_NODE);
    if (!device_is_ready(temp_hum_dev)) {
        printk("ERROR: Temperature/Humidity device not ready\n");
        temp_hum_dev = NULL;
    }
#endif

#if DT_NODE_EXISTS(PRESSURE_NODE)
    pressure_dev = DEVICE_DT_GET(PRESSURE_NODE);
    if (!device_is_ready(pressure_dev)) {
        printk("ERROR: Pressure device not ready\n");
        pressure_dev = NULL;
    }
#endif
    
    /* Main sampling loop */
    for (int sample = 0; sample < TOTAL_SAMPLES; sample++) {
        uint32_t timestamp = k_uptime_get_32();
        
        /* Start CSV line with timestamp */
        printk("%u,", timestamp);
        
        /* Read accelerometer */
        if (accel_dev != NULL) {
            read_accelerometer(accel_dev);
        } else {
            printk("0.0,0.0,0.0,");
        }
        
        /* Read temperature/humidity */
        if (temp_hum_dev != NULL) {
            read_temp_humidity(temp_hum_dev);
        } else {
            printk("0.0,0.0,");
        }
        
        /* Read pressure */
        if (pressure_dev != NULL) {
            read_pressure(pressure_dev);
        } else {
            printk("0.0");
        }
        
        printk("\n");
        
        /* Wait for next sample */
        k_msleep(SAMPLE_INTERVAL_MS);
    }
    
    printk("\n=== Data acquisition complete ===\n");
}

static int read_accelerometer(const struct device *dev)
{
    struct sensor_value accel[3];
    int ret;
    
    ret = sensor_sample_fetch(dev);
    if (ret < 0) {
        printk("0.0,0.0,0.0,");
        return ret;
    }
    
    sensor_channel_get(dev, SENSOR_CHAN_ACCEL_XYZ, accel);
    
    /* Print X, Y, Z acceleration in m/s^2 */
    printk("%.2f,%.2f,%.2f,",
           sensor_value_to_double(&accel[0]),
           sensor_value_to_double(&accel[1]),
           sensor_value_to_double(&accel[2]));
    
    return 0;
}

static int read_temp_humidity(const struct device *dev)
{
    struct sensor_value temp, humidity;
    int ret;
    
    ret = sensor_sample_fetch(dev);
    if (ret < 0) {
        printk("0.0,0.0,");
        return ret;
    }
    
    sensor_channel_get(dev, SENSOR_CHAN_AMBIENT_TEMP, &temp);
    sensor_channel_get(dev, SENSOR_CHAN_HUMIDITY, &humidity);
    
    /* Print temperature in °C and humidity in % */
    printk("%.2f,%.2f,",
           sensor_value_to_double(&temp),
           sensor_value_to_double(&humidity));
    
    return 0;
}

static int read_pressure(const struct device *dev)
{
    struct sensor_value pressure;
    int ret;
    
    ret = sensor_sample_fetch(dev);
    if (ret < 0) {
        printk("0.0");
        return ret;
    }
    
    sensor_channel_get(dev, SENSOR_CHAN_PRESS, &pressure);
    
    /* Print pressure in kPa */
    printk("%.2f", sensor_value_to_double(&pressure));
    
    return 0;
}
