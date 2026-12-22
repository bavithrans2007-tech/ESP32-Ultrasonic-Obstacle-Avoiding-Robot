<div align="center">

# 🤖 ESP32 Ultrasonic Obstacle Avoiding Robot Car

### An autonomous two-wheel robot that detects nearby obstacles and changes direction automatically.

![Platform](https://img.shields.io/badge/Platform-ESP32-blue?style=for-the-badge&logo=espressif)
![Language](https://img.shields.io/badge/Language-Arduino%20C%2B%2B-orange?style=for-the-badge&logo=arduino)
![Sensor](https://img.shields.io/badge/Sensor-HC--SR04-green?style=for-the-badge)
![License](https://img.shields.io/badge/License-MIT-lightgrey?style=for-the-badge)

**Sense • Decide • Move**

</div>

---

## 📌 Project Overview

This project is an **ESP32-based autonomous obstacle avoiding robot car**. It uses an HC-SR04 ultrasonic sensor to measure the distance in front of the robot. When the path is clear, the robot moves forward. When an obstacle is detected within the configured distance, it stops, moves backward briefly, and turns left or right.

The ESP32 controls the two DC gear motors through a dual H-bridge motor driver.

> This repository documents the hardware and code supplied for this build. The pin mapping below is taken from the submitted Arduino sketch; verify it against your physical wiring before powering the robot.

## 📸 Project Gallery

### Assembled robot

![Assembled robot](media/photos/assembled-robot-top-view.webp)

### Hardware components

![Hardware components](media/photos/hardware-components.webp)

### Chassis and components

![Chassis and components](media/photos/chassis-and-components.webp)

## ✨ Features

- Ultrasonic distance measurement.
- Automatic forward movement when the path is clear.
- Stops when an obstacle is detected within the set threshold.
- Brief reverse movement before changing direction.
- Random left or right turn selection.
- Adjustable motor speed and obstacle threshold.
- Serial Monitor distance output for testing.

## 🧰 Hardware Requirements

| Component | Purpose |
|---|---|
| ESP32 development board | Main controller |
| HC-SR04 ultrasonic sensor | Obstacle distance measurement |
| L298N dual H-bridge motor driver (or compatible board) | Drives the DC motors |
| 2 DC geared motors | Robot movement |
| 2 wheels | Locomotion |
| Robot chassis | Mechanical frame |
| Caster wheel | Front/rear support, if fitted |
| Battery pack | Motor and/or controller power, according to the build |
| Jumper wires and mounting hardware | Connections and assembly |

## 🔌 Pin Configuration

The following table is extracted from the supplied code.

| ESP32 GPIO | Connected signal |
|---:|---|
| GPIO 27 | Motor driver IN1 |
| GPIO 26 | Motor driver IN2 |
| GPIO 25 | Motor driver IN3 |
| GPIO 33 | Motor driver IN4 |
| GPIO 14 | Motor driver ENA (PWM speed control) |
| GPIO 32 | Motor driver ENB (PWM speed control) |
| GPIO 5 | HC-SR04 TRIG |
| GPIO 18 | HC-SR04 ECHO |

**Important electrical notes**

- ESP32 GPIO pins are **not 5 V tolerant**. The HC-SR04 ECHO pin may output approximately 5 V. Use a correctly rated voltage divider or logic-level shifter between ECHO and GPIO 18.
- Connect the ESP32, sensor and motor-driver logic grounds together (common ground).
- Use a suitable motor power supply for the motors. Do not power the motors directly from an ESP32 GPIO.
- Check the exact motor-driver board labels and supply requirements. If using an L298N board, remove its ENA/ENB jumpers only when required for external PWM control, following that board's documentation.
- Disconnect power before changing wiring. Double-check polarity and connections before switching on.

## ⚙️ Working Principle

1. The ESP32 sends a short trigger pulse to the HC-SR04.
2. The sensor returns an ECHO pulse whose duration is used to estimate distance.
3. The ESP32 prints the measured distance to the Serial Monitor.
4. If the distance is greater than `LIMIT_CM`, the robot moves forward.
5. If the distance is at or below `LIMIT_CM`, the robot stops, reverses briefly and chooses a left or right turn.
6. The process repeats continuously.

### Control Flow

```text
          ┌──────────────────────┐
          │      Start robot     │
          └──────────┬───────────┘
                     │
          ┌──────────▼───────────┐
          │ Read ultrasonic      │
          │ distance             │
          └──────────┬───────────┘
                     │
          ┌──────────▼───────────┐
          │ Is distance greater  │
          │ than 20 cm?          │
          └───────┬───────┬──────┘
                  │ YES   │ NO
          ┌───────▼───┐   │
          │ Move      │   │
          │ forward   │   │
          └───────┬───┘   │
                  │   ┌───▼──────────┐
                  │   │ Stop and     │
                  │   │ reverse      │
                  │   └───┬──────────┘
                  │       │
                  │   ┌───▼──────────┐
                  │   │ Turn left or │
                  │   │ right        │
                  │   └───┬──────────┘
                  │       │
                  └───┬───┘
                      │
             ┌────────▼─────────┐
             │ Repeat the loop  │
             └──────────────────┘
```

## 💻 Software Requirements

- Arduino IDE
- ESP32 board support package installed in Arduino IDE
- ESP32 board selected in **Tools → Board**
- USB data cable and the correct COM port

No additional Arduino library is used by the supplied sketch.

## 🚀 Getting Started

1. Clone or download this repository.
2. Open `src/obstacle_avoiding_robot.ino` in Arduino IDE.
3. Confirm the GPIO connections match your actual wiring.
4. Select the correct ESP32 board and COM port.
5. Upload the sketch.
6. Raise the robot so its wheels are clear of the table for the first motor-direction test.
7. Place it on a clear, level surface and test at low speed in a supervised area.
8. Open Serial Monitor at **115200 baud** to view distance readings.

## 🎛️ Code Customization

The main settings are near the top of the sketch:

```cpp
const int SPEED = 180;       // PWM value: 0 to 255
const int LIMIT_CM = 20;     // Obstacle threshold in cm
```

- Increase or decrease `SPEED` to adjust motor speed.
- Change `LIMIT_CM` to adjust the obstacle detection threshold.
- Motor direction may need to be adjusted if the physical motor wiring differs.

## 🎥 Demonstration Videos

The original project videos are included in [`media/videos/`](media/videos/):

- [Project video 1](media/videos/project-video-1.mp4)
- [Project video 2](media/videos/project-video-2.mp4)

## 🔮 Future Improvements

- Add a servo motor to scan multiple directions.
- Add Bluetooth or Wi-Fi remote control.
- Add battery-level monitoring.
- Improve obstacle handling with multiple distance readings.
- Add a dashboard for live sensor readings.

## 📂 Repository Structure

```text
ESP32-Ultrasonic-Obstacle-Avoiding-Robot/
│
├── README.md
├── LICENSE
├── .gitignore
│
├── src/
│   └── obstacle_avoiding_robot.ino
│
├── docs/
│   ├── wiring.md
│   └── algorithm.md
│
└── media/
    ├── photos/
    │   ├── assembled-robot-top-view.webp
    │   ├── hardware-components.webp
    │   └── chassis-and-components.webp
    │
    └── videos/
        ├── project-video-1.mp4
        └── project-video-2.mp4
```

## 👨‍💻 Author

**Bavithran S.**  
Electronics and Communication Engineering Student  
**PSNA College of Engineering and Technology**

Interested in Embedded Systems, IoT and Robotics.

## 📜 License

This project is licensed under the MIT License. See [`LICENSE`](LICENSE) for details.

---

<div align="center">

**If you find this project useful, consider giving the repository a ⭐**

Made with curiosity and a passion for robotics.

</div>
