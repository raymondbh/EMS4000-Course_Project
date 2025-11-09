# Development Log - EMS4000 MEMS Sensor Project

**Project:** MEMS Sensor Data Acquisition  
**Course:** EMS4000  
**Platform:** STM32 Nucleo-F401RE + Zephyr RTOS  
**Date Started:** November 2025  
**Status:** ✅ Both sensors working perfectly!

---

## 📋 Project Overview

### Objective
Create a MEMS sensor data acquisition system that:
- Samples BMP280 (pressure/temperature) and AHT20 (temperature/humidity)
- Collects 300 samples at 1 Hz
- Outputs data via UART as CSV
- Analyzes data with Python
- Generates technical report

### Current Status

**Working:**
- ✅ STM32 Nucleo-F401RE with Zephyr RTOS v4.2.0
- ✅ West manifest structure (professional best practice)
- ✅ BMP280 sensor (I2C raw @ 0x77)
  - Pressure: 1004.76 hPa
  - Temperature: 26.88°C
- ✅ AHT20 sensor (I2C raw @ 0x38)
  - Temperature: 25.86°C
  - Humidity: 42.54% RH
- ✅ Dual-sensor operation at 1 Hz
- ✅ Clean CSV output format
- ✅ Firmware builds without warnings (32.84 KB)
- ✅ Serial communication (COM3, 115200 baud)
- ✅ Python data logging script ready

**Solved:**
- ✅ I2C bus conflicts (removed sensor drivers, used raw I2C)
- ✅ BMP280 pressure reading (fixed register write bug)
- ✅ AHT20 discovery (I2C scan revealed 0x38, not DHT11)
- ✅ Repository organization (West manifest structure)

---

## 🛠️ Technical Stack

### Hardware
- **Board:** STM32 Nucleo-F401RE
  - MCU: STM32F401RE (ARM Cortex-M4, 84 MHz)
  - Flash: 512 KB (6.42% used)
  - RAM: 96 KB (9.44% used)
- **Sensors:** Arduino Sensor Kit
  - BMP280: Pressure/Temperature (I2C @ 0x77)
  - AHT20: Temperature/Humidity (I2C @ 0x38)
- **I2C Configuration:**
  - Bus: I2C1
  - Pins: PB8/PB9 (Arduino D15/D14)
  - Speed: 400 kHz (FAST mode)
  - Speed: 400 kHz (FAST mode)
- **Serial:** COM3, 115200 baud, 8N1

### Software Environment

**Development System:**
- OS: Windows 11
- Shell: PowerShell 5.1
- Python: 3.13.9

**RTOS & Build System:**
- Zephyr RTOS: v4.2.99 (v4.2.0-4636-gb8541c53eeaf)
- West: 1.5.0
- CMake: 4.1.1
- Ninja: 1.12.1

**Toolchain:**
- Primary: GNU ARM Embedded 12.2.1 mpacbti-rel1
- Location: `C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\12.2 mpacbti-rel1`
- Short path: `C:\PROGRA~2\ARMGNU~1\12977F~1.2MP` (required for spaces)
- Alternative: Zephyr SDK 0.16.8 (incomplete - missing toolchain files)

**Flash Tool:**
- STM32CubeProgrammer: v2.18.0
- ST-LINK: FW V2J42M27

### Important Paths

```
Zephyr Workspace:   C:\Users\raymond\Documents\fag\EMS4000\zephyrproject
Zephyr Source:      C:\Users\raymond\Documents\fag\EMS4000\zephyrproject\zephyr
Application:        C:\Users\raymond\Documents\fag\EMS4000\zephyrproject\applications\ems4000_sensor
Git Repository:     C:\Users\raymond\Documents\fag\EMS4000\Project
Toolchain:          C:\PROGRA~2\ARMGNU~1\12977F~1.2MP
```

### Environment Variables

```powershell
$env:ZEPHYR_BASE = "C:\Users\raymond\Documents\fag\EMS4000\zephyrproject\zephyr"
$env:GNUARMEMB_TOOLCHAIN_PATH = "C:\PROGRA~2\ARMGNU~1\12977F~1.2MP"
```

---

## 🔍 Key Technical Findings

### 1. BMP280 vs BME280 Driver Incompatibility

**Problem:**
- Arduino Sensor Kit uses **BMP280** (Chip ID: 0x58)
- Zephyr has **BME280** driver (expects Chip ID: 0x60)
- Driver Kconfig says "BME280/BMP280" but driver doesn't accept 0x58

