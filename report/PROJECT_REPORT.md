# EMS4000 Project Report

**Student:** [Your Name]  
**Date:** November 2025  
**Course:** EMS4000 - Electronic Measurement Systems

---

## Abstract

This report presents the design, implementation, and analysis of a MEMS sensor data acquisition system using Zephyr RTOS on an STM32 Nucleo-F401RE development board. Three I2C sensors (accelerometer, temperature/humidity, and pressure) were interfaced to collect environmental and motion data at 1 Hz for 5 minutes. Statistical analysis including mean, standard deviation, and probability distributions are presented.

---

## 1. Introduction

### 1.1 Project Objective
The objective of this project is to develop a real-time sensor data acquisition system using professional embedded development tools and analyze the collected MEMS sensor data.

### 1.2 Hardware Platform
- **Microcontroller:** STM32F401RE (ARM Cortex-M4, 84 MHz)
- **Development Board:** STM32 Nucleo-64 F401RE
- **RTOS:** Zephyr RTOS v3.x
- **Communication:** I2C (100 kHz)

### 1.3 Sensors
1. **Accelerometer:** [Model] - 3-axis acceleration measurement
2. **Temperature/Humidity:** [Model] - Environmental monitoring
3. **Pressure:** [Model] - Barometric pressure measurement

---

## 2. Functional Description

### 2.1 Sensor Specifications

#### Accelerometer
- **Model:** [e.g., ADXL345]
- **Range:** ±2g to ±16g (configurable)
- **Resolution:** [X] bits
- **I2C Address:** 0x53
- **Measurement:** 3-axis acceleration (X, Y, Z)

#### Temperature/Humidity Sensor
- **Model:** [e.g., SHT31]
- **Temperature Range:** -40°C to +125°C
- **Humidity Range:** 0% to 100% RH
- **I2C Address:** 0x44
- **Accuracy:** ±0.3°C, ±2% RH

#### Pressure Sensor
- **Model:** [e.g., BMP280]
- **Pressure Range:** 300 hPa to 1100 hPa
- **Resolution:** [X] Pa
- **I2C Address:** 0x76
- **Additional:** Temperature compensation

### 2.2 Hardware Connection

```
STM32 Nucleo-F401RE
├── I2C1 (PB8 - SCL, PB9 - SDA)
│   ├── Accelerometer (0x53)
│   ├── Temp/Humidity (0x44)
│   └── Pressure (0x76)
└── USB UART (Console output)
```

### 2.3 System Architecture

[Add block diagram showing: MCU → I2C Bus → Sensors, MCU → USB → PC]

---

## 3. Software Design

### 3.1 Zephyr RTOS Configuration

The project uses Zephyr RTOS with the following key configurations:
- I2C driver enabled
- Sensor subsystem enabled
- UART console for data output
- Thread-based architecture

### 3.2 Device Tree Configuration

Device tree overlay configures:
- I2C1 bus at 100 kHz
- Sensor node definitions
- Pin assignments (PB8/PB9)

### 3.3 Application Flow

```
1. System initialization
2. Sensor device binding
3. Thread creation
4. Loop (300 iterations):
   a. Fetch sensor data
   b. Format as CSV
   c. Print to console
   d. Wait 1 second
5. Completion message
```

### 3.4 Code Structure

```c
// Key functions
- main(): Initialize and print header
- sensor_read_thread(): Main sampling loop
- read_accelerometer(): Read 3-axis data
- read_temp_humidity(): Read environmental data
- read_pressure(): Read barometric pressure
```

---

## 4. Measurement Design

### 4.1 Sampling Parameters
- **Sampling Rate:** 1 Hz (1 sample/second)
- **Duration:** 5 minutes (300 samples)
- **Data Format:** CSV (Comma-Separated Values)

### 4.2 Data Collection Procedure
1. Connect Nucleo board via USB
2. Build and flash Zephyr application
3. Open serial terminal (115200 baud)
4. Start data acquisition
5. Save console output to `sensor_data.csv`

