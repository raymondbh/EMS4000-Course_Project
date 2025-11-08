# EMS4000 MEMS Sensor Project - Setup Guide

Complete guide for setting up a MEMS sensor data acquisition system using Zephyr RTOS and STM32 Nucleo-F401RE.

---

## � Project Overview

This guide will help you:
1. Set up Zephyr RTOS development environment
2. Create a Zephyr application for I2C sensor reading
3. Configure device tree for multiple sensors
4. Collect and analyze sensor data
5. Generate statistical analysis and plots
6. Write a professional technical report

**Required Hardware:**
- STM32 Nucleo-64 F401RE development board
- 3x I2C MEMS sensors (accelerometer, temp/humidity, pressure)
- USB cable
- Breadboard and jumper wires

**Required Software:**
- Zephyr RTOS (v3.x or later)
- Python 3.8+
- Git
- CMake, Ninja

---

## 🔧 Step 1: Install Zephyr RTOS

### Windows Installation

#### 1.1 Install Dependencies

**Install Chocolatey** (if not already installed):
```powershell
# Run PowerShell as Administrator
Set-ExecutionPolicy Bypass -Scope Process -Force
[System.Net.ServicePointManager]::SecurityProtocol = [System.Net.ServicePointManager]::SecurityProtocol -bor 3072
iex ((New-Object System.Net.WebClient).DownloadString('https://chocolatey.org/install.ps1'))
```

**Install required tools:**
```powershell
choco install cmake --installargs 'ADD_CMAKE_TO_PATH=System'
choco install ninja gperf python git dtc-msys2 wget 7zip
```