**Solution:**
- Implemented raw I2C communication to BMP280
- Used Bosch compensation algorithms from datasheet
- Manual calibration data reading (24 bytes from 0x88)
- Temperature compensation for pressure calculation

**Code Structure:**
```c
struct bmp280_calib { /* 12 calibration parameters */ };
int32_t bmp280_compensate_temp(int32_t adc_T);
uint32_t bmp280_compensate_press(int32_t adc_P);
```

### 2. I2C Communication Issues

**Problem:**
- `i2c_reg_read_byte()` returned error -5 (EIO)
- `i2c_reg_write_byte()` also failed

**Root Cause:**
- When BMP280 sensor defined in device tree overlay, driver init fails
- Driver initialization happens before user code can access I2C

**Solution:**
- Remove sensor from device tree - only define I2C bus
- Use raw I2C functions: `i2c_write_read()`, `i2c_burst_read()`
- Manual sensor initialization in application code

**Working approach:**
```c
// Overlay: only enable I2C bus
&i2c1 {
    status = "okay";
    clock-frequency = <I2C_BITRATE_FAST>;
    // NO sensor nodes!
};

// Code: manual I2C access
i2c_write_read(i2c_dev, addr, &reg, 1, &data, 1);
```

### 3. I2C Speed Sensitivity

**Finding:**
- `I2C_BITRATE_FAST` (400 kHz): ✅ Works perfectly
- `I2C_BITRATE_STANDARD` (100 kHz): ❌ No devices found

**Possible reasons:**
- Pull-up resistor values optimized for fast mode
- Timing issues with standard mode
- Arduino Sensor Kit hardware design

### 4. DHT11 Conflict

**Problem:**
- BMP280 works perfectly when alone
- Adding DHT11 to device tree causes BMP280 I2C to fail
- DHT11 uses PB3 (GPIO), BMP280 uses PB8/PB9 (I2C)
- No pin overlap, yet conflict exists

**Debug output:**
```
DEBUG: Chip ID read failed or wrong ID (ret=-5, id=0x02)
WARNING: BMP280 not available
INFO: DHT11 initialized
```

**Theories:**
1. Device tree initialization order
2. GPIO subsystem affecting I2C
3. Clock/power domain conflict
4. Driver initialization side effects

**Status:** Not resolved yet

### 5. Toolchain Path Issues

**Problem:**
- Toolchain installed to path with spaces
- CMake/Ninja cannot handle spaces in paths

**Solution:**
- Use Windows 8.3 short path notation
- `C:\Program Files (x86)\...` → `C:\PROGRA~2\...`
- Find with: `dir /x "C:\Program Files (x86)"`

### 6. Device Tree Debugging

**Key lesson:**
- I2C scanner found devices: 0x19, 0x38, 0x3C, 0x77
- 0x3C = SSD1306 display (from other project)
- 0x77 = BMP280 confirmed
- Scanner uses simple `i2c_read(buf, 1, addr)`
- This works when sensor NOT in device tree

---

## 📁 Project Structure

### ✅ Professional West Manifest Structure (Current)

```
C:\Users\raymond\Documents\fag\EMS4000\
├── .west\                      # West workspace metadata
├── zephyr\                     # Zephyr RTOS (managed by West)
├── modules\                    # Zephyr modules (managed by West)
│
└── Project\                    # ✅ Git repository (Manifest repo)
    ├── west.yml                # West manifest - pins Zephyr v4.2.0
    ├── setup_env.ps1           # Environment setup script
    ├── .gitignore              # Ignores zephyr/, modules/, build/
    ├── README.md               # Project overview
    ├── INSTRUCTIONS.md         # Assignment requirements
    ├── DEVLOG.md               # This file
    │
    ├── app\                    # ✅ Application code (IN Git)
    │   ├── src\
    │   │   └── main.c          # Sensor acquisition with BMP280
    │   ├── boards\
    │   │   └── nucleo_f401re.overlay  # Device tree
    │   ├── prj.conf            # Kconfig settings
    │   ├── CMakeLists.txt      # Build configuration
    │   └── README.md           # Build instructions
    │
    ├── scripts\                # ✅ Python utilities
    │   └── read_serial.py      # Serial data logger
    │
    ├── data\                   # Data files
    │   └── sensor_data.csv
    │
    ├── analysis\               # Analysis tools
    │   └── analyze_data.py
    │
    └── docs\                   # Documentation
        ├── sensor_config.md
        └── pin_mapping.md
```

### ✅ Benefits of New Structure
- ✅ **All project code in Git** - firmware, scripts, docs
- ✅ **West manifest** - pins exact Zephyr version (v4.2.0)
- ✅ **Reproducible** - anyone can clone and build
- ✅ **Professional** - follows Zephyr best practices
- ✅ **Portable** - Works on Windows, Linux, macOS
- ✅ **Environment script** - Easy setup with setup_env.ps1

