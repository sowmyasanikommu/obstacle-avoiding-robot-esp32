#include <ESP32Servo.h>

// Motor driver (L298N) pins
#define IN1 22
#define IN2 21
#define IN3 14
#define IN4 15

// Ultrasonic sensor (HC-SR04) pins
#define TRIG_PIN 19
#define ECHO_PIN 18
#define SERVO_PIN 23

// Tunable parameters
const int OBSTACLE_CM   = 20;    // stop-and-scan threshold
const int NO_ECHO_CM    = 300;   // value returned when no echo
const int ANGLE_LEFT    = 135;
const int ANGLE_CENTER  = 90;
const int ANGLE_RIGHT   = 45;
const int TURN_MS       = 700;
const int SERVO_SETTLE_MS = 500;

Servo myServo;

void setup() {
  Serial.begin(115200);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  myServo.attach(SERVO_PIN);
  myServo.write(ANGLE_CENTER);
  stopCar();
  delay(1000);
}

void loop() {
  int distance = measureDistance();
  Serial.print("Distance ahead: ");
  Serial.println(distance);

  if (distance < OBSTACLE_CM) {
    stopCar();
    delay(300);

    int left  = lookAt(ANGLE_LEFT);
    int right = lookAt(ANGLE_RIGHT);

    Serial.print("Left: ");  Serial.print(left);
    Serial.print(" cm, Right: "); Serial.println(right);

    if (left > OBSTACLE_CM || right > OBSTACLE_CM) {
      if (left > right) {
        Serial.println("Turning Left");
        turnLeft();
      } else {
        Serial.println("Turning Right");
        turnRight();
      }
      delay(TURN_MS);
    } else {
      Serial.println("Obstacle on all sides, moving backward");
      moveBackward();
      delay(TURN_MS);
    }
    stopCar();
  } else {
    moveForward();
  }
}

// === Movement ===
void moveForward() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}
void moveBackward() {
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
}
void turnLeft() {
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}
void turnRight() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
}
void stopCar() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

// === Distance measurement ===
int measureDistance() {
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);  // 30 ms timeout
  if (duration == 0) return NO_ECHO_CM;
  return (int)(duration * 0.034 / 2);              // microseconds to cm
}

// === Scan: rotate servo, measure, return to centre ===
int lookAt(int angle) {
  myServo.write(angle);
  delay(SERVO_SETTLE_MS);
  int d = measureDistance();
  myServo.write(ANGLE_CENTER);
  delay(300);
  return d;
}