**Install West (Zephyr's meta-tool):**
```powershell
pip install west
```

#### 1.2 Create Zephyr Workspace

```powershell
# Create workspace directory
mkdir C:\zephyr-workspace
cd C:\zephyr-workspace

# Initialize workspace
west init zephyrproject
cd zephyrproject

# Update Zephyr and all modules
west update

# Export Zephyr CMake package
west zephyr-export

# Install Python dependencies
pip install -r zephyr\scripts\requirements.txt
```

#### 1.3 Install Zephyr SDK (Toolchain)

Download from: https://github.com/zephyrproject-rtos/sdk-ng/releases

```powershell
# Extract to C:\zephyr-sdk-<version>
# Run setup script
cd C:\zephyr-sdk-<version>
.\setup.cmd
```

### Linux Installation

```bash
# Install dependencies (Ubuntu/Debian)
sudo apt update
sudo apt install --no-install-recommends git cmake ninja-build gperf \
  ccache dfu-util device-tree-compiler wget \
  python3-dev python3-pip python3-setuptools python3-tk python3-wheel \
  xz-utils file make gcc gcc-multilib g++-multilib libsdl2-dev

# Install West
pip3 install --user west

# Create workspace
mkdir ~/zephyr-workspace
cd ~/zephyr-workspace
west init zephyrproject
cd zephyrproject
west update
west zephyr-export
pip3 install --user -r zephyr/scripts/requirements.txt

# Install Zephyr SDK
cd ~
wget https://github.com/zephyrproject-rtos/sdk-ng/releases/download/v0.16.4/zephyr-sdk-0.16.4_linux-x86_64.tar.xz
tar xvf zephyr-sdk-0.16.4_linux-x86_64.tar.xz
cd zephyr-sdk-0.16.4
./setup.sh
```

### Verify Installation

```bash
west --version
cmake --version
ninja --version
```

---

## 📱 Step 2: Hardware Setup

### 2.1 Identify Sensor I2C Addresses

Use a multimeter or I2C scanner to identify your sensor addresses. Common addresses:

**Accelerometers:**
- ADXL345: 0x53 or 0x1D
- LIS2DH: 0x18 or 0x19
- MPU6050: 0x68 or 0x69

**Temperature/Humidity:**
- SHT31: 0x44 or 0x45
- HDC1080: 0x40
- Si7021: 0x40

**Pressure:**
- BMP280: 0x76 or 0x77
- BMP388: 0x76 or 0x77
- LPS22HB: 0x5C or 0x5D

### 2.2 Wire Sensors to Nucleo-F401RE

STM32 Nucleo-F401RE I2C1 pins:
- **SCL (Clock):** PB8 (Arduino D15, CN9 pin 10)
- **SDA (Data):** PB9 (Arduino D14, CN9 pin 9)

**Wiring diagram:**
```
Nucleo Board          Sensors (all in parallel)
  3.3V (CN7-16) -----> VCC (all sensors)
  GND  (CN7-8)  -----> GND (all sensors)
  PB8  (CN9-10) -----> SCL (all sensors) --[4.7kΩ]--> 3.3V
  PB9  (CN9-9)  -----> SDA (all sensors) --[4.7kΩ]--> 3.3V
```

**Important:**
- I2C requires pull-up resistors (4.7kΩ) on SDA and SCL
- Many sensor breakout boards have built-in pull-ups
- All sensors share the same I2C bus but have unique addresses

---

## 💻 Step 3: Create Zephyr Application

### 3.1 Create Project Structure

```bash
# From zephyrproject directory
cd ~/zephyrproject  # or C:\zephyr-workspace\zephyrproject on Windows
mkdir -p applications/sensor-acquisition
cd applications/sensor-acquisition
```

### 3.2 Create CMakeLists.txt

```cmake
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(sensor_acquisition)

target_sources(app PRIVATE src/main.c)
```

### 3.3 Create prj.conf

```ini
# Logging and console
CONFIG_LOG=y
CONFIG_PRINTK=y
CONFIG_CONSOLE=y
CONFIG_UART_CONSOLE=y

# I2C configuration
CONFIG_I2C=y

# Sensor subsystem
CONFIG_SENSOR=y

# Thread configuration
CONFIG_THREAD_NAME=y
CONFIG_THREAD_STACK_INFO=y

# Standard C library (for floating point printf)
CONFIG_NEWLIB_LIBC=y
CONFIG_NEWLIB_LIBC_FLOAT_PRINTF=y

# Debugging (optional)
CONFIG_DEBUG=y
CONFIG_DEBUG_INFO=y
```

### 3.4 Create Device Tree Overlay

Create `boards/nucleo_f401re.overlay`:

```dts
/*
 * Device tree overlay for sensor configuration
 * Adjust sensor types and addresses based on your hardware
 */

&i2c1 {
    status = "okay";
    clock-frequency = <I2C_BITRATE_STANDARD>; /* 100 kHz */
    
    /* Example: ADXL345 Accelerometer */
    accel: adxl345@53 {
        compatible = "adi,adxl345";
        reg = <0x53>;
        status = "okay";
    };
    
    /* Example: SHT31 Temperature/Humidity */
    temp_hum: sht3xd@44 {
        compatible = "sensirion,sht3xd";
        reg = <0x44>;
        status = "okay";
    };
    
    /* Example: BMP280 Pressure */
    pressure: bmp280@76 {
        compatible = "bosch,bmp280";
        reg = <0x76>;
        status = "okay";
    };
};

/* 
 * IMPORTANT: Replace the compatible strings and addresses
 * with your actual sensors. Check Zephyr documentation:
 * https://docs.zephyrproject.org/latest/hardware/peripherals/sensor.html
 */
```

### 3.5 Create Main Application

Create `src/main.c` with sensor reading logic:

```c
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <stdio.h>

/* Update these to match your device tree labels */
#define ACCEL_NODE DT_NODELABEL(accel)
#define TEMP_HUM_NODE DT_NODELABEL(temp_hum)
#define PRESSURE_NODE DT_NODELABEL(pressure)

#define SAMPLE_INTERVAL_MS 1000  /* 1 Hz */
#define TOTAL_SAMPLES 300        /* 5 minutes */

void main(void)
{
    printk("=== Sensor Data Acquisition ===\n");
    printk("Timestamp,AccelX,AccelY,AccelZ,Temperature,Humidity,Pressure\n");
    
    /* Get sensor devices */
    const struct device *accel = DEVICE_DT_GET(ACCEL_NODE);
    const struct device *temp_hum = DEVICE_DT_GET(TEMP_HUM_NODE);
    const struct device *pressure_dev = DEVICE_DT_GET(PRESSURE_NODE);
    
    /* Check devices are ready */
    if (!device_is_ready(accel) || 
        !device_is_ready(temp_hum) || 
        !device_is_ready(pressure_dev)) {
        printk("ERROR: One or more sensors not ready\n");
        return;
    }
    
    /* Main sampling loop */
    for (int i = 0; i < TOTAL_SAMPLES; i++) {
        struct sensor_value accel_xyz[3], temp, hum, press;
        
        uint32_t timestamp = k_uptime_get_32();
        
        /* Read sensors */
        sensor_sample_fetch(accel);
        sensor_channel_get(accel, SENSOR_CHAN_ACCEL_XYZ, accel_xyz);
        
        sensor_sample_fetch(temp_hum);
        sensor_channel_get(temp_hum, SENSOR_CHAN_AMBIENT_TEMP, &temp);
        sensor_channel_get(temp_hum, SENSOR_CHAN_HUMIDITY, &hum);
        
        sensor_sample_fetch(pressure_dev);
        sensor_channel_get(pressure_dev, SENSOR_CHAN_PRESS, &press);
        
        /* Print CSV line */
        printk("%u,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f\n",
               timestamp,
               sensor_value_to_double(&accel_xyz[0]),
               sensor_value_to_double(&accel_xyz[1]),
               sensor_value_to_double(&accel_xyz[2]),
               sensor_value_to_double(&temp),
               sensor_value_to_double(&hum),
               sensor_value_to_double(&press));
        
        k_msleep(SAMPLE_INTERVAL_MS);
    }
    
    printk("=== Data acquisition complete ===\n");
}
```

---

## � Step 4: Build and Flash

### 4.1 Build the Application

```bash
# From zephyrproject directory
cd ~/zephyrproject  # or C:\zephyr-workspace\zephyrproject

# Build
west build -b nucleo_f401re applications/sensor-acquisition

# Clean build (if needed)
west build -t pristine
```

### 4.2 Flash to Nucleo Board

```bash
# Connect Nucleo board via USB
# Flash the application
west flash

# If flash fails, try specifying the runner
west flash --runner openocd
```

### 4.3 View Serial Output

**Windows (PowerShell):**
```powershell
# Find COM port
mode
# Look for "STMicroelectronics STLink Virtual COM Port (COMX)"

# Use PuTTY, TeraTerm, or built-in serial monitor
# Settings: 115200 baud, 8N1
```

**Linux:**
```bash
# Find device (usually /dev/ttyACM0)
ls /dev/ttyACM*

# Use screen
screen /dev/ttyACM0 115200

# Or minicom
minicom -D /dev/ttyACM0 -b 115200
```

**VS Code (any platform):**
- Install "Serial Monitor" extension
- Click serial port icon in status bar
- Select port and set baud rate: 115200

---

## 📊 Step 5: Collect Data

### 5.1 Start Data Collection

1. Connect Nucleo board
2. Flash application
3. Open serial terminal (115200 baud)
4. Application will print CSV header and start sampling

### 5.2 Save Data to File

**Method 1: Copy-paste**
- Let it run for 5 minutes
- Copy all output
- Paste into text editor
- Save as `sensor_data.csv`

**Method 2: Log to file (Linux/Mac)**
```bash
screen -L -Logfile sensor_data.txt /dev/ttyACM0 115200
# Press Ctrl+A then Ctrl+D to detach
# Wait 5 minutes
# screen -r to reattach
# Ctrl+C to stop
```

**Method 3: Redirect output**
```bash
west attach > sensor_data.csv
# Wait 5 minutes, then Ctrl+C
```

### 5.3 Verify Data

Check that you have:
- CSV header line
- ~300 data lines (5 minutes × 60 seconds / 1 sample per second)
- All columns populated with numbers

---

## 📈 Step 6: Data Analysis with Python

### 6.1 Setup Python Environment

```bash
# Create virtual environment (recommended)
python -m venv venv

# Activate (Windows)
.\venv\Scripts\activate

# Activate (Linux/Mac)
source venv/bin/activate

# Install dependencies
pip install numpy pandas matplotlib scipy
```

### 6.2 Create Analysis Script

Create `analyze_data.py`:

```python
import pandas as pd
import numpy as np
import matplotlib.pyplot as plt

# Load data
data = pd.read_csv('sensor_data.csv')

# Calculate statistics
print("=== Statistics ===")
for column in data.columns[1:]:  # Skip Timestamp
    print(f"\n{column}:")
    print(f"  Mean: {data[column].mean():.4f}")
    print(f"  Std:  {data[column].std():.4f}")
    print(f"  Min:  {data[column].min():.4f}")
    print(f"  Max:  {data[column].max():.4f}")

# Plot time series
fig, axes = plt.subplots(4, 1, figsize=(12, 10))

# Acceleration
data[['AccelX', 'AccelY', 'AccelZ']].plot(ax=axes[0])
axes[0].set_title('Acceleration')
axes[0].set_ylabel('m/s²')

# Temperature
data['Temperature'].plot(ax=axes[1], color='red')
axes[1].set_title('Temperature')
axes[1].set_ylabel('°C')

# Humidity
data['Humidity'].plot(ax=axes[2], color='blue')
axes[2].set_title('Humidity')
axes[2].set_ylabel('%')

# Pressure
data['Pressure'].plot(ax=axes[3], color='green')
axes[3].set_title('Pressure')
axes[3].set_ylabel('kPa')
axes[3].set_xlabel('Sample')

plt.tight_layout()
plt.savefig('timeseries.png', dpi=300)
print("\nSaved: timeseries.png")

# Plot histograms
fig, axes = plt.subplots(2, 3, figsize=(15, 8))
axes = axes.flatten()

for i, column in enumerate(data.columns[1:]):
    data[column].hist(bins=30, ax=axes[i], edgecolor='black')
    axes[i].set_title(f'{column} Histogram')
    axes[i].axvline(data[column].mean(), color='red', 
                    linestyle='--', label='Mean')
    axes[i].legend()

plt.tight_layout()
plt.savefig('histograms.png', dpi=300)
print("Saved: histograms.png")
```

### 6.3 Run Analysis

```bash
python analyze_data.py
```

This generates:
- Console output with statistics
- `timeseries.png` - All sensor data over time
- `histograms.png` - Distribution of each measurement

---

## 📝 Step 7: Write Report

### 7.1 Report Structure

Follow this outline:

1. **Introduction**
   - Project objectives
   - Hardware and software overview

2. **Functional Description**
   - Sensor specifications (from datasheets)
   - System architecture
   - Hardware connections

3. **Software Design**
   - Zephyr configuration
   - Device tree setup
   - Application flow

4. **Measurement Design**
   - Sampling parameters
   - Data collection procedure

5. **Results**
   - Statistical analysis (mean, std, min, max)
   - Time series plots
   - Histograms and probability distributions
   - Discussion of data quality

6. **Conclusion**
   - Summary of achievements
   - Challenges and solutions
   - Key findings

7. **References**
   - Datasheets
   - Zephyr documentation
   - Other sources

### 7.2 Convert to PDF

**Using Pandoc:**
```bash
pandoc report.md -o report.pdf --pdf-engine=xelatex
```

**Using LaTeX:**
- Use IEEE conference template
- Available at: https://www.ieee.org/conferences/publishing/templates.html

---

## 🐛 Troubleshooting

### Zephyr Build Issues

**Problem:** `west: command not found`
- **Solution:** Ensure West is installed: `pip install west`
- Add Python Scripts to PATH

**Problem:** `ZEPHYR_BASE not set`
- **Solution:** Run `west zephyr-export` from zephyrproject directory

**Problem:** `No rule to make target`
- **Solution:** Clean build: `west build -t pristine`

**Problem:** Sensor driver not found
- **Solution:** Check if sensor is supported in your Zephyr version
- See: https://docs.zephyrproject.org/latest/hardware/peripherals/sensor.html

### Hardware Issues

**Problem:** Sensor not detected
- **Solution:** 
  1. Verify wiring (SDA, SCL, VCC, GND)
  2. Check I2C address (use i2cdetect if available)
  3. Verify pull-up resistors on SDA/SCL (4.7kΩ)
  4. Check sensor power (3.3V, not 5V)

**Problem:** Data looks incorrect
- **Solution:**
  1. Check sensor orientation for accelerometer
  2. Verify units in datasheet
  3. Check if sensor needs calibration
  4. Verify supply voltage is stable

**Problem:** Cannot flash board
- **Solution:**
  1. Install ST-LINK drivers
  2. Check USB cable (try different cable/port)
  3. Press reset button on Nucleo
  4. Try: `west flash --runner openocd`

### Serial Communication Issues

**Problem:** No output on serial terminal
- **Solution:**
  1. Verify correct COM port / /dev/ttyACM*
  2. Check baud rate: 115200
  3. Try different terminal program
  4. Press reset button on board

**Problem:** Garbled output
- **Solution:**
  1. Wrong baud rate - set to 115200
  2. Wrong settings - use 8N1
  3. USB cable issue - try different cable

### Python Analysis Issues

**Problem:** `ModuleNotFoundError`
- **Solution:** Install packages: `pip install numpy pandas matplotlib scipy`

**Problem:** `FileNotFoundError: sensor_data.csv`
- **Solution:** Ensure CSV file exists and path is correct

**Problem:** Empty or invalid plots
- **Solution:** Check CSV format matches expected header/columns

---

## 📚 Additional Resources

### Zephyr Documentation
- **Main docs:** https://docs.zephyrproject.org/
- **Getting Started:** https://docs.zephyrproject.org/latest/develop/getting_started/
- **I2C API:** https://docs.zephyrproject.org/latest/hardware/peripherals/i2c.html
- **Sensor API:** https://docs.zephyrproject.org/latest/hardware/peripherals/sensor.html
- **Device Tree:** https://docs.zephyrproject.org/latest/build/dts/

### Hardware Resources
- **Nucleo-F401RE:** https://www.st.com/en/evaluation-tools/nucleo-f401re.html
- **STM32F401RE datasheet:** https://www.st.com/resource/en/datasheet/stm32f401re.pdf
- **I2C Protocol:** https://www.i2c-bus.org/

### Sensor Resources
- **Sensor datasheets:** Check manufacturer websites
- **Zephyr sensor samples:** `zephyrproject/zephyr/samples/sensor/`

### Python Resources
- **Pandas:** https://pandas.pydata.org/docs/
- **Matplotlib:** https://matplotlib.org/stable/users/index.html
- **NumPy:** https://numpy.org/doc/

---

## ✅ Project Checklist

- [ ] Install Zephyr RTOS and dependencies
- [ ] Create Zephyr application structure
- [ ] Write CMakeLists.txt, prj.conf
- [ ] Create device tree overlay for sensors
- [ ] Write main.c with sensor reading code
- [ ] Build application successfully
- [ ] Connect sensors to Nucleo board
- [ ] Flash application to board
- [ ] Verify sensor communication
- [ ] Collect 5 minutes of data
- [ ] Save data to CSV file
- [ ] Install Python dependencies
- [ ] Write analysis script
- [ ] Generate statistical analysis
- [ ] Create time series plots
- [ ] Create histograms/PDFs
- [ ] Write project report
- [ ] Include all required sections
- [ ] Add figures and statistics
- [ ] Convert report to PDF
- [ ] Submit to Canvas

---

## � Recommended Timeline

**Week 1:** Environment Setup
- Install Zephyr RTOS
- Verify toolchain
- Test with sample application

**Week 2:** Hardware & Software Development
- Wire sensors to Nucleo
- Create device tree overlay
- Implement sensor reading code
- Test individual sensors

**Week 3:** Data Collection & Analysis
- Collect 5-minute dataset
- Write Python analysis code
- Generate all plots
- Calculate statistics

**Week 4:** Report Writing
- Write all report sections
- Include figures and analysis
- Proofread and format
- Convert to PDF and submit

---

## 💡 Tips for Success

1. **Start Early:** Don't wait until the last week
2. **Test Incrementally:** Test each sensor individually before combining
3. **Document Issues:** Keep notes of problems and solutions for your report
4. **Backup Data:** Save your raw sensor data - you may need to re-analyze
5. **Use Version Control:** Commit your code regularly with git
6. **Read Datasheets:** Understanding sensor specs is crucial for analysis
7. **Ask for Help:** Use course forums, office hours, or study groups
8. **Check Examples:** Look at Zephyr sensor samples for reference code

---

## 📄 License & Academic Integrity

This guide is for educational purposes as part of the EMS4000 course.
- You may use this guide as a reference
- Write your own code - understand what you're doing
- Properly cite any code or resources you use
- Follow your institution's academic integrity policies

---

**Good luck with your project! 🚀**
