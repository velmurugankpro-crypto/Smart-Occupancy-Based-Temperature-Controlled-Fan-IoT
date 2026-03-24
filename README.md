# Smart Occupancy-Based Temperature Controlled Fan (IoT)

## Overview

This project implements a smart fan system that automatically controls fan speed based on room temperature and human presence detection. The system also calculates energy consumption and uploads data to the cloud for remote monitoring.

The system uses an Arduino microcontroller with a PIR motion sensor and a TMP36 temperature sensor. A DC fan is controlled using PWM, and system data is displayed on a 16x2 LCD display.

Additionally, an ESP8266 WiFi module sends temperature, fan speed, and energy consumption data to the ThingSpeak IoT platform.

---

## Features

* Human presence detection using PIR sensor
* Temperature monitoring using TMP36
* Automatic fan speed control using PWM
* LCD display for real-time system status
* Energy consumption monitoring in Watt-hours (Wh)
* IoT monitoring using ThingSpeak cloud

---

## Hardware Components

* Arduino Uno
* PIR Motion Sensor
* TMP36 Temperature Sensor
* LCD 16x2 Display
* ESP8266 WiFi Module
* TIP120 Transistor
* DC Fan Motor
* Flyback Diode
* 220Ω and 1k Resistors
* 10k Potentiometer

---

## Pin Configuration

| Component          | Arduino Pin |
| ------------------ | ----------- |
| PIR Sensor         | D2          |
| Temperature Sensor | A0          |
| Fan PWM Control    | D3          |
| LCD RS             | D7          |
| LCD EN             | D8          |
| LCD D4             | D9          |
| LCD D5             | D10         |
| LCD D6             | D11         |
| LCD D7             | D12         |

ESP8266 Connections:

| ESP8266 | Arduino |
| ------- | ------- |
| TX      | D10     |
| RX      | D11     |
| VCC     | 3.3V    |
| GND     | GND     |

---

## System Working

1. The PIR sensor detects human presence in the room.
2. If a person is detected, the Arduino reads the temperature from the TMP36 sensor.
3. Fan speed is automatically adjusted based on the temperature.
4. Energy consumption is calculated based on fan power and running time.
5. System data is displayed on the LCD display.
6. The ESP8266 sends temperature, fan speed, and energy data to ThingSpeak.

---

## Energy Calculation

Energy consumption is calculated using:

Energy (Wh) = Power (W) × Time (seconds) / 3600

Example:

If the fan power is 60W and runs for 1 hour:

Energy = 60 Wh

---

## IoT Monitoring

Data is uploaded to ThingSpeak where real-time graphs can be viewed for:

* Temperature
* Fan Speed
* Energy Consumption

---

## Applications

* Smart home automation
* Energy efficient cooling systems
* Office and classroom ventilation
* Occupancy based power saving systems

---

## Author

Velmurugan K
