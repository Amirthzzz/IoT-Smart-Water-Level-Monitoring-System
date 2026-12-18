💧 IoT-Based Smart Water Level Monitoring System

 Real-Time Water Level Monitoring Using ESP32, Ultrasonic Sensor, OLED Display and Blynk IoT

 📌 Project Overview

The **Smart Water Level Monitoring System** is an IoT-based project designed to monitor the water level inside a tank in real time.

This project uses an ESP32 microcontroller and an ultrasonic sensor to measure the distance between the sensor and the water surface. Based on the measured distance, the system calculates the water level as a percentage.

The water level and tank status are displayed on an OLED screen and transmitted to the Blynk IoT application. A notification is triggered when the water level reaches 80%, helping users identify potential overflow conditions.

 🎯 Objectives

- Monitor the water level in a tank in real time.
- Measure water distance using an ultrasonic sensor.
- Display water level percentage on an OLED screen.
- Monitor tank conditions remotely using Blynk IoT.
- Generate a notification when the water level reaches 80%.
- Reduce water wastage through timely monitoring.

 🛠️ Components Required

| S.No | Component | Quantity |
|---|---|---|
| 1 | ESP32 Development Board | 1 |
| 2 | HC-SR04 Ultrasonic Sensor | 1 |
| 3 | OLED Display (128×64, I2C) | 1 |
| 4 | Jumper Wires | As required |
| 5 | USB Cable | 1 |
| 6 | Water Tank / Container | 1 |

 ⚙️ Working Principle

1. The ultrasonic sensor sends ultrasonic waves towards the water surface.
2. The waves reflect back after hitting the water surface.
3. The ESP32 calculates the distance using the time taken by the reflected waves.
4. The measured distance is converted into a water level percentage.
5. The OLED display shows the distance, water level and tank status.
6. The ESP32 sends the collected information to the Blynk IoT application through Wi-Fi.
7. When the water level reaches 80%, a high-level notification is generated through Blynk.

 🔌 Circuit Connections

Ultrasonic Sensor – ESP32

| Ultrasonic Sensor | ESP32 |
|---|---|
| TRIG | GPIO 5 |
| ECHO | GPIO 18 |
| GND | GND |
| VCC | Suitable supply for sensor |

OLED Display – ESP32

| OLED Display | ESP32 |
|---|---|
| SDA | GPIO 21 |
| SCL | GPIO 22 |
| VCC | Suitable supply for display |
| GND | GND |

**Important:** The ESP32 GPIO pins are 3.3V logic. Use a suitable voltage divider or level shifter on the HC-SR04 ECHO signal if the sensor outputs 5V. Verify the supply requirements of your particular modules.

 📊 Water Level Calculation

The system calculates the water level using:

Water Level (%) =

\[
\frac{\text{Empty Distance - Measured Distance}}
{\text{Empty Distance - Full Distance}}\times100
\]

Calibration Values

- Empty Tank Distance = 100 cm
- Full Tank Distance = 10 cm

Tank Status

| Water Level | Tank Status |
|---|---|
| 0% – 20% | LOW |
| Above 20% – 70% | MEDIUM |
| Above 70% – 100% | HIGH |

📱 Blynk IoT Integration

The project uses the Blynk IoT platform for remote monitoring.

 Virtual Pins

| Virtual Pin | Parameter |
|---|---|
| V0 | Distance (cm) |
| V1 | Water Level (%) |
| V2 | Tank Status |

 Notification

- Event Name: `water_high`
- Notification Threshold: 80%
- Purpose: Alerts the user when the tank water level reaches 80%.

💻 Software Requirements

- Arduino IDE
- ESP32 Board Package
- Blynk IoT Platform
- Adafruit GFX Library
- Adafruit SSD1306 Library
- Blynk Library for ESP32

 🚀 Installation and Setup

1. Install Arduino IDE.
2. Install the ESP32 board package.
3. Install the required Arduino libraries.
4. Create a Blynk IoT template and device.
5. Configure the Blynk virtual pins V0, V1 and V2.
6. Create the `secrets.h` file using your private credentials.
7. Open `Smart_Water_Level.ino` in Arduino IDE.
8. Select the appropriate ESP32 board and COM port.
9. Upload the program to the ESP32.
10. Open the Blynk application and monitor the water level.

 ✨ Key Features

- Real-time water level measurement.
- Automatic percentage calculation.
- OLED-based visual monitoring.
- Wireless monitoring through Blynk IoT.
- LOW, MEDIUM and HIGH tank status.
- High-water-level notification.
- Sensor error detection.

 🔮 Future Improvements

- Automatic water pump control.
- Water usage tracking and analytics.
- Historical water-level monitoring.
- Mobile application enhancements.
- Intelligent water consumption monitoring.

 🌍 Applications

- Residential water tanks.
- Educational IoT projects.
- Small-scale water storage systems.
- Water management applications.
- Smart home automation.

 📌 Project Outcome

The Smart Water Level Monitoring System provides a simple and effective way to monitor tank water levels using IoT technology. It combines sensor-based measurement, wireless communication and visual monitoring to support better water management and help prevent overflow.

👩‍💻 Project Domain

**Electronics and Communication Engineering (ECE)**

**Technologies:** Embedded Systems | IoT | ESP32 | Arduino IDE | Blynk IoT

---

⭐ If you find this project interesting, feel free to explore the repository!
