// Reconstructed reference implementation, not original Class 11 firmware.
// Assumes Arduino Uno + L293D Motor Shield V1 (AFMotor library).
// M1/M2 left, M3/M4 right; verify direction with wheels raised.
#include <AFMotor.h>
#include <Servo.h>

AF_DCMotor m1(1), m2(2), m3(3), m4(4);
Servo scanner;
const uint8_t TRIG = A0, ECHO = A1, SERVO_PIN = 10;
const float ALERT_CM = 15.0f;
const uint8_t SPEED = 150;
const uint8_t CENTER = 90, LEFT = 150, RIGHT = 30;

// Change the individual direction if a wheel is mounted reversed.
const bool REVERSE_M1 = false, REVERSE_M2 = false;
const bool REVERSE_M3 = false, REVERSE_M4 = false;

void driveMotor(AF_DCMotor &motor, bool forward, bool reverse) {
  motor.run((forward != reverse) ? FORWARD : BACKWARD);
}
void halt() {
  m1.run(RELEASE); m2.run(RELEASE);
  m3.run(RELEASE); m4.run(RELEASE);
}
void drive(bool leftForward, bool rightForward) {
  driveMotor(m1, leftForward, REVERSE_M1);
  driveMotor(m2, leftForward, REVERSE_M2);
  driveMotor(m3, rightForward, REVERSE_M3);
  driveMotor(m4, rightForward, REVERSE_M4);
}
float distanceCm() {
  digitalWrite(TRIG, LOW); delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long us = pulseIn(ECHO, HIGH, 30000UL);
  float cm = us * 0.0343f / 2.0f;
  if (us == 0 || cm < 2.0f || cm > 400.0f) return -1.0f;
  return cm;
}
float scan(uint8_t angle) {
  scanner.write(angle);
  delay(350);
  return distanceCm();
}
void setup() {
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  digitalWrite(TRIG, LOW);
  m1.setSpeed(SPEED); m2.setSpeed(SPEED);
  m3.setSpeed(SPEED); m4.setSpeed(SPEED);
  halt();
  scanner.attach(SERVO_PIN);
  scanner.write(CENTER); delay(500);
  Serial.begin(9600);
}
void loop() {
  float front = distanceCm();
  Serial.println(front);
  if (front < 0) {
    halt(); delay(100); return;
  }
  if (front > ALERT_CM) {
    drive(true, true); delay(60); return;
  }
  halt(); delay(150);
  float left = scan(LEFT);
  float right = scan(RIGHT);
  scanner.write(CENTER); delay(350);
  bool leftClear = left > ALERT_CM;
  bool rightClear = right > ALERT_CM;
  if (!leftClear && !rightClear) {
    halt(); delay(200); return;
  }
  if (leftClear && (!rightClear || left > right)) {
    drive(false, true);  // pivot left; verify wheel orientation
  } else {
    drive(true, false);  // pivot right
  }
  delay(250); // starting value: tune on a clear bench/floor
  halt(); delay(100);
}
