/*
  ESP32 Ultrasonic Obstacle Avoiding Robot Car
  Sensor: HC-SR04
  Motor driver: L298N (or compatible dual H-bridge)

  Pin mapping is based on the wiring values supplied with this project.
  IMPORTANT: HC-SR04 ECHO is commonly a 5 V signal. Use a voltage divider
  or a suitable level shifter before connecting ECHO to ESP32 GPIO 18.
*/

const int IN1 = 27, IN2 = 26, IN3 = 25, IN4 = 33;
const int ENA = 14, ENB = 32;
const int TRIG = 5, ECHO = 18;

const int SPEED = 180;       // PWM value: 0 to 255
const int LIMIT_CM = 20;     // Obstacle detection threshold in cm

void drive(bool a, bool b, bool c, bool d, int speed) {
  digitalWrite(IN1, a);
  digitalWrite(IN2, b);
  digitalWrite(IN3, c);
  digitalWrite(IN4, d);

  // ESP32 Arduino core supports analogWrite() on PWM-capable GPIO pins.
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
}

void forward()  { drive(1, 0, 1, 0, SPEED); }
void backward() { drive(0, 1, 0, 1, SPEED); }
void left()     { drive(0, 1, 1, 0, SPEED); }
void right()    { drive(1, 0, 0, 1, SPEED); }
void stopCar()  { drive(0, 0, 0, 0, 0); }

long readDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 30000);

  // Return 400 cm if no echo is received before the timeout.
  return duration ? duration / 58 : 400;
}

void setup() {
  Serial.begin(115200);

  int outputs[] = {IN1, IN2, IN3, IN4, ENA, ENB, TRIG};
  for (int pin : outputs) {
    pinMode(pin, OUTPUT);
  }

  pinMode(ECHO, INPUT);
  stopCar();
  delay(2000);
}

void loop() {
  long distance = readDistance();
  Serial.println(distance);

  if (distance > LIMIT_CM) {
    forward();
  } else {
    stopCar();
    delay(200);

    backward();
    delay(400);

    // Choose a direction after moving backward.
    if (random(2)) {
      left();
    } else {
      right();
    }

    delay(450);
    stopCar();
    delay(200);
  }

  delay(60);
}
