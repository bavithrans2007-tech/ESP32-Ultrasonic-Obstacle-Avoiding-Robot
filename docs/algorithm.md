# Algorithm

1. Start the ESP32 and configure motor-control and ultrasonic pins.
2. Stop the motors during initialization.
3. Trigger the ultrasonic sensor and measure the ECHO pulse duration.
4. Convert the pulse duration to an approximate distance in centimetres.
5. Print the distance to the Serial Monitor.
6. If distance is greater than `LIMIT_CM`, move forward.
7. Otherwise:
   - Stop the robot.
   - Move backward for a short time.
   - Select a left or right turn.
   - Stop briefly.
8. Repeat continuously.
