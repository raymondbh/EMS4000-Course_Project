# EMS4000 Project - September 2025

## MEMS Sensor Interface Study and Hands-on Practice

**Instructor:** M. N. Akram

---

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

### Sensors (I2C Interface)
- **Accelerometer** (e.g., ADXL345, MPU6050, LIS3DH)
- **Temperature + Humidity Sensor** (e.g., SHT31, HDC1080, Si7021)
- **Pressure Sensor** (e.g., BMP280, BMP388, LPS22HB)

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
- Connect **three sensor chips** via I2C:
  - Accelerometer
  - Humidity + Temperature sensor
  - Pressure sensor chip
- Use **I2C serial bus** (I2C1 on Nucleo-F401RE)
- Configure pins in device tree overlay:
  - SCL: PB8 (Arduino D15)
  - SDA: PB9 (Arduino D14)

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
