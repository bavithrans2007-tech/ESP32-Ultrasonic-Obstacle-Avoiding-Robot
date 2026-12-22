# Wiring Reference

This is the GPIO mapping declared in `src/obstacle_avoiding_robot.ino`. It is a code-derived reference, not a verified photograph-to-pin trace. Confirm every connection against your actual board labels before applying power.

| ESP32 GPIO | Module pin |
|---:|---|
| 27 | Motor driver IN1 |
| 26 | Motor driver IN2 |
| 25 | Motor driver IN3 |
| 33 | Motor driver IN4 |
| 14 | Motor driver ENA |
| 32 | Motor driver ENB |
| 5 | HC-SR04 TRIG |
| 18 | HC-SR04 ECHO (through a suitable level shifter/voltage divider) |

## Power and safety checks

- ESP32 GPIO inputs must not receive 5 V. Protect the HC-SR04 ECHO signal before GPIO 18.
- Join the grounds of the ESP32, sensor and motor driver.
- Supply motors from an appropriate motor supply, not from ESP32 GPIO pins.
- Confirm motor-driver supply polarity and voltage limits from the exact module documentation.
- Disconnect power before changing wiring.
