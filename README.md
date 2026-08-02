# 🔌 IoT Cable Drum Monitoring System

> **Best Team Award — Coventry University Engineering Expo 2025**

A real-time industrial IoT monitoring system designed for cable drum asset management, inspired by an **Elsewedy Electric** use case. The system tracks cable temperature, motion/tilt, and location data using embedded sensors on an ESP32, transmitting live telemetry to a cloud dashboard via MQTT.

---

## 📋 Table of Contents

- [Overview](#overview)
- [System Architecture](#system-architecture)
- [Hardware Components](#hardware-components)
- [Software & Technologies](#software--technologies)
- [Features](#features)
- [Project Structure](#project-structure)
- [Getting Started](#getting-started)
- [Cloud Dashboard](#cloud-dashboard)
- [Results](#results)
- [Team](#team)

---

## Overview

Cable drums in industrial environments are expensive assets that are often damaged due to overheating, improper handling, or untracked location. This system provides **continuous real-time monitoring** of cable drum conditions, enabling proactive maintenance and asset tracking.

**Problem:** Industrial cable drums have no visibility into thermal conditions, physical handling, or location — leading to asset damage and waste.

**Solution:** An end-to-end IoT pipeline that streams live sensor data to a cloud dashboard with instant threshold-based alerts.

---

## System Architecture

```
┌─────────────────────────────────────────────┐
│              EDGE DEVICE (ESP32)            │
│                                             │
│  LM35 Temp ──┐                             │
│  MPU6050 ────┼──► Sensor Fusion ──► MQTT  ──────► ThingsBoard Cloud
│  GPS ────────┘         │                   │         │
│  LCD Display ◄─────────┘                   │    Dashboard + Alerts
└─────────────────────────────────────────────┘
         │
    I2C / UART
```

---

## Hardware Components

| Component | Purpose |
|---|---|
| **ESP32** | Main microcontroller — WiFi + processing |
| **LM35** | Analog temperature sensor — cable thermal monitoring |
| **MPU6050** | Gyroscope + Accelerometer — tilt and motion detection via I2C |
| **GPS Module** | Real-time location tracking via UART |
| **LCD Display** | Local real-time data display |

---

## Software & Technologies

| Layer | Technology |
|---|---|
| Firmware | Embedded C / Arduino (ESP32) |
| Communication Protocol | MQTT |
| Cloud Platform | ThingsBoard |
| Sensor Interface | I2C (MPU6050, LCD), UART (GPS), Analog ADC (LM35) |
| IDE | Arduino IDE |

---

## Features

- 🌡️ **Real-time temperature monitoring** via LM35 with configurable thermal threshold alerts
- 📐 **Motion & tilt detection** via MPU6050 gyroscope/accelerometer — detects improper handling
- 📍 **GPS location tracking** — real-time asset location on cloud map
- ☁️ **Cloud dashboard** via ThingsBoard — live telemetry, historical charts, and alert rules
- ⚡ **Sub-5-second alert latency** on threshold breaches
- 🖥️ **Local LCD display** for on-site real-time readings
- 📊 **Data-driven analytics** modelling consumption patterns

---

## Project Structure

```
IOT-Cable-Drum-Monitoring-System/
│
├── Error_404_Final_Code.ino      # Main ESP32 firmware (entry point)
│
├── ThingsBoard_esp_code/         # ThingsBoard MQTT integration code
│
├── gps.c / gps.h                 # GPS module driver (UART)
├── lm35.c / lm35.h               # LM35 temperature sensor driver
├── mpu6050.c / mpu6050.h         # MPU6050 gyroscope/accelerometer driver (I2C)
├── lcd.c / lcd.h                 # LCD display driver
├── i2c.c / i2c.h                 # I2C communication layer
└── uart.c / uart.h               # UART communication layer
```

---

## Getting Started

### Prerequisites

- Arduino IDE (v2.0+)
- ESP32 board package installed
- Required libraries:
  - `PubSubClient` — MQTT communication
  - `TinyGPS++` — GPS parsing
  - `Wire` — I2C communication
  - `MPU6050` — Gyroscope/Accelerometer

### Installation

1. Clone the repository:
```bash
git clone https://github.com/HadyOmar21/IOT-Cable-Drum-Monitoring-System.git
```

2. Open `Error_404_Final_Code.ino` in Arduino IDE

3. Configure your credentials in the main file:
```cpp
#define WIFI_SSID     "your_wifi_ssid"
#define WIFI_PASSWORD "your_wifi_password"
#define MQTT_SERVER   "your_thingsboard_host"
#define TOKEN         "your_device_token"
```

4. Flash to your ESP32 board

### ThingsBoard Setup

1. Create a free account at [thingsboard.io](https://thingsboard.io)
2. Create a new Device and copy the access token
3. Import the dashboard JSON from `ThingsBoard_esp_code/`
4. Paste the token into your firmware config and flash

---

## Cloud Dashboard

The ThingsBoard dashboard provides:
- Live temperature gauge with threshold alerts
- GPS location map widget
- Motion/tilt status indicator
- Historical data charts for all sensors
- Email/SMS alerts on threshold breach

---

## Results

| Metric | Result |
|---|---|
| Alert latency on threshold breach | < 5 seconds |
| Temperature sensor accuracy | ±0.5°C (LM35) |
| Motion detection response | Real-time via MPU6050 |
| Projected cable waste reduction | ~15% via predictive monitoring |
| Expo Recognition | 🏆 Best Team — Coventry University Expo 2025 |

---

## Team

**Team Error 404** — Coventry University, Year 1 Engineering Expo 2025

**Hady Omar Mohamed**
- 🔗 [LinkedIn](https://linkedin.com/in/hady-omar)
- 💻 [GitHub](https://github.com/HadyOmar21)

---

## 📄 License

This project is open source and available under the [MIT License](LICENSE).

---

*Built with ❤️ as part of Year 1 Engineering at Coventry University*

