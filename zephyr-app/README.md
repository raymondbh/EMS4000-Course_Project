# Zephyr Sensor Acquisition Application

This is a Zephyr RTOS application for reading data from three I2C MEMS sensors.

## Quick Start

### Using PowerShell Scripts (Easiest)

From the Project directory:

```powershell
# Build the application
.\build.ps1

# Build and flash
.\build.ps1 flash

# Clean build
.\build.ps1 clean

# Rebuild everything
.\build.ps1 rebuild

# Quick flash script
.\flash.ps1

# Rebuild and flash
.\flash.ps1 -Rebuild
```

### Manual Build Commands

```powershell
# Set Zephyr base
$env:ZEPHYR_BASE = "C:\Users\raymond\Documents\fag\EMS4000\zephyrproject\zephyr"

# Navigate to zephyr workspace
cd C:\Users\raymond\Documents\fag\EMS4000\zephyrproject

# Build
west build -b nucleo_f401re ..\Project\zephyr-app

# Flash
west flash

# Clean
west build -t pristine
```

## Application Details

- **Target Board:** STM32 Nucleo-F401RE
- **Sensors:** 3x I2C MEMS sensors (accelerometer, temp/humidity, pressure)
- **Sampling Rate:** 1 Hz
- **Duration:** 5 minutes (300 samples)
- **Output:** CSV format via UART (115200 baud)

## Configuration Files

- `CMakeLists.txt` - Build configuration
- `prj.conf` - Project configuration (enables I2C, sensors, logging)
- `boards/nucleo_f401re.overlay` - Device tree overlay for sensor definitions
- `src/main.c` - Main application code

## Customizing for Your Sensors

Edit `boards/nucleo_f401re.overlay` and update the sensor definitions:

```dts
&i2c1 {
    status = "okay";
    
    your_sensor: your_sensor@XX {
        compatible = "manufacturer,model";
        reg = <0xXX>;  // I2C address
        status = "okay";
    };
};
```

Then update the node labels in `src/main.c`:

```c
#define ACCEL_NODE DT_NODELABEL(your_sensor)
```

## Supported Sensors (examples)

Check Zephyr documentation for full list of supported sensors:
https://docs.zephyrproject.org/latest/hardware/peripherals/sensor.html

Common compatible strings:
- `adi,adxl345` - ADXL345 accelerometer
- `st,lis2dh` - LIS2DH accelerometer
- `invensense,mpu6050` - MPU6050 IMU
- `sensirion,sht3xd` - SHT3x temp/humidity
- `ti,hdc1080` - HDC1080 temp/humidity
- `bosch,bmp280` - BMP280 pressure
- `bosch,bmp388` - BMP388 pressure
- `st,lps22hb` - LPS22HB pressure

## Output Format

```csv
Timestamp,AccelX,AccelY,AccelZ,Temperature,Humidity,Pressure
1000,0.12,-0.05,9.81,22.34,45.67,101.32
2000,0.15,-0.03,9.79,22.35,45.65,101.31
...
```

## Troubleshooting

### Sensor not found
- Check I2C wiring (SDA: PB9, SCL: PB8)
- Verify I2C address matches your sensor
- Check sensor is powered (3.3V)

### Build errors
- Ensure ZEPHYR_BASE is set correctly
- Run `west update` in zephyrproject directory
- Check sensor compatible string is supported in Zephyr

### Flash errors
- Ensure ST-LINK drivers are installed
- Check USB cable connection
- Try pressing reset button on Nucleo board
