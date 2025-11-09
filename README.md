# EMS4000 MEMS Sensor Project

**Course:** EMS4000 - Embedded Systems and Sensor Technology  
**Date:** November 2025  
**Instructor:** M. N. Akram  
**Platform:** STM32 Nucleo-F401RE + Zephyr RTOS v4.2.0

---

## 📋 Project Overview

This project implements a dual-sensor MEMS data acquisition system:
- **Sensors:** BMP280 (pressure/temperature) + AHT20 (temperature/humidity)
- **Collection:** 300 samples @ 1 Hz → CSV format
- **Analysis:** Statistical analysis and visualization with Python
- **Documentation:** Technical report following best practices

**Current Status:** ✅ Both sensors working perfectly with raw I2C implementation

---

## 🔧 Hardware

- **MCU:** STM32 Nucleo-F401RE (ARM Cortex-M4 @ 84 MHz)
- **Sensor 1:** BMP280 - Barometric pressure & temperature (I2C @ 0x77)
- **Sensor 2:** AHT20 - Temperature & humidity (I2C @ 0x38)
- **Interface:** I2C1 bus @ 400 kHz (PB8/PB9)
- **Communication:** UART @ 115200 baud (Serial over USB)

---

## 🚀 Quick Start

### Prerequisites
- Git, Python 3.10+, West (`pip install west`)
- GNU ARM Embedded Toolchain 12.2.1
- STM32CubeProgrammer

### Setup & Build

```powershell
# 1. Clone and setup environment
git clone <repo-url>
cd Project
. .\setup_env.ps1

# 2. Initialize West workspace
west init -l .
west update

# 3. Build and flash
cd app
west build -b nucleo_f401re
west flash

# 4. Collect data (300 samples, 5 minutes)
cd ..\scripts
python read_serial.py --port COM3 --baud 115200 --output ../data/sensor_data.csv
```

See **[DEVLOG.md](DEVLOG.md)** for complete development history.

---

## 📊 Data Output

### CSV Format
```
Timestamp,Pressure,BMP_Temp,AHT_Temp,Humidity
132,1004.76,26.88,25.86,42.54
1212,1004.76,26.88,25.85,42.55
2293,1004.76,26.88,25.84,42.53
```

**Fields:**
- `Timestamp`: Milliseconds since boot
- `Pressure`: Atmospheric pressure (hPa)
- `BMP_Temp`: BMP280 temperature (°C)
- `AHT_Temp`: AHT20 temperature (°C)
- `Humidity`: Relative humidity (%)

### Analysis
```powershell
cd analysis
python analyze_data.py
```

Generates:
- Statistical summary (mean, std, min, max)
- Time series plots
- Distribution histograms
- Data quality report

---

## 🏗️ Project Structure

```
Project/
├── west.yml                 # West manifest (Zephyr v4.2.0)
├── setup_env.ps1           # Environment setup script
├── DEVLOG.md               # Development history
├── README.md               # This file
├── app/                    # Firmware application
│   ├── src/
│   │   └── main.c         # Main application (raw I2C implementation)
│   ├── boards/
│   │   └── nucleo_f401re.overlay  # Device tree overlay
│   ├── prj.conf           # Kconfig configuration
│   └── CMakeLists.txt
├── scripts/
│   └── read_serial.py     # Serial data logger
├── analysis/
│   └── analyze_data.py    # Statistical analysis
└── data/
    └── sensor_data.csv    # Collected data
```

---

## 🔬 Technical Implementation

### Sensor Initialization
Both sensors use **raw I2C** implementation (no Zephyr drivers):

**BMP280** (Bosch BME280 family):
- Chip ID: 0x58
- Reads 24-byte calibration from EEPROM (0x88-0x9F)
- Applies Bosch compensation algorithms for pressure/temperature
- Configuration: Normal mode, temp oversampling x2, pressure x16

**AHT20** (Aosong):
- I2C address: 0x38
- Soft reset + calibration initialization
- Trigger measurement: 80ms wait time
- 20-bit ADC for both temperature and humidity
- Temperature range: -40 to +85°C (±0.3°C)
- Humidity range: 0-100% RH (±2%)

### Why Raw I2C?
- **Zephyr DHT driver issue:** Uses `CONFIG_DHT_LOCK_IRQS` which breaks I2C bus
- **No native AHT20 driver:** Not in Zephyr v4.2.0
- **BMP280 vs BME280:** Zephyr driver expects chip ID 0x60, BMP280 has 0x58
- **Solution:** Direct I2C register access provides full control and avoids conflicts

---

## 📚 Original Lab Requirements

