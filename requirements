# Project Dependencies

This document lists the software, board package, and libraries required to build and upload the Obstacle Avoiding Robot firmware.

## 1. Software Requirements

| Software | Purpose |
|---|---|
| Arduino IDE 2.x | Writing, compiling, and uploading firmware |
| ESP32 Arduino Core | ESP32 board support |
| USB Driver | Communication between computer and ESP32 board |

## 2. Board Requirements

- Board: ESP32 Development Board
- Arduino IDE board selection: ESP32 Dev Module
- Framework: Arduino

## 3. Required Library

| Library | Purpose | Installation |
|---|---|---|
| ESP32Servo | Controlling the MG90S servo motor | Arduino Library Manager |

### Install ESP32Servo

1. Open Arduino IDE.
2. Navigate to Sketch → Include Library → Manage Libraries.
3. Search for `ESP32Servo`.
4. Install the library.

## 4. Built-in Libraries

The firmware also uses standard Arduino/ESP32 functionality, including:

- `Arduino.h` – GPIO configuration, delays, and Serial communication.
- `pulseIn()` – Measuring ultrasonic echo pulse duration.

These are provided by the ESP32 Arduino framework.

## 5. Hardware Dependencies

- ESP32 Development Board
- HC-SR04 Ultrasonic Sensor
- MG90S Servo Motor
- L293D Motor Driver
- Two DC Motors
- Suitable regulated power supply
- Battery and connecting wires

## 6. Compilation

Open `code/robot_code.ino` in Arduino IDE, select the ESP32 Dev Module, install the required library, and compile the firmware.

**Note:** The revised firmware should be compiled and tested with the actual hardware before considering the project fully validated.
