# EMS4000 Project - September 2025

## MEMS Sensor Interface Study and Hands-on Practice

**Instructor:** M. N. Akram

---

## Hardware/Software Components

### Arduino Sensor Kit
- **Website:** https://sensorkit.arduino.cc/

#### Modules Included in the Kit:
- LED
- Button
- Potentiometer
- Buzzer
- Light Sensor
- Sound Sensor
- Air Pressure Sensor
- Temperature Sensor
- Movement Sensor
- OLED Screen

### Software
- **Arduino IDE**

### Training Resources
Complete exercise lessons from:
https://sensorkit.arduino.cc/sensorkit/module/getting-started/lesson/00-getting-started

---

## Scope of Work

### Setup Steps:
1. Install the Arduino IDE for programming and connecting to the Arduino Board
2. Install the Library for the Sensor Kit
3. Follow the Lessons to learn basic programming and testing of different sensors in the Kit

---

## Lab Project Requirements

### Hardware Connection:
- Connect **three sensor chips**:
  - Accelerometer
  - Humidity + Temperature sensor
  - Pressure sensor chip
- Use **I2C serial bus** connection for connecting all three sensors simultaneously

### Programming Requirements:
- Write a program in Arduino IDE to:
  - Read data from all three sensors **once per second**
  - Send data to Serial port using Serial Print command
- **Record the data for 5 minutes**
- Save the Serial output into a text file, Excel file, or other analyzable format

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

- Arduino Sensor Kit: https://sensorkit.arduino.cc/
- Getting Started Lessons: https://sensorkit.arduino.cc/sensorkit/module/getting-started/lesson/00-getting-started
- Sensor datasheets: Available on Canvas (Data sheet subfolder)
