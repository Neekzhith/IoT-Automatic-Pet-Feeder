# IoT Automatic Pet Feeder System 🐾

This project implements a smart, IoT-enabled pet feeding system using the ESP32 microcontroller. The device allows users to control feeding schedules remotely via a cloud dashboard or automate them based on set timings, ensuring pets are fed consistently.

**Platform:** ESP32 / Arduino IDE / Adafruit IO

## 🌐 Overview

Consistent feeding is essential for pet health, but busy schedules can make it difficult for owners to be present at every meal time. This project solves that problem by creating an automated feeder connected to the Internet of Things (IoT). Using an ESP32 NodeMCU and MQTT protocols, the system allows for real-time remote triggering of the feeding mechanism and synchronizes with network time for automated scheduled feeding.

## ⚙️ System Components

* **Controller (ESP32 NodeMCU):** The core processing unit that handles Wi-Fi connectivity and logic control.
* **Actuator (Servo Motor):** Rotates a mechanical arm or container to dispense a precise portion of food.
* **Display (16x2 LCD with I2C):** Provides real-time feedback on connection status and current system time.
* **IoT Dashboard (Adafruit IO):** A cloud-based interface for remote manual control.

## 🔄 Functionality

The system operates in two primary modes:

1.  **Manual Remote Mode:** The user sends an "ON" command via the Adafruit IO dashboard. The ESP32 receives this via MQTT, triggering the servo to open the feeder door for 2 seconds before closing it.
2.  **Automated Schedule:** The system retrieves precise time using NTP (Network Time Protocol). When the current time matches the pre-programmed feeding hours (Morning/Afternoon/Evening), the feeder activates automatically.

## 🎥 Project Demo

Click the link below to view the working prototype and demonstration.

[▶️ Watch Project Demo Video](Project_Demo.mp4)

## 🛠 Requirements

To build and simulate this project, you will need:
* **Hardware:** ESP32 NodeMCU, Servo Motor (SG90/MG995), LCD 16x2 (I2C), Jumper Wires.
* **Software:** Arduino IDE.
* **Libraries:** `WiFi.h`, `Adafruit_MQTT`, `NTPClient`, `LiquidCrystal_I2C`.

## 📂 Folder Structure

* `Code/Pet_Feeder.ino` — Main source code for the ESP32.
* `Images/` — Project photos and diagrams.
* `Project_Demo.mp4` — Video demonstration of the working system.
* `README.md` — Project documentation.