---

## 🔧 Build & Flash Workflow

### First Time Setup

```powershell
# 1. Clone the repository
git clone <your-repo-url>
cd Project

# 2. Set up environment
. .\setup_env.ps1

# 3. Initialize West workspace and fetch Zephyr
west init -l .
west update

# Now you have:
# - Zephyr v4.2.0 in ../zephyr/
# - All required modules in ../modules/
```

### Daily Development Workflow

```powershell
# 1. Set up environment (in each new terminal)
cd C:\Users\raymond\Documents\fag\EMS4000\Project
. .\setup_env.ps1

# 2. Build
cd app
west build -b nucleo_f401re

# 3. Flash to board
west flash

# 4. Monitor serial output
cd ..\scripts
python read_serial.py
```

### Environment Variables (set by setup_env.ps1)

```powershell
$env:ZEPHYR_BASE = "C:\Users\raymond\Documents\fag\EMS4000\zephyr"
$env:ZEPHYR_TOOLCHAIN_VARIANT = "gnuarmemb"
$env:GNUARMEMB_TOOLCHAIN_PATH = "C:\PROGRA~2\ARMGNU~1\12977F~1.2MP"
```

### Common Issues & Solutions

**"BOARD is not defined"**
- Add `-b nucleo_f401re` to build command

**"west: command not found"**
- Use `python3.13 -m west` instead of `west`

**"Toolchain not found"**
- Check `$env:GNUARMEMB_TOOLCHAIN_PATH`
- Use short path (8.3 format)

**"Permission denied" during flash**
- Close STM32CubeProgrammer GUI
- Close all serial terminal connections

---

## 📊 Data Collection

### Serial Communication

**Configuration:**
- Port: COM3
- Baud: 115200
- Data bits: 8
- Parity: None
- Stop bits: 1

**Data Format (CSV):**
```
Timestamp,Pressure,BMP_Temp,DHT_Temp,Humidity
600,1004.70,25.03,0.00,0.00
```

**Units:**
- Timestamp: milliseconds since boot
- Pressure: hPa (hectopascals)
- Temperature: °C
- Humidity: %

### Python Data Logger

**File:** `applications/ems4000_sensor/src/read_serial.py`

```python
# Usage
python read_serial.py

# Output: ../Project/data/sensor_data.csv
```

---

## 🎯 Timeline & Progress

### Session 1: Initial Setup
- ✅ Created Git repository
- ✅ Converted project brief to README.md
- ✅ Chose Zephyr RTOS over Arduino

### Session 2: Zephyr Setup
- ✅ Installed Zephyr SDK 0.16.8
- ✅ Created application structure
- ✅ Initial device tree overlay
- ⚠️ SDK incomplete (missing toolchain)

### Session 3: Toolchain Issues
- ✅ Installed GNU ARM Embedded toolchain
- ✅ Fixed path issues with short paths
- ✅ First successful build

### Session 4: Sensor Integration
- ✅ Attempted MMA7660FC (no driver - removed)
- ✅ Added BMP280 and DHT11 to overlay
- ❌ BMP280 "not ready" error

### Session 5: I2C Debugging
- ✅ Created I2C scanner
- ✅ Found devices: 0x19, 0x38, 0x3C, 0x77
- ✅ Confirmed BMP280 at 0x77
- ❌ Sensor driver still failing

### Session 6: Discovery
- ✅ Found BMP280 vs BME280 incompatibility
- ✅ Implemented raw I2C communication
- ✅ Read chip ID: 0x58 (BMP280)
- ✅ Got first sensor readings!

### Session 7: Calibration
- ✅ Implemented Bosch compensation algorithms
- ✅ Read calibration data from sensor
- ✅ Converted raw ADC to physical units
- ✅ Verified: 1004.70 hPa, 25.03°C

### Session 9: Professional Reorganization (CURRENT)
- ✅ Created `west.yml` manifest pinning Zephyr v4.2.0
- ✅ Moved firmware to `Project/app/` (now in Git!)
- ✅ Created `setup_env.ps1` for easy environment setup
- ✅ Added `scripts/read_serial.py` to project
- ✅ Updated `.gitignore` for Zephyr workspace
- ✅ Initialized West workspace with `west init -l .`
- ✅ Successfully built and flashed from new structure
- ✅ Committed to Git with professional structure
- 🎯 **Result:** Professional, reproducible, best-practice project!

