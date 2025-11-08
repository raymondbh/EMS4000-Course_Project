# EMS4000 MEMS Sensor Project

**Course:** EMS4000 - Embedded Systems and Sensor Technology  
**Date:** November 2025  
**Instructor:** M. N. Akram  
**Platform:** STM32 Nucleo-F401RE + Zephyr RTOS v4.2.0

---

## 📋 Project Overview

This project implements a MEMS sensor data acquisition system:
- **Objective:** Sample BMP280 sensor data (pressure/temperature)
- **Collection:** 300 samples @ 1 Hz → CSV format
- **Analysis:** Statistical analysis and visualization with Python
- **Documentation:** Technical report following best practices

**Current Status:** ✅ Professional West manifest structure implemented, BMP280 functional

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

# 4. Collect data
cd ..\scripts
python read_serial.py
```

See **[DEVLOG.md](DEVLOG.md)** for complete development history.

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
