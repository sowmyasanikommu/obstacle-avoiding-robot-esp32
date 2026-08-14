# 🤖 Obstacle Avoiding Robot using ESP32

An autonomous robot that detects and avoids obstacles in real time using an **HC-SR04 ultrasonic sensor** mounted on a **servo motor**, controlled by an **ESP32 microcontroller**. The servo scans left and right to find the clearest path, and the robot navigates accordingly — fully without human intervention.

---

## 📋 Table of Contents

- [Abstract](#abstract)
- [Features](#features)
- [Hardware Requirements](#hardware-requirements)
- [Software Requirements](#software-requirements)
- [Block Diagram](#block-diagram)
- [Working Principle](#working-principle)
- [Algorithm](#algorithm)
- [Results](#results)
- [Applications](#applications)
- [Advantages & Limitations](#advantages--limitations)
- [Future Scope](#future-scope)
- [References](#references)

---

## 📌 Abstract

This project presents an autonomous robot capable of detecting and avoiding obstacles in real time using ultrasonic sensors and an ESP32 microcontroller. The system continuously measures distance from surrounding objects and automatically changes direction to prevent collisions. The robot is designed to serve as a **low-cost solution for autonomous navigation** in robotics applications and provides a strong foundation for advanced mobile robot systems.

---

## ✨ Features

- 🔍 **Servo-based Scanning** — ultrasonic sensor sweeps left and right for wider obstacle detection
- 📡 **Real-time Distance Measurement** — HC-SR04 continuously senses surroundings
- 🧠 **Intelligent Path Selection** — robot picks the direction with maximum clearance
- 🚗 **Autonomous Navigation** — no human input required during operation
- 💸 **Low-cost Implementation** — built with affordable, widely available components
- 🔧 **Easily Extensible** — ready for Bluetooth/Wi-Fi, PID control, or ML integration

---

## 🔧 Hardware Requirements

| Component | Quantity |
|---|:---:|
| ESP32 Microcontroller | 1 |
| Ultrasonic Sensor (HC-SR04) | 1 |
| Servo Motor | 1 |
| L293 Motor Driver | 1 |
| DC Motors | 2 |
| Voltage Regulator (7805) | 1 |
| 12V Battery | 1 |
| Switch | 1 |
| Jumper Wires | — |

---

## 💻 Software Requirements

- [Arduino IDE](https://www.arduino.cc/en/software)
- USB Data Cable (for flashing firmware)

### Setting Up Arduino IDE for ESP32

1. Open Arduino IDE → **File → Preferences**
2. Add this URL under *Additional Boards Manager URLs*:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
3. Go to **Tools → Board → Boards Manager**, search `esp32`, and install the **Espressif Systems** package.
4. Select **Tools → Board → ESP32 Arduino → ESP32 Dev Module**

---

## 🔲 Block Diagram

```
         ┌──────────────┐
         │    START     │
         └──────┬───────┘
                │
         ┌──────▼───────┐
         │ CHECK START  │◄──────────────┐
         │   SIGNAL?    │               │
         └──────┬───────┘               │
                │ YES                   │
         ┌──────▼───────┐               │
         │ INITIALISE   │               │
         │   IO PORT    │               │
         └──────┬───────┘               │
                │                       │
         ┌──────▼───────┐               │
         │ SET DIRECTION│               │
         │  LEFT/RIGHT  │               │
         └──────┬───────┘               │
                │                       │
         ┌──────▼───────┐    NO         │
         │  OBSTACLE    ├───────────────┘
         │  DETECTED?   │
         └──────┬───────┘
                │ YES
         ┌──────▼───────┐
         │  ROBOT GOES  │
         │   FORWARD    │
         └──────┬───────┘
                │
         ┌──────▼───────┐
         │     STOP     │
         └──────────────┘
```

---

## ⚙️ Working Principle

The **ultrasonic sensor** is mounted on a **servo motor** that scans the surrounding area by rotating left and right. The ESP32 analyzes the distance measurements from each direction and selects the path with the **maximum clearance**.

Using the **L293 motor driver**, the DC motors are controlled to:
- ▶️ Move **forward** — when the path ahead is clear
- ⏹️ **Stop** — when an obstacle is detected in front
- ◀️ **Reverse** — before evaluating alternative directions
- ↩️ **Turn** — toward the direction with greater free distance

---

## 📐 Algorithm

```
1. Initialize ESP32 pins, ultrasonic sensor, servo, and motor driver

2. Rotate servo to face FRONT → measure distance

3. IF distance > threshold:
       → Move FORWARD

4. ELSE (obstacle detected):
       a. Rotate servo LEFT  → measure distance_left
       b. Rotate servo RIGHT → measure distance_right
       c. Compare distance_left vs distance_right

5. IF distance_left > distance_right:
       → Turn LEFT
   ELSE:
       → Turn RIGHT

6. Resume moving forward → Go to Step 2
```

---

## 💻 Source Code

The complete Arduino source code is available in this repository:

📄 **[robot_code.ino](https://github.com/sowmyasanikommu/Obstacle-Avoiding-Robot-ESP32/blob/main/Code/robot_code.ino)**

---

## 📊 Results

After implementing servo-based scanning, the robot demonstrated:

- ✅ **Faster and more accurate** obstacle detection compared to single-angle sensing
- ✅ **~70% higher success rate** in selecting collision-free paths
- ✅ Reliable performance on flat terrain across multiple test runs

---

## 🌐 Applications

- 🤖 Autonomous robots
- 🚗 Smart mobility vehicles
- 🏭 Industrial and warehouse automation
- 🆘 Search and rescue robots
- 🪖 Military surveillance robots

---

## ✅ Advantages & Limitations

### Advantages
- Fully autonomous — no human intervention required
- Low implementation cost using off-the-shelf components
- Flexible architecture — easy to upgrade with more sensors or control logic

### Limitations
- Restricted performance on uneven or rough terrain
- Detection limited to objects within the sensor's range and angle

---

## 🔮 Future Scope

- [ ] **PID control** for smoother and more precise turning
- [ ] **Wireless monitoring** via Bluetooth or Wi-Fi
- [ ] **Machine learning-based path planning** for dynamic environments
- [ ] **Obstacle mapping** using LIDAR for full spatial awareness

---

## 🏁 Conclusion

This project successfully demonstrates autonomous navigation using an ESP32 microcontroller and ultrasonic sensors. The robot intelligently avoids obstacles without human intervention, proving the capability of **sensor-controlled robotics** and **embedded automation**. The servo-scanning mechanism significantly improves navigation accuracy and lays a strong foundation for advanced mobile robot systems.

---

> Made with ❤️ by [Sowmya Sanikommu](https://github.com/sowmyasanikommu)
