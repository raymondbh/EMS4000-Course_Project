#!/usr/bin/env python3
"""
Serial data logger for EMS4000 sensor project
Reads CSV data from UART and saves to file
"""

import serial
import time
from pathlib import Path

# Configuration
SERIAL_PORT = 'COM3'
BAUD_RATE = 115200
OUTPUT_FILE = Path(__file__).parent.parent / 'data' / 'sensor_data.csv'

def main():
    # Create data directory if it doesn't exist
    OUTPUT_FILE.parent.mkdir(parents=True, exist_ok=True)
    
    print(f"Opening serial port {SERIAL_PORT} at {BAUD_RATE} baud...")
    
    try:
        with serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1) as ser:
            print(f"Connected! Logging to {OUTPUT_FILE}")
            print("Press Ctrl+C to stop\n")
            
            with open(OUTPUT_FILE, 'w') as f:
                while True:
                    if ser.in_waiting:
                        line = ser.readline().decode('utf-8', errors='replace').strip()
                        if line:
                            print(line)
                            f.write(line + '\n')
                            f.flush()  # Ensure data is written immediately
                    time.sleep(0.01)
                    
    except serial.SerialException as e:
        print(f"Error opening serial port: {e}")
    except KeyboardInterrupt:
        print(f"\n\nLogging stopped. Data saved to {OUTPUT_FILE}")

if __name__ == '__main__':
    main()
