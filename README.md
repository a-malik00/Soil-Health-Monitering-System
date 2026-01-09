# Soil Health Monitoring System

## Overview
The **Soil Health Monitoring System** is an automated embedded system designed to measure key soil parameters, helping farmers, gardeners, and researchers monitor soil quality efficiently. The system collects data such as **soil moisture, pH, light level, and temperature**, analyzes it, displays results, and triggers alerts if the conditions are outside the normal range.

This project demonstrates principles of **embedded systems, sensor integration, and automation**, and provides a compact, low-cost solution for maintaining soil health.

---

## Features
- Measures multiple soil parameters in real-time:
  - Soil Moisture
  - Temperature
  - Humidiity
- Processes and analyzes sensor data
- Displays results via an integrated interface
- Triggers alerts if parameters are out of optimal range

---

## Hardware Components
- **ESP-32 C3 MINI-1** – microcontroller for system control
- **Capacitive Soil Moisture Sensor** – monitors soil water content
- **Temperature and Humidity Sensor DHT11** – monitors environmental temperature



## System Workflow
Below is the workflow of the Soil Health Monitoring System:


1. **Start System**
2. **Initialize Sensors & Hardware**
3. **Read Sensor Data**
4. **Analyze Data**
   - display data on Blynk App dashboard
   - If parameters are abnormal → Trigger alerts, Turns on RED Led
   - If parameters are normal → Turns on GREEN Led
5. **End**


## Software
- **Arduino IDE** – for programming the microcontroller
- **Required Libraries:**
  - `Wire.h` – for I2C communication
  - `WiFi.h` – for Wi-Fi connectivity
  - `BlynkSimpleEsp32.h` – for Blynk IoT platform integration
  - `DHT.h` – for DHT temperature & humidity sensor
  - Sensor-specific libraries (if using other sensors)

### Hardware Setup
1. Connect the sensors and actuators to the Arduino Nano as per their respective datasheets.
2. Ensure proper power supply for all components.
3. Mount sensors properly into the soil for accurate readings.



```bash
git clone https://github.com/yourusername/soil-health-monitoring-system.git