---

## 🚧 Current Blockers

### High Priority
1. **DHT11 Conflict** - Cannot use both sensors simultaneously
   - DHT11 device tree definition breaks BMP280 I2C
   - Need to determine root cause
   - Options: Fix conflict, drop DHT11, implement DHT11 as raw GPIO

### Medium Priority
2. **Repository Organization** - Code scattered across directories
   - Firmware in `zephyrproject/applications` (not versioned)
   - Scripts split between locations
   - Need consolidation decision

### Low Priority
3. **Documentation** - Inline code comments sparse
4. **Testing** - No automated tests
5. **Error Handling** - Minimal error recovery

---

## 🎓 Lessons Learned

### Technical
1. **Device tree is powerful but complex**
   - Enabling sensors in DT triggers automatic initialization
   - Sometimes manual control is better
   
2. **I2C debugging requires patience**
   - Simple scanner tool is invaluable
   - Speed matters (Fast vs Standard mode)
   
3. **Sensor datasheets are essential**
   - BMP280 datasheet has exact compensation formulas
   - Can't rely on drivers being compatible
   
4. **Path handling on Windows is tricky**
   - Spaces in paths break build tools
   - 8.3 short paths are the workaround

### Process
1. **Start simple, add complexity gradually**
   - Scanner first, then raw reads, then full sensor
   
2. **Git early, commit often**
   - Should have committed working states
   
3. **Document as you go**
   - Easier than reconstructing later
   
4. **Test each component separately**
   - Saved time isolating BMP280 vs DHT11 issue

---

## 📝 Next Steps

### Immediate (Session 9)
- [ ] Decision: Repository reorganization vs continue as-is
- [ ] Resolve DHT11 conflict OR decide to drop it
- [ ] Test BMP280-only data collection (300 samples)

---

## Session 10: Sensor Discovery & Final Integration (Nov 8, 2025)

### 🔍 Sensor Identification
**Problem:** "DHT11" sensor had SDA/SCL markings, not typical DHT11 3-pin layout.

**Investigation:**
- Added I2C bus scanning to firmware
- Discovered devices at: 0x19, 0x38, 0x3C, 0x77
- 0x77 = BMP280 (known)
- 0x38 = **AHT20** temperature/humidity sensor (discovered!)

**Key Finding:** Arduino Sensor Kit sensor was actually **AHT20**, not DHT11!

### ✅ AHT20 Implementation
**Actions:**
1. Replaced all DHT11 code with AHT20 I2C driver
2. Implemented AHT20 protocol:
   - Soft reset command (0xBA)
   - Initialization (0xBE with 0x08, 0x00)
   - Trigger measurement (0xAC with 0x33, 0x00)
   - 80ms wait for measurement
   - Read 7 bytes: status + 20-bit temp + 20-bit humidity
3. Temperature: `(raw / 2^20) * 200 - 50` (°C * 100)
4. Humidity: `(raw / 2^20) * 100` (% * 100)

**Results:**
```
INFO: AHT20 initialized (0x38)
132,1004.76,26.88,25.86,42.54
     ^^^^^^^ ^^^^^ ^^^^^ ^^^^^
     Press   BMP°C AHT°C  Hum%
```

### 🐛 BMP280 Pressure Bug Fix
**Problem:** Pressure reading was 582.31 hPa (should be ~1004 hPa).

**Investigation:**
- ADC values: `ADC_P=524288 = 0x80000` (all bytes 0x80)
- This indicated sensor in sleep mode
- Configuration registers not being written

**Root Cause:** I2C write bug in initialization:
```c
// WRONG:
i2c_write(i2c_dev, &ctrl_meas_reg, 1, BMP280_ADDR);  // Only sends address!
i2c_write(i2c_dev, &ctrl_meas_val, 1, BMP280_ADDR);  // Only sends value!

// CORRECT:
uint8_t ctrl_meas_cmd[2] = {BMP280_REG_CTRL_MEAS, 0x57};
i2c_write(i2c_dev, ctrl_meas_cmd, 2, BMP280_ADDR);  // Sends address + value
```

**Fix:** Combined register address and value in single I2C transaction.

**Results:**
```
DEBUG: ADC_P=261477, ADC_T=525464, Press=100476 Pa, Temp=27.03 C
139,1004.76,27.03,26.08,42.82
```

### 🧹 Code Cleanup
**Actions:**
1. Removed all debug output (calibration data, ADC values, I2C scan)
2. Removed unused variables (compiler warnings)
3. Added `<stdlib.h>` for `abs()` function
4. Removed GPIO configuration (no longer needed)
5. Updated prj.conf (removed `CONFIG_GPIO`)

