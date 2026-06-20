# Smart City Emergency Response & Safety Management System---

## Overview

The **Smart City Emergency Response & Safety Management System** is an IoT-based solution designed to improve urban safety, environmental monitoring, and emergency response using the ESP32 microcontroller, multiple sensors, actuators, and Blynk Cloud.

The system continuously monitors parking availability, air quality, temperature conditions, and citizen-reported emergencies. Based on real-time sensor readings, it automatically activates alarms, emergency barriers, warning indicators, and emergency systems while providing status updates through an OLED display and the Blynk IoT dashboard.

---

## Features

### Smart Parking Monitoring

* Detects parking slot occupancy using an HC-SR04 Ultrasonic Sensor.
* Displays parking availability status.
* Green LED indicates available parking.
* Red LED indicates occupied parking.

### Air Quality Monitoring

* Monitors gas concentration using the MQ2 Gas Sensor.
* Detects potentially harmful pollution levels.
* Activates buzzer during pollution alerts.

### Fire Risk Detection

* Monitors temperature using the DHT22 Sensor.
* Detects potential fire-risk conditions.
* Automatically activates emergency systems through a relay module.

### Citizen Emergency Reporting

* Emergency push button allows manual reporting of incidents.
* Opens emergency route barrier using a servo motor.
* Activates audible alerts.

### Emergency Road Barrier Control

* Servo motor controls emergency access routes.
* Road Closed = 0°
* Emergency Route Open = 90°

### City Emergency Mode

Automatically triggered when:

* Gas Value > 600
* Temperature > 35°C

Actions:

* Buzzer ON
* Relay ON
* Emergency Barrier Open
* Red LED ON
* OLED Evacuation Warning

### Real-Time Dashboard

Displays:

* Parking Status
* Air Quality Status
* Temperature
* Barrier Status
* Overall City Status

### Cloud Monitoring

* Integrated with Blynk Cloud.
* Real-time monitoring from mobile or web dashboard.
* Live sensor updates and emergency notifications.

---

## Hardware Components

| Component                 | Quantity    |
| ------------------------- | ----------- |
| ESP32 DevKit V1           | 1           |
| Breadboard                | 1           |
| SSD1306 OLED Display      | 1           |
| HC-SR04 Ultrasonic Sensor | 1           |
| MQ2 Gas Sensor            | 1           |
| DHT22 Temperature Sensor  | 1           |
| Push Button               | 1           |
| SG90 Servo Motor          | 1           |
| Relay Module              | 1           |
| Active Buzzer             | 1           |
| Red LED                   | 1           |
| Green LED                 | 1           |
| 220Ω Resistors            | 2           |
| Jumper Wires              | As Required |

---

## Software Requirements

### Development Environment

* Arduino IDE 2.x

### Simulation Platform

* Wokwi Simulator

### Cloud Platform

* Blynk IoT Cloud

### Required Libraries

* WiFi.h
* BlynkSimpleEsp32.h
* DHT.h
* Wire.h
* Adafruit_GFX.h
* Adafruit_SSD1306.h
* ESP32Servo.h

---

## System Architecture

Sensors collect real-time environmental and emergency-related information and send it to the ESP32.

ESP32 processes sensor data and:

* Controls LEDs
* Activates Buzzer
* Operates Relay
* Controls Servo Barrier
* Updates OLED Display
* Sends data to Blynk Cloud

Users can monitor system status remotely through Blynk Dashboard.

---

## Working Principle

### Parking Monitoring

**Distance < 10 cm**

* Parking Slot Occupied
* Red LED ON
* OLED: Parking Full

**Distance ≥ 10 cm**

* Parking Slot Available
* Green LED ON
* OLED: Parking Available

---

### Air Quality Monitoring

**Gas Value ≤ 600**

* Air Quality Safe

**Gas Value > 600**

* Pollution Alert
* Buzzer Activated
* OLED Warning

---

### Fire Detection

**Temperature ≤ 35°C**

* Normal Condition

**Temperature > 35°C**

* Fire Alert
* Relay Activated
* Buzzer Activated
* OLED Warning

---

### Emergency Reporting

**Push Button Pressed**

* Servo rotates to 90°
* Emergency Route Opens
* Buzzer Activated
* OLED Alert Message

---

### City Emergency Mode

Triggered when:

Gas Value > 600

AND

Temperature > 35°C

Actions:

* Relay ON
* Buzzer ON
* Servo = 90°
* Red LED ON
* OLED Displays:

  * CITY EMERGENCY
  * EVACUATE AREA

---

## Overall City Status Logic

### NORMAL

No active alerts.

### WARNING

Either:

* Pollution Alert Active
* Fire Alert Active

### EMERGENCY

Either:

* Emergency Button Pressed
* Combined Emergency Condition Active

---

## Blynk Dashboard

### Virtual Pins

| Virtual Pin | Parameter          |
| ----------- | ------------------ |
| V0          | Temperature        |
| V1          | Gas Value          |
| V2          | Parking Distance   |
| V3          | Parking Status     |
| V4          | Air Quality Status |
| V5          | Fire Status        |
| V6          | Barrier Status     |
| V7          | City Status        |
| V8          | Emergency Alert    |
| V9          | Relay Status       |

---

## Simulation

### Wokwi

1. Create a new ESP32 project.
2. Add all required components.
3. Configure wiring according to the project schematic.
4. Add Blynk credentials.
5. Upload Arduino code.
6. Start simulation.
7. Adjust sensor values to test different scenarios.

---

## Test Cases

### Test Case 1 – Parking Occupied

* Set distance < 10 cm
* Verify:

  * Red LED ON
  * Parking Full displayed

### Test Case 2 – Pollution Alert

* Set MQ2 value > 600
* Verify:

  * Buzzer ON
  * Pollution Alert displayed

### Test Case 3 – Fire Alert

* Set temperature > 35°C
* Verify:

  * Relay ON
  * Buzzer ON
  * Fire Alert displayed

### Test Case 4 – Emergency Button

* Press push button
* Verify:

  * Servo rotates to 90°
  * Emergency Reported displayed

### Test Case 5 – City Emergency Mode

* Set:

  * Gas > 600
  * Temperature > 35°C

Verify:

* Relay ON
* Buzzer ON
* Servo = 90°
* Red LED ON
* OLED Evacuation Message

---

## Applications

* Smart Cities
* Public Safety Systems
* Environmental Monitoring
* Smart Parking Management
* Emergency Response Systems
* Industrial Safety Monitoring
* Disaster Management Systems

---

## Future Enhancements

* AI-Based Emergency Prediction
* Machine Learning Analytics
* GPS-Based Emergency Tracking
* Smart Traffic Signal Integration
* Mobile Application Support
* Municipal Control Center Integration
* Automated Emergency Notifications
* Cloud-Based Data Analytics

---

## Conclusion

The Smart City Emergency Response & Safety Management System demonstrates how IoT technologies can be integrated to create a comprehensive urban safety platform. By combining environmental monitoring, parking management, emergency reporting, and cloud connectivity, the system improves situational awareness, accelerates emergency response, and enhances public safety in smart city environments.

---

## Authors

Final Year Mini Project

Department of Computer Science and Engineering

Academic Year: 2026
