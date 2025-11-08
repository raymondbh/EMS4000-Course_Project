# EMS4000 Sensor Application

Zephyr RTOS application for MEMS sensor data acquisition.

## Hardware
- Board: STM32 Nucleo-F401RE
- Sensors:
  - BMP280: Pressure & Temperature (I2C @ 0x77)
  - DHT11: Temperature & Humidity (GPIO @ PB3) [currently disabled due to conflict]

## Building

```powershell
# From Project root directory
cd app
west build -b nucleo_f401re
```

## Flashing

```powershell
west flash
```

## Configuration Files
- `prj.conf`: Kconfig settings (I2C, sensors, serial output)
- `boards/nucleo_f401re.overlay`: Device tree overlay (I2C pins)
- `CMakeLists.txt`: Build configuration