### Sensors (as specified):
- **Accelerometer:** MMA7660FC (I2C, 0x4C)
- **Temperature + Humidity:** DHT11 (Digital Pin D3)
- **Pressure:** BMP280 (I2C, 0x76)

### Actual Implementation:
- ~~**Accelerometer:** Not used~~ (focus on pressure/humidity)
- **Temperature + Humidity:** **AHT20** (I2C, 0x38) - discovered via I2C scan
- **Pressure + Temperature:** **BMP280** (I2C, 0x77)

**Note:** The Arduino Sensor Kit sensor labeled for digital connection turned out to be an I2C AHT20, not a DHT11. This was discovered through I2C bus scanning and is actually superior (better accuracy, I2C protocol, no timing issues).

---

## MEMS Sensor Interface Study and Hands-on Practice

## Hardware/Software Components

### Development Board
- **STM32 Nucleo-64 F401RE**
  - STM32F401RE microcontroller (ARM Cortex-M4, 84MHz)
  - Arduino Uno compatible headers
  - ST-LINK/V2-1 debugger/programmer
  - USB connectivity

### RTOS Platform
- **Zephyr RTOS** (v3.x or later)
  - Professional embedded RTOS
  - Device tree based configuration
  - Native I2C driver support
  - POSIX-like API

### Sensors
- **Accelerometer:** MMA7660FC (I2C, 0x4C) - Grove 3-Axis Digital Accelerometer
- **Temperature + Humidity:** DHT11 (Digital Pin D3) - Grove Temperature & Humidity Sensor
- **Pressure:** BMP280 (I2C, 0x76) - Grove Barometric Pressure Sensor

### Software Tools
- **Zephyr SDK** - Toolchain and build system
- **West** - Zephyr's meta-tool
- **Python** - Data analysis and visualization
- **Git** - Version control

---

## Scope of Work

### Setup Steps:
1. Install Zephyr SDK and dependencies
2. Set up West workspace for project
3. Configure device tree for Nucleo-F401RE with I2C sensors
4. Implement sensor drivers using Zephyr I2C API
5. Develop data acquisition application

---

## Lab Project Requirements

### Hardware Connection:
- Connect **three sensor modules:**
  - **Accelerometer (MMA7660FC):** I2C1 bus
  - **Pressure (BMP280):** I2C1 bus  
  - **Temperature/Humidity (DHT11):** Digital pin D3 (PB3)
- **I2C1 pins** on Nucleo-F401RE:
  - SCL: PB8 (Arduino D15, CN9 pin 10)
  - SDA: PB9 (Arduino D14, CN9 pin 9)
  - Pull-up resistors: 4.7kΩ on SDA and SCL (usually built-in on Grove modules)
- **Digital pin D3:** PB3 (CN9 pin 4) for DHT11

### Programming Requirements:
- Develop Zephyr RTOS application to:
  - Initialize I2C bus and sensors
  - Read data from all three sensors **once per second**
  - Send data to UART/USB console using printk() or printf()
  - Use Zephyr threads and timers for periodic sampling
- **Record the data for 5 minutes** (300 samples)
- Save the console output to a text file for analysis

### Data Analysis:
- Plot the data for each measurement value:
  - Acceleration
  - Temperature
  - Humidity
  - Pressure
- Use programming tools: **MATLAB, Python, or other**
- Calculate for each measured quantity:
  - Mean value
  - Standard deviation
  - Histogram/PDF

### Documentation:
- Review data sheets of the three sensors (uploaded on Canvas in the Data sheet subfolder)
- Write a **short report** including:
  - Programming code
  - Issues faced
  - Plots and analysis

---

## Report Outline

### Required Sections:
1. **Functional description** of sensor and hardware modules
2. **Summary of sensor/circuits specification**
3. **Measurement design**
4. **Results presentation**
5. **Conclusion**
6. **References**

### Format:
- Free style, but IEEE Transaction format is recommended for good training

---

## Important Dates

**Report Due:** November 2025
- PDF report from all teams uploaded to Canvas

---

## Resources

### Documentation
- **Zephyr Documentation:** https://docs.zephyrproject.org/
- **STM32 Nucleo-64 F401RE:** https://www.st.com/en/evaluation-tools/nucleo-f401re.html
- **Zephyr I2C API:** https://docs.zephyrproject.org/latest/hardware/peripherals/i2c.html
- **Sensor datasheets:** Available on Canvas (Data sheet subfolder)

### Getting Started
- **Zephyr Getting Started Guide:** https://docs.zephyrproject.org/latest/develop/getting_started/
- **West Workspace Setup:** https://docs.zephyrproject.org/latest/develop/west/index.html
