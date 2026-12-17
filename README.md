# 🤖 Obstacle Avoiding Robot Using ESP32

An autonomous mobile robot that detects obstacles using an HC-SR04 ultrasonic sensor and changes its direction to avoid collisions. The ESP32 acts as the main controller, while a servo motor rotates the ultrasonic sensor to scan the surrounding area. An L293D motor driver controls the two DC motors based on the distance measurements.

---

## 📌 Table of Contents

- [Project Overview](#-project-overview)
- [Objectives](#-objectives)
- [Features](#-features)
- [Hardware Components](#-hardware-components)
- [Software Requirements](#-software-requirements)
- [System Architecture](#-system-architecture)
- [Circuit and Pin Configuration](#-circuit-and-pin-configuration)
- [Working Principle](#-working-principle)
- [Algorithm](#-algorithm)
- [Project Workflow](#-project-workflow)
- [Installation and Setup](#-installation-and-setup)
- [How to Run](#-how-to-run)
- [Code Explanation](#-code-explanation)
- [Testing and Results](#-testing-and-results)
- [Safety and Implementation Notes](#-safety-and-implementation-notes)
- [Applications](#-applications)
- [Limitations](#-limitations)
- [Future Enhancements](#-future-enhancements)
- [Repository Structure](#-repository-structure)
- [Learning Outcomes](#-learning-outcomes)
- [References](#-references)

---

## 📖 Project Overview

The **Obstacle Avoiding Robot Using ESP32** is an embedded systems project that demonstrates basic autonomous navigation using sensors, a microcontroller, and motor control.

The robot continuously measures the distance between itself and nearby objects using an HC-SR04 ultrasonic sensor.

The sensor is mounted on an MG90S servo motor, allowing it to scan different directions.

When the path ahead is clear, the robot moves forward. When an obstacle is detected within the configured distance, the robot stops, scans the left and right directions, compares the measured distances, and turns toward the direction with more available space.

If obstacles are detected in both directions, the robot moves backward before continuing its navigation.

The system is programmed using Arduino IDE and the ESP32 development board.

## 🎯 Objectives

- Design an autonomous robot capable of detecting nearby obstacles.
- Interface an ultrasonic sensor with an ESP32 microcontroller.
- Use a servo motor to scan the surrounding environment.
- Control two DC motors using an L293D motor driver.
- Implement basic decision-making logic for obstacle avoidance.
- Understand embedded C/C++ programming and hardware interfacing.

## ✨ Features

- **Autonomous movement:** Operates without continuous human control.
- **Obstacle detection:** Measures the distance to nearby objects using an ultrasonic sensor.
- **Servo-based scanning:** Rotates the sensor to inspect left and right directions.
- **Automatic direction selection:** Compares the available distances and chooses a direction.
- **Motor control:** Supports forward, backward, left-turn, right-turn, and stop operations.
- **Serial monitoring:** Displays distance measurements and movement decisions for debugging.
- **ESP32-based control:** Uses GPIO pins to interface with sensors, servo, and motor driver.

## 🔧 Hardware Components

| Component | Quantity | Purpose |
|---|---:|---|
| ESP32 Development Board | 1 | Main controller |
| HC-SR04 Ultrasonic Sensor | 1 | Obstacle detection |
| MG90S Servo Motor | 1 | Rotates the ultrasonic sensor |
| L293D Motor Driver IC | 1 | Controls DC motor direction |
| DC Geared Motors | 2 | Robot movement |
| Robot Chassis and Wheels | 1 set | Mechanical structure |
| 12V Battery | 1 | Main power source |
| 7805 Voltage Regulator | 1 | Regulated 5V supply, subject to current and thermal requirements |
| Switch | 1 | Power control |
| Jumper Wires | As required | Electrical connections |

## 💻 Software Requirements

| Software / Library | Purpose |
|---|---|
| Arduino IDE | Writing and uploading the program |
| ESP32 Board Package | ESP32 development support |
| ESP32Servo Library | Servo motor control |
| Serial Monitor | Debugging and monitoring sensor values |

**Programming language:** Embedded C/C++ using the Arduino framework.

## 🏗️ System Architecture

The ESP32 receives distance information from the ultrasonic sensor and controls the servo motor and motor driver based on the sensor readings.

```mermaid
flowchart TD
    A[Power Supply] --> B[ESP32 Microcontroller]
    B <--> C[HC-SR04 Ultrasonic Sensor]
    B --> D[MG90S Servo Motor]
    D --> C
    B --> E[L293D Motor Driver]
    E --> F[Left DC Motor]
    E --> G[Right DC Motor]
    C --> H[Distance Measurement]
    H --> I[Obstacle Detection and Decision Logic]
    I --> B
```

### Main Modules

1. **Sensing Module:** The HC-SR04 measures the distance to objects in front of the robot.
2. **Scanning Module:** The MG90S servo rotates the ultrasonic sensor to scan different directions.
3. **Processing Module:** The ESP32 calculates distances and executes obstacle-avoidance logic.
4. **Motor Control Module:** The L293D receives control signals from the ESP32 and drives the two DC motors.

## 🔌 Circuit and Pin Configuration

### ESP32 GPIO Connections

The following table describes the signal pin mapping used by the project firmware.

| Component | Pin | ESP32 GPIO |
|---|---|---:|
| HC-SR04 | TRIG | GPIO 19 |
| HC-SR04 | ECHO | GPIO 18 |
| MG90S Servo | Signal | GPIO 23 |
| L293D | Input 1 (Pin 2) | GPIO 22 |
| L293D | Input 2 (Pin 7) | GPIO 21 |
| L293D | Input 3 (Pin 10) | GPIO 14 |
| L293D | Input 4 (Pin 15) | GPIO 15 |

### L293D Motor Driver Connections

For the bare 16-pin L293D IC:

| L293D Pin | Function | Connection |
|---:|---|---|
| 1 | Enable 1,2 | Logic HIGH |
| 2 | Input 1 | ESP32 GPIO 22 |
| 3 | Output 1 | Motor A terminal |
| 4, 5 | Ground | Common GND |
| 6 | Output 2 | Motor A other terminal |
| 7 | Input 2 | ESP32 GPIO 21 |
| 8 | Motor supply (VCC2) | Motor supply, within IC and motor ratings |
| 9 | Enable 3,4 | Logic HIGH |
| 10 | Input 3 | ESP32 GPIO 14 |
| 11 | Output 3 | Motor B terminal |
| 12, 13 | Ground | Common GND |
| 14 | Output 4 | Motor B other terminal |
| 15 | Input 4 | ESP32 GPIO 15 |
| 16 | Logic supply (VCC1) | Regulated 5V |

**Important:** The firmware controls the four L293D input pins but does not configure the two enable pins. For the motors to operate, the enable pins must be connected HIGH. Verify this connection in the actual circuit.

### Important Electrical Connections

- Connect all circuit grounds together.
- The HC-SR04 ECHO output is typically 5V. Use a voltage divider or suitable level shifter before connecting it to the ESP32's 3.3V GPIO.
- Do not connect a 12V battery directly to an ESP32 GPIO or its 3.3V pin.
- Supply the servo using a suitable regulated supply that can handle its current demand.
- Check the motor voltage and stall current before selecting the motor supply and driver arrangement.
- Verify the 7805 regulator's current and heat dissipation limits before using it to power multiple components.

**Circuit diagram:** Refer to the `Circuit_Diagram/` folder for the project circuit documentation. Confirm the actual power distribution and enable-pin wiring against the physical circuit before building or modifying the robot.

## ⚙️ Working Principle

The robot follows a continuous sensing and movement cycle.

### 1. Initialization

When powered on:

- ESP32 initializes its GPIO pins.
- Ultrasonic sensor pins are configured.
- Servo motor is attached to GPIO 23.
- Servo moves to the center position.
- Motor outputs are initially stopped.

### 2. Distance Measurement

The HC-SR04 sends an ultrasonic pulse and receives the reflected signal.

The ESP32 measures the time taken by the signal to return.

Distance is calculated using:

\[
Distance = \frac{Time \times 0.034}{2}
\]

The result is expressed in centimeters.

### 3. Obstacle Detection

The measured front distance is compared with a predefined threshold of **20 cm**.

- If the distance is greater than or equal to 20 cm, the robot moves forward.
- If the distance is below 20 cm, the robot stops and begins scanning.

### 4. Direction Scanning

The servo rotates the sensor toward:

- Left: 135°
- Center: 90°
- Right: 45°

The ultrasonic sensor measures the distance in the left and right directions.

### 5. Decision Making

The ESP32 compares the two measurements.

- If the left side has more clearance, the robot turns left.
- Otherwise, it turns right.
- If both sides are blocked within the threshold, the robot moves backward.

After performing the movement, the robot continues checking the front distance.

## 🧠 Algorithm

```text
START

Initialize ESP32 GPIO pins
Initialize ultrasonic sensor
Initialize servo motor
Stop both motors
Set servo to center position

REPEAT:

    Measure front distance

    IF front distance >= 20 cm:
        Move forward

    ELSE:
        Stop the robot

        Rotate servo to LEFT (135 degrees)
        Measure left distance

        Rotate servo to RIGHT (45 degrees)
        Measure right distance

        IF left distance > 20 cm OR right distance > 20 cm:

            IF left distance > right distance:
                Turn LEFT
            ELSE:
                Turn RIGHT

        ELSE:
            Move BACKWARD

        Stop the robot

END REPEAT
```

## 🔄 Project Workflow

1. Power on the robot.
2. ESP32 initializes the connected hardware.
3. Ultrasonic sensor measures the front distance.
4. ESP32 checks whether an obstacle is within 20 cm.
5. If the path is clear, both motors move forward.
6. If an obstacle is detected, both motors stop.
7. Servo rotates the ultrasonic sensor left and right.
8. ESP32 compares the two distance measurements.
9. The robot turns toward the direction with greater clearance.
10. If both directions are blocked, the robot moves backward.
11. The sensing and navigation cycle repeats.

## 🛠️ Installation and Setup

### Step 1: Install Arduino IDE

Download and install Arduino IDE:

https://www.arduino.cc/en/software

### Step 2: Install ESP32 Board Support

1. Open Arduino IDE.
2. Go to **File → Preferences**.
3. Add the following URL under Additional Boards Manager URLs:

```text
https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
```

4. Open **Tools → Board → Boards Manager**.
5. Search for `esp32`.
6. Install the package provided by Espressif Systems.

### Step 3: Select the ESP32 Board

Go to:

**Tools → Board → ESP32 Arduino → ESP32 Dev Module**

Select the appropriate COM port under **Tools → Port**.

### Step 4: Install the Servo Library

1. Open **Sketch → Include Library → Manage Libraries**.
2. Search for `ESP32Servo`.
3. Install the ESP32Servo library.

### Step 5: Download the Project

Clone the repository:

```bash
git clone https://github.com/sowmyasanikommu/obstacle-avoiding-robot-esp32.git
```

Alternatively, download the repository as a ZIP file from GitHub.

## ▶️ How to Run

1. Open the project folder.
2. Navigate to `code/`.
3. Open `robot_code.ino` in Arduino IDE.
4. Verify the GPIO configuration against the actual circuit.
5. Confirm the L293D enable pins are connected correctly.
6. Check the power supply and common ground connections.
7. Connect the ESP32 to the computer using a USB data cable.
8. Select the ESP32 board and correct COM port.
9. Click **Verify** to compile the program.
10. Click **Upload** to flash the firmware.
11. Open Serial Monitor and select **115200 baud**.
12. Observe the distance readings and movement messages.

**Note:** Disconnect or safely isolate motor power during initial wiring checks. Raise the robot's wheels off the ground for the first motor-direction test.

## 🧩 Code Explanation

The main source file is:

`code/robot_code.ino`

### Important Functions

| Function | Responsibility |
|---|---|
| `setup()` | Initializes serial communication, GPIO pins, servo and motor outputs |
| `loop()` | Runs the continuous obstacle-detection and navigation logic |
| `measureDistance()` | Measures the distance using the HC-SR04 sensor |
| `lookAt()` | Rotates the servo to a specified angle and measures distance |
| `moveForward()` | Drives both motors forward |
| `moveBackward()` | Drives both motors backward |
| `turnLeft()` | Sets the motor directions for a left turn |
| `turnRight()` | Sets the motor directions for a right turn |
| `stopCar()` | Stops both motors |

### Important Configuration Values

| Parameter | Value |
|---|---:|
| Obstacle threshold | 20 cm |
| Left scan angle | 135° |
| Center scan angle | 90° |
| Right scan angle | 45° |
| Servo settling delay | 500 ms |
| Turn duration | 700 ms |
| Ultrasonic echo timeout | 30 ms |
| Serial communication speed | 115200 baud |

These values can be adjusted according to the robot's mechanical arrangement and operating environment.

## 🧪 Testing and Results

The project is intended to demonstrate the following functional behaviours:

| Test Case | Expected Behaviour |
|---|---|
| No obstacle in front | Robot moves forward |
| Obstacle detected within 20 cm | Robot stops |
| Left side has more clearance | Robot turns left |
| Right side has more clearance | Robot turns right |
| Both sides are blocked | Robot moves backward |
| Distance measurement | Distance is displayed in Serial Monitor |

The original hardware project was observed to move during an earlier physical demonstration. The revised firmware and the exact wiring documented here should be independently compiled and tested with the physical robot before claiming complete validation.

No measured accuracy, success-rate percentage, or performance benchmark is claimed in this repository.

## ⚠️ Safety and Implementation Notes

- ESP32 GPIO pins operate at 3.3V and are not 5V tolerant.
- Use a voltage divider or level shifter for the HC-SR04 ECHO signal.
- Do not power DC motors directly from ESP32 GPIO pins.
- Use the L293D motor driver within its voltage and current ratings.
- Ensure both L293D enable pins are correctly connected.
- Use a suitable regulated supply for the servo motor.
- Ensure the ESP32, sensor, servo signal reference, and motor-driver control circuit share a common ground.
- Verify battery polarity before connecting the circuit.
- Do not assume a 7805 regulator can safely power the servo and all other components without checking its current and thermal limits.
- Test motor direction and sensor readings before running the robot on the floor.

## 🌍 Applications

- Educational robotics projects.
- Autonomous mobile robots.
- Basic indoor navigation systems.
- Embedded systems learning and experimentation.
- Sensor-based automation.
- Robotics prototyping.

## ⚖️ Advantages and Limitations

### Advantages

- Simple and affordable hardware architecture.
- Demonstrates practical ESP32 interfacing.
- Supports autonomous obstacle detection and avoidance.
- Combines sensing, processing, and motor control.
- Can be extended with additional sensors and communication modules.

### Limitations

- Ultrasonic sensors may give unreliable readings on soft, angled, or irregular surfaces.
- The robot does not create a complete map of its surroundings.
- Turning time is controlled using fixed delays rather than wheel feedback.
- Navigation is limited by the sensor's detection range and field of view.
- Performance can vary depending on battery voltage, motor speed, surface friction, and mechanical alignment.

## 🚀 Future Enhancements

The project can be improved through the following additions:

1. **Bluetooth Control:** Add manual control through a mobile application.
2. **Wi-Fi Monitoring:** Send sensor readings and robot status over Wi-Fi.
3. **PID-Based Movement:** Improve turning accuracy and movement stability.
4. **Wheel Encoders:** Measure wheel rotation and estimate movement distance.
5. **Additional Sensors:** Add IR or other distance sensors for improved obstacle detection.
6. **Improved Navigation:** Implement more advanced path-planning algorithms.
7. **Battery Monitoring:** Monitor battery voltage and provide low-battery warnings.

## 📁 Repository Structure

```text
obstacle-avoiding-robot-esp32/
│
├── circuit_diagram/
│   └── circuit
│
├── code/
│   └── robot_code.ino
│
├── images/
│   └── robot.jpeg
│   └── output_demo.mp4
│
├── report/
│   └── obstacle_avoiding_robot_report
│
├── requirements.md
├── LICENSE
│
└── README.md
```

## 📚 Learning Outcomes

Through this project, the following concepts can be understood and practised:

- ESP32 microcontroller programming.
- GPIO configuration and digital output control.
- Ultrasonic sensor interfacing.
- Distance measurement using pulse timing.
- Servo motor interfacing using PWM.
- DC motor direction control.
- H-bridge motor driver operation.
- Embedded C/C++ programming.
- Serial communication and debugging.
- Basic decision-making logic in autonomous systems.

## 📖 References

- [ESP32 Arduino Core Documentation](https://docs.espressif.com/projects/arduino-esp32/en/latest/)
- [Arduino IDE](https://www.arduino.cc/en/software)
- [ESP32Servo Library](https://github.com/madhephaestus/ESP32Servo)
- [HC-SR04 Ultrasonic Sensor Datasheet](https://cdn.sparkfun.com/datasheets/Sensors/Proximity/HCSR04.pdf)
- [L293D Motor Driver Datasheet – Texas Instruments](https://www.ti.com/lit/ds/symlink/l293.pdf)

---

## 👩‍💻 Author

**Sowmya Sanikommu**

GitHub: [@sowmyasanikommu](https://github.com/sowmyasanikommu)

**Project:** Obstacle Avoiding Robot Using ESP32

---

## 📜 License

This project is distributed under the MIT License. Refer to the `LICENSE` file for details.

---

⭐ If you find this project useful for learning embedded systems and robotics, consider giving the repository a star.
