
#include <ESP32Servo.h>

// ==================================================
// 1. PIN CONFIGURATION
// ==================================================

// HC-SR04 Ultrasonic Sensor
#define TRIG_PIN 19
#define ECHO_PIN 18

// MG90S Servo Motor
#define SERVO_PIN 23

// L293D Motor Driver
#define IN1 22
#define IN2 21
#define IN3 14
#define IN4 15

// ==================================================
// 2. ROBOT SETTINGS
// ==================================================

const int OBSTACLE_DISTANCE = 20;  // Distance in cm

const int CENTER_ANGLE = 90;
const int LEFT_ANGLE = 135;
const int RIGHT_ANGLE = 45;

const int SERVO_SETTLE_TIME = 500;

const int TURN_TIME = 700;
const int REVERSE_TIME = 350;

const unsigned long ECHO_TIMEOUT = 30000;

// ==================================================
// 3. SERVO OBJECT
// ==================================================

Servo scanServo;

// ==================================================
// 4. SETUP
// ==================================================

void setup() {

  Serial.begin(115200);

  // Configure ultrasonic sensor pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Configure motor driver input pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);

  // Stop motors initially
  stopRobot();

  // Initialize servo motor
  scanServo.setPeriodHertz(50);
  scanServo.attach(SERVO_PIN, 500, 2400);

  scanServo.write(CENTER_ANGLE);

  delay(1000);

  Serial.println("Obstacle Avoiding Robot Started");
}

// ==================================================
// 5. MAIN LOOP
// ==================================================

void loop() {

  // Measure front distance
  int frontDistance = measureDistance();

  Serial.print("Front Distance: ");
  printDistance(frontDistance);

  // Stop if sensor reading is invalid
  if (frontDistance == -1) {

    stopRobot();

    delay(200);

    return;
  }

  // If no obstacle is detected, move forward
  if (frontDistance > OBSTACLE_DISTANCE) {

    moveForward();

    delay(100);

    return;
  }

  // Obstacle detected
  stopRobot();

  delay(200);

  Serial.println("Obstacle Detected!");

  // Scan left and right directions
  int leftDistance = lookAt(LEFT_ANGLE);

  int rightDistance = lookAt(RIGHT_ANGLE);

  // Return servo to center position
  scanServo.write(CENTER_ANGLE);

  delay(SERVO_SETTLE_TIME);

  // Display scanned distances
  Serial.print("Left Distance: ");
  printDistance(leftDistance);

  Serial.print("Right Distance: ");
  printDistance(rightDistance);

  // Check whether each direction is clear
  bool leftClear =
      (leftDistance != -1 &&
       leftDistance > OBSTACLE_DISTANCE);

  bool rightClear =
      (rightDistance != -1 &&
       rightDistance > OBSTACLE_DISTANCE);

  // Both directions are clear
  if (leftClear && rightClear) {

    if (leftDistance > rightDistance) {

      Serial.println("Turning Left");

      turnLeft();

    } else {

      Serial.println("Turning Right");

      turnRight();
    }
  }

  // Only left direction is clear
  else if (leftClear) {

    Serial.println("Turning Left");

    turnLeft();
  }

  // Only right direction is clear
  else if (rightClear) {

    Serial.println("Turning Right");

    turnRight();
  }

  // Both readings are valid but both directions are blocked
  else if (leftDistance != -1 &&
           rightDistance != -1) {

    Serial.println("Both Directions Blocked");

    reverseRobot();

    delay(REVERSE_TIME);

    stopRobot();

    turnRight();
  }

  // Sensor readings are insufficient
  else {

    Serial.println("Invalid Side Reading - Stopping");

    stopRobot();

    return;
  }

  // Allow robot to complete its turn
  delay(TURN_TIME);

  stopRobot();
}

// ==================================================
// 6. ULTRASONIC DISTANCE MEASUREMENT
// ==================================================

int measureDistance() {

  // Send ultrasonic trigger pulse
  digitalWrite(TRIG_PIN, LOW);

  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);

  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  // Read echo pulse duration
  unsigned long duration =
      pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT);

  // Check for missing echo
  if (duration == 0) {

    return -1;
  }

  // Calculate distance in centimeters
  int distance = (int)(duration * 0.0343 / 2.0);

  // Reject readings outside normal HC-SR04 range
  if (distance < 2 || distance > 400) {

    return -1;
  }

  return distance;
}

// ==================================================
// 7. SERVO SCANNING
// ==================================================

int lookAt(int angle) {

  // Rotate servo to the required angle
  scanServo.write(angle);

  // Wait for servo to reach position
  delay(SERVO_SETTLE_TIME);

  // Measure distance in that direction
  return measureDistance();
}

// ==================================================
// 8. MOTOR CONTROL FUNCTIONS
// ==================================================

// Move both motors forward
void moveForward() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// Move both motors backward
void reverseRobot() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// Turn robot left
void turnLeft() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// Turn robot right
void turnRight() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// Stop both motors
void stopRobot() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// ==================================================
// 9. SERIAL MONITOR DEBUGGING
// ==================================================

void printDistance(int distance) {

  if (distance == -1) {

    Serial.println("Invalid Reading");

  } else {

    Serial.print(distance);

    Serial.println(" cm");
  }
}
