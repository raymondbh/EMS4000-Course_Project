# EMS4000 Sensor Project - Quick Start Guide

Complete instructions for building and running the sensor acquisition project.

---

## 📁 Project Structure

```
Project/
├── zephyr-app/              # Zephyr RTOS application
│   ├── src/
│   │   └── main.c          # Main application code
│   ├── boards/
│   │   └── nucleo_f401re.overlay  # Device tree overlay
│   ├── CMakeLists.txt      # Build configuration
│   └── prj.conf            # Project configuration
├── analysis/               # Python data analysis
│   ├── analyze_data.py     # Analysis script
│   └── requirements.txt    # Python dependencies
├── data/                   # Collected sensor data
│   └── README.md
├── report/                 # Project documentation
│   ├── PROJECT_REPORT.md   # Main report template
│   └── figures/            # Generated plots
└── README.md               # Project overview
```

---

## 🔧 Prerequisites

### 1. Zephyr Development Environment

#### Windows:
Follow the official Zephyr Getting Started Guide:
https://docs.zephyrproject.org/latest/develop/getting_started/index.html

Quick setup:
```powershell
# Install Chocolatey (if not already installed)
# Then install dependencies
choco install cmake --installargs 'ADD_CMAKE_TO_PATH=System'
choco install ninja gperf python git dtc-msys2 wget 7zip

# Install West (Zephyr's meta-tool)
pip install west

# Create workspace
cd C:\Users\raymond\Documents\fag\EMS4000
west init zephyr-workspace
cd zephyr-workspace
west update
west zephyr-export
pip install -r zephyr\scripts\requirements.txt
```

#### Linux:
```bash
sudo apt update
sudo apt install --no-install-recommends git cmake ninja-build gperf \
  ccache dfu-util device-tree-compiler wget \
  python3-dev python3-pip python3-setuptools python3-tk python3-wheel \
  xz-utils file make gcc gcc-multilib g++-multilib libsdl2-dev

pip3 install west
```

### 2. Python Environment (for data analysis)

```bash
cd analysis
pip install -r requirements.txt
```

---

## 🚀 Building the Zephyr Application

### Option 1: Using West (Recommended)

```bash
# Navigate to project root
cd C:\Users\raymond\Documents\fag\EMS4000\Project

# Initialize West workspace (first time only)
west init -l zephyr-app/
west update

# Build for Nucleo-F401RE
west build -b nucleo_f401re zephyr-app/

# Flash to board
west flash
```

### Option 2: Using CMake directly

```bash
cd zephyr-app
mkdir build && cd build
cmake -GNinja -DBOARD=nucleo_f401re ..
ninja
```

---

## 📊 Data Collection

### 1. Connect Hardware
- Connect STM32 Nucleo-F401RE via USB
- Connect I2C sensors to pins:
  - SCL: PB8 (Arduino D15)
  - SDA: PB9 (Arduino D14)
  - VCC: 3.3V
  - GND: GND

### 2. Open Serial Terminal

**Windows (PowerShell):**
```powershell
# Find COM port
mode

# Use PuTTY, TeraTerm, or VS Code Serial Monitor
# Settings: 115200 baud, 8N1
```

**Linux:**
```bash
# Find device
ls /dev/ttyACM*

# Use screen
screen /dev/ttyACM0 115200
```

**VS Code:**
- Install "Serial Monitor" extension
- Click serial monitor icon
- Select port and set baud rate to 115200

### 3. Save Data
- Copy the CSV output from terminal
- Save as `data/sensor_data.csv`
- Or redirect output: `screen -L /dev/ttyACM0 115200`

---

## 📈 Data Analysis

### Run Analysis Script

```bash
cd analysis
python analyze_data.py
```

This will:
1. Load `data/sensor_data.csv`
2. Calculate statistics (mean, std, min, max)
3. Generate time series plots
4. Generate histograms and PDFs
5. Save results to `report/figures/`
6. Create `report/analysis_results.txt`

### View Results

Generated files:
- `report/figures/acceleration_timeseries.png`
- `report/figures/temperature_timeseries.png`
- `report/figures/humidity_timeseries.png`
- `report/figures/pressure_timeseries.png`
- `report/figures/*_histogram.png`
- `report/analysis_results.txt`

---

## 📝 Writing the Report

1. Open `report/PROJECT_REPORT.md`
2. Fill in your sensor specifications
3. Add your collected data statistics
4. Include generated figures
5. Describe issues and solutions
6. Export to PDF for submission

### Convert Markdown to PDF:

**Using Pandoc:**
```bash
cd report
pandoc PROJECT_REPORT.md -o PROJECT_REPORT.pdf --pdf-engine=xelatex
```

**Using VS Code:**
- Install "Markdown PDF" extension
- Right-click on `PROJECT_REPORT.md` → "Markdown PDF: Export (pdf)"

---

## 🐛 Troubleshooting

### Zephyr Build Issues

**Problem:** `west: command not found`
- **Solution:** Ensure Python's Scripts directory is in PATH
  ```bash
  pip install --user west
  # Add to PATH: C:\Users\<username>\AppData\Roaming\Python\Python3X\Scripts
  ```

**Problem:** `Zephyr SDK not found`
- **Solution:** Install Zephyr SDK or set ZEPHYR_TOOLCHAIN_VARIANT
  ```bash
  export ZEPHYR_TOOLCHAIN_VARIANT=gnuarmemb
  ```

### Sensor Communication Issues

**Problem:** Sensor not detected
- **Solution:** 
  1. Check I2C wiring (SDA, SCL, VCC, GND)
  2. Verify I2C address with `i2cdetect` tool
  3. Check pull-up resistors (usually 4.7kΩ on SDA/SCL)

**Problem:** Incorrect sensor readings
- **Solution:**
  1. Check sensor orientation
  2. Verify supply voltage (3.3V)
  3. Review sensor datasheet for initialization sequence

### Python Analysis Issues

**Problem:** `ModuleNotFoundError`
- **Solution:** Install missing packages
  ```bash
  pip install -r requirements.txt
  ```

**Problem:** `FileNotFoundError: sensor_data.csv`
- **Solution:** Ensure data file exists in `data/` directory

---

## 📚 Additional Resources

- **Zephyr Documentation:** https://docs.zephyrproject.org/
- **STM32 Nucleo-64:** https://www.st.com/en/evaluation-tools/nucleo-f401re.html
- **I2C Protocol:** https://www.i2c-bus.org/
- **Sensor Datasheets:** Check Canvas course page

---

## 📅 Project Timeline

- [x] Setup development environment
- [x] Create project structure
- [ ] Connect and test sensors
- [ ] Implement Zephyr application
- [ ] Collect 5 minutes of data
- [ ] Perform statistical analysis
- [ ] Generate plots and figures
- [ ] Write final report
- [ ] Submit PDF to Canvas (November 2025)

---

## 👤 Author

**Name:** [Your Name]  
**Course:** EMS4000 - Electronic Measurement Systems  
**Institution:** [Your Institution]  
**Date:** November 2025

---

## 📄 License

This project is for educational purposes as part of the EMS4000 course.