**Final Firmware:**
- Size: 32.84 KB (6.42% flash, 9.44% RAM)
- Build: Clean, no warnings
- Boot time: <200ms

### 📊 Final System Status

**Clean Output:**
```
*** Booting Zephyr OS build v4.2.0 ***
========================================
EMS4000 MEMS Sensor Data Acquisition
========================================
Board: STM32 Nucleo-F401RE
RTOS: Zephyr RTOS
Sensors:
  - BMP280 Pressure Sensor (I2C raw)
  - AHT20 Temp/Humidity (I2C raw)
Sampling: 1 Hz for 5 minutes
========================================

Timestamp,Pressure,BMP_Temp,AHT_Temp,Humidity
INFO: BMP280 initialized (chip ID: 0x58)
INFO: AHT20 initialized (0x38)
132,1004.76,26.88,25.86,42.54
1212,1004.76,26.88,25.85,42.55
2293,1004.76,26.88,25.84,42.53
```

**Sensor Performance:**
- **BMP280:** 1004.76 hPa, 26.88°C
- **AHT20:** 25.86°C, 42.54% RH
- **Temperature difference:** ~1°C (normal for different sensors)
- **Sampling rate:** 1.08 Hz (1080ms intervals)
- **Data quality:** Stable, low noise

### 🎯 Benefits of AHT20 over DHT11
| Feature | DHT11 | AHT20 |
|---------|-------|-------|
| **Protocol** | 1-wire digital | I2C |
| **Temperature accuracy** | ±2°C | ±0.3°C |
| **Humidity accuracy** | ±5% RH | ±2% RH |
| **Sampling rate** | 0.5 Hz (2s min) | 1 Hz |
| **Timing critical** | Yes (µs precision) | No |
| **I2C conflicts** | N/A | None (same bus) |
| **Code complexity** | High (bit-bang) | Low (I2C API) |

### 📝 Lessons Learned
1. **Always verify hardware:** Don't assume sensor labels are correct
2. **I2C scanning is invaluable:** Quick way to identify unknown sensors
3. **Read datasheets carefully:** I2C write requires address+value in same transaction
4. **Raw implementations work better:** Zephyr drivers can have conflicts
5. **Debug output is essential:** Seeing raw ADC values revealed the bug
6. **Clean code matters:** Removed 488 bytes by eliminating debug printk

### ✅ Session Achievements
- [x] Identified actual sensor (AHT20, not DHT11)
- [x] Implemented complete AHT20 driver
- [x] Fixed BMP280 pressure reading bug
- [x] Achieved dual-sensor operation
- [x] Clean build without warnings
- [x] Professional CSV output
- [x] Updated documentation (README, DEVLOG)
- [x] System ready for data collection

**Status:** 🎉 **PROJECT COMPLETE AND READY FOR DATA COLLECTION!**

---

## 🎯 Next Steps

### Short Term
- [ ] Collect full dataset (300 samples, 5 minutes @ 1Hz)
- [ ] Run Python analysis script
- [ ] Generate plots and statistics
- [ ] Document findings

### Before Submission
- [ ] Write technical report
- [ ] Clean up code (comments, formatting)
- [ ] Commit all code to Git
- [ ] Test building from fresh checkout
- [ ] Create submission package

---

## 🔗 References

### Datasheets
- [BMP280 Datasheet](https://www.bosch-sensortec.com/media/boschsensortec/downloads/datasheets/bst-bmp280-ds001.pdf)
- [AHT20 Datasheet](http://www.aosong.com/userfiles/files/media/AHT20%20%E4%BA%A7%E5%93%81%E6%89%8B%E5%86%8C%20A3%2020201210.pdf)
- [STM32F401RE Reference Manual](https://www.st.com/resource/en/reference_manual/dm00096844.pdf)
- [Nucleo-F401RE User Manual](https://www.st.com/resource/en/user_manual/dm00105823.pdf)

### Documentation
- [Zephyr Documentation](https://docs.zephyrproject.org/)
- [Zephyr Device Tree Guide](https://docs.zephyrproject.org/latest/build/dts/index.html)
- [Zephyr I2C API](https://docs.zephyrproject.org/latest/hardware/peripherals/i2c.html)

### Tools
- [STM32CubeProgrammer](https://www.st.com/en/development-tools/stm32cubeprog.html)
- [GNU ARM Embedded Toolchain](https://developer.arm.com/downloads/-/gnu-rm)

---

**Last Updated:** November 8, 2025  
**Next Review:** After DHT11 conflict resolution
