# IoT Automatic Pet Feeder 🐾

An IoT-based smart device designed to automatically feed pets using internet connectivity. It allows owners to control feeding schedules remotely via a smartphone app.

**Subject:** IoT Enabled Prototyping (22IEP38)
**Status:** Completed Prototype

## 🌟 Features
* **Remote Control:** Dispense food manually using the Adafruit IO dashboard.
* **Automated Scheduling:** Feeds pets at specific times (Morning/Afternoon/Evening) or remotely triggered.
* **Real-time Display:** 16x2 LCD shows the current time and connection status.
* **Servo Mechanism:** Rotates to dispense a specific amount of food.

## 🛠 Hardware Components
* **Controller:** ESP32 NodeMCU
* **Actuator:** Servo Motor
* **Display:** LCD 16x2 with I2C Module
* **Connectivity:** WiFi & Adafruit MQTT

## ⚡ Technical Details
* **Platform:** Adafruit IO (MQTT Protocol)
* **Time Sync:** NTP (Network Time Protocol) for accurate scheduling.
* **Modes:**
    1.  **Manual:** Responds to "on" command to open the door for 2 seconds.
    2.  **Scheduled:** Automatically triggers when the system time matches the set feeding hour.

## 👥 Team Members
* **Neekshith**
* **Kishan Kumar**
* **Chandan**
* **Mukunda Sharma**

## 🎥 Project Demo
[Click here to watch the working video](Project_Demo.mp4)