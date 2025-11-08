# Data Directory

This directory stores collected sensor data from the Zephyr application.

## Data Collection:

1. Connect your Nucleo board via USB
2. Build and flash the Zephyr application
3. Open a serial terminal (e.g., PuTTY, screen, minicom)
   - Port: COM[X] (Windows) or /dev/ttyACM[X] (Linux)
   - Baud rate: 115200
   - Data bits: 8
   - Stop bits: 1
   - Parity: None
4. Copy the CSV output and save as `sensor_data.csv`

## Expected Format:

```csv
Timestamp,AccelX,AccelY,AccelZ,Temperature,Humidity,Pressure
1000,0.12,-0.05,9.81,22.34,45.67,101.32
2000,0.15,-0.03,9.79,22.35,45.65,101.31
...
```

## Example Data:

A sample dataset `example_sensor_data.csv` can be created for testing the analysis scripts before actual hardware data collection.
