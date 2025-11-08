# Arduino Sensor Kit - Sensor Configuration

## Hardware: STM32 Nucleo-F401RE with Arduino Sensor Kit

### Sensors Used:

1. **MMA7660FC** - 3-Axis Digital Accelerometer
   - Connection: I2C (address 0x4C)
   - Grove connector: I2C port
   - Measurements: X, Y, Z acceleration (±1.5g range)
   - Output: m/s²

2. **DHT11** - Temperature & Humidity Sensor
   - Connection: Digital pin D3 (PB3 on Nucleo)
   - Grove connector: D3 port on Grove Base Shield
   - Measurements: Temperature (°C), Relative Humidity (%)
   - Protocol: 1-wire digital (NOT I2C)

3. **BMP280** - Barometric Pressure Sensor
   - Connection: I2C (address 0x76, or 0x77)
   - Grove connector: I2C port (same bus as accelerometer)
   - Measurements: Air pressure (hPa/kPa), Temperature (°C)
   - Accuracy: ±1 hPa (±8m altitude)

### Hardware Wiring:

```
STM32 Nucleo-F401RE + Grove Base Shield
├── I2C Port (shared bus)
│   ├── MMA7660FC Accelerometer (0x4C)
│   └── BMP280 Pressure Sensor (0x76 or 0x77)
│
└── D3 Port (Digital)
    └── DHT11 Temp/Humidity Sensor

I2C1 Pins:
  - SCL: PB8 (Arduino D15, CN9 pin 10)
  - SDA: PB9 (Arduino D14, CN9 pin 9)

Digital Pin D3:
  - GPIO: PB3 (CN9 pin 4)
```

### Important Notes:

1. **Mixed Communication Protocols:**
   - MMA7660FC and DPS310 use I2C (can share the same bus)
   - DHT11 uses a proprietary 1-wire protocol (separate digital pin)
   - This is why DHT11 must connect to D3, not the I2C port

2. **I2C Addresses:**
   - MMA7660FC: 0x4C (fixed)
   - BMP280: 0x76 (default) or 0x77 (if SDO pin pulled high)
   - Both sensors can coexist on same I2C bus

3. **Pull-up Resistors:**
   - Grove modules have built-in pull-up resistors for I2C
   - No external resistors needed

4. **Temperature Readings:**
   - Both DHT11 and BMP280 measure temperature
   - The code uses DHT11 primarily, BMP280 as backup
   - BMP280 temperature is usually more accurate

### Zephyr Driver Support:

#### ✅ Fully Supported in Zephyr:
- **BMP280**: `bosch,bmp280` - Excellent support, very stable
- **DHT sensors**: `aosong,dht` - Supported for DHT11, DHT22, etc.

#### ⚠️ MMA7660FC Status:
- **Compatible string**: `fsl,mma7660`
- Check Zephyr version for driver availability
- May need custom driver or use raw I2C access if not available

### If MMA7660FC driver is not available:

You have two options:

**Option 1:** Check if your Zephyr version supports it
```bash
cd C:\Users\raymond\Documents\fag\EMS4000\zephyrproject\zephyr
grep -r "mma7660" drivers/sensor/
```

**Option 2:** Use a different accelerometer that Zephyr supports:
- LIS2DH (ST) - Very common, excellent support
- ADXL345 (Analog Devices) - Well supported
- MPU6050 (InvenSense) - IMU with gyro, good support

**Option 3:** Implement raw I2C communication
- Read MMA7660FC registers directly using Zephyr I2C API
- Reference: MMA7660FC datasheet for register map

### Building the Application:

```powershell
# From project directory
.\build.ps1

# Or manually
cd C:\Users\raymond\Documents\fag\EMS4000\zephyrproject
west build -b nucleo_f401re ..\Project\zephyr-app
```

### Expected Output:

```csv
Timestamp,AccelX,AccelY,AccelZ,Temperature,Humidity,Pressure
1000,0.123,-0.045,9.810,22.3,45.0,101.32
2000,0.125,-0.043,9.805,22.4,45.2,101.33
...
```

### Troubleshooting:

**Problem:** MMA7660FC not recognized
- **Check**: Zephyr driver support for MMA7660FC
- **Solution**: May need to use Arduino library or implement custom driver

**Problem:** DHT11 readings show 0.0
- **Check**: Sensor connected to D3 (not I2C port)
- **Check**: Zephyr DHT driver enabled in prj.conf
- **Note**: DHT11 can be slow to respond (2 second intervals)

**Problem:** BMP280 not found
- **Check**: I2C wiring
- **Check**: I2C address (try both 0x76 and 0x77)
- **Run**: I2C scan to detect devices

### References:

- [MMA7660FC Datasheet](https://files.seeedstudio.com/wiki/Grove-3-Axis_Digital_Accelerometer-1.5g/res/MMA7660FC.pdf)
- [BMP280 Datasheet](https://www.bosch-sensortec.com/media/boschsensortec/downloads/datasheets/bst-bmp280-ds001.pdf)
- [DHT11 Datasheet](https://www.mouser.com/datasheet/2/758/DHT11-Technical-Data-Sheet-Translated-Version-1143054.pdf)
- [Zephyr BMP280 Driver](https://docs.zephyrproject.org/latest/build/dts/api/bindings/sensor/bosch,bmp280.html)
- [Zephyr Sensor Drivers](https://docs.zephyrproject.org/latest/hardware/peripherals/sensor.html)