### 4.3 Calibration
[Describe any calibration procedures used]

---

## 5. Results

### 5.1 Raw Data
Data was collected successfully for [X] samples. Sample data excerpt:

```
Timestamp,AccelX,AccelY,AccelZ,Temperature,Humidity,Pressure
1000,0.12,-0.05,9.81,22.34,45.67,101.32
2000,0.15,-0.03,9.79,22.35,45.65,101.31
...
```

### 5.2 Statistical Analysis

#### Accelerometer (X-axis)
- Mean: [X.XX] m/s²
- Standard Deviation: [X.XX] m/s²
- Min: [X.XX] m/s²
- Max: [X.XX] m/s²

#### Accelerometer (Y-axis)
- Mean: [X.XX] m/s²
- Standard Deviation: [X.XX] m/s²
- Min: [X.XX] m/s²
- Max: [X.XX] m/s²

#### Accelerometer (Z-axis)
- Mean: [X.XX] m/s²
- Standard Deviation: [X.XX] m/s²
- Min: [X.XX] m/s²
- Max: [X.XX] m/s²

#### Temperature
- Mean: [XX.XX] °C
- Standard Deviation: [X.XX] °C
- Min: [XX.XX] °C
- Max: [XX.XX] °C

#### Humidity
- Mean: [XX.XX] %
- Standard Deviation: [X.XX] %
- Min: [XX.XX] %
- Max: [XX.XX] %

#### Pressure
- Mean: [XXX.XX] kPa
- Standard Deviation: [X.XX] kPa
- Min: [XXX.XX] kPa
- Max: [XXX.XX] kPa

### 5.3 Time Series Plots

![Acceleration Time Series](figures/acceleration_timeseries.png)
*Figure 1: Three-axis accelerometer data over 5 minutes*

![Temperature Time Series](figures/temperature_timeseries.png)
*Figure 2: Temperature measurement over time*

![Humidity Time Series](figures/humidity_timeseries.png)
*Figure 3: Relative humidity measurement over time*

![Pressure Time Series](figures/pressure_timeseries.png)
*Figure 4: Barometric pressure measurement over time*

### 5.4 Histograms and Probability Distributions

![AccelX Histogram](figures/AccelX_histogram.png)
*Figure 5: Histogram and PDF of X-axis acceleration*

![Temperature Histogram](figures/Temperature_histogram.png)
*Figure 6: Histogram and PDF of temperature readings*

[Include additional histogram figures for other channels]

---

## 6. Discussion

### 6.1 Data Quality
[Discuss the quality of collected data, noise levels, stability]

### 6.2 Sensor Performance
[Compare measured values with expected ranges and datasheet specifications]

### 6.3 Issues and Solutions

**Issue 1:** [Describe any problems encountered]
- **Solution:** [How it was resolved]

**Issue 2:** [...]
- **Solution:** [...]

### 6.4 Observations
[Key observations from the data analysis]

---

## 7. Conclusion

This project successfully demonstrated:
1. Integration of multiple I2C sensors with Zephyr RTOS
2. Real-time data acquisition at 1 Hz
3. Professional embedded software development practices
4. Statistical analysis of MEMS sensor data

The system performed reliably over the 5-minute measurement period. Key findings include [summarize main results].

---

## 8. References

1. Zephyr Project Documentation. (2024). *Zephyr RTOS*. https://docs.zephyrproject.org/
2. STMicroelectronics. (2024). *STM32 Nucleo-64 F401RE User Manual*.
3. [Sensor Manufacturer]. *[Sensor Model] Datasheet*.
4. [Add other references]

---

## Appendices

### Appendix A: Source Code
See `zephyr-app/src/main.c` in project repository.

### Appendix B: Build Instructions
```bash
# Set up Zephyr environment
west init -l zephyr-app/
west update
west build -b nucleo_f401re zephyr-app/
west flash
```

### Appendix C: Analysis Code
See `analysis/analyze_data.py` in project repository.

### Appendix D: Complete Statistical Results
[Include full statistical output from Python analysis]
