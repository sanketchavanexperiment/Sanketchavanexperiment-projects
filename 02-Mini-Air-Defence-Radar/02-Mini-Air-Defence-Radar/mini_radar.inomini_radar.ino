// Sanket Chavan (@sanket_chavan8883_)
// Project 02: Ultrasonic Mini Air-Defense Radar (Arduino Uno)
// Pinout:
//   HC-SR04: VCC -> 5V | TRIG -> D10 | ECHO -> D11 | GND -> GND
//   SG90 Servo: VCC (Red) -> 5V | SIGNAL (Orange) -> D12 | GND (Brown) -> GND

#include <Servo.h>

const int trigPin = 10;
const int echoPin = 11;
const int servoPin = 12;

long duration;
int distance;

Servo myServo;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);
  myServo.attach(servoPin);
}

void loop() {
  // Sweep 15° to 165°
  for (int i = 15; i <= 165; i++) {
    myServo.write(i);
    delay(30);
    distance = calcDistance();

    Serial.print(i);
    Serial.print(",");
    Serial.print(distance);
    Serial.print(".");
  }

  // Sweep back 165° to 15°
  for (int i = 165; i >= 15; i--) {
    myServo.write(i);
    delay(30);
    distance = calcDistance();

    Serial.print(i);
    Serial.print(",");
    Serial.print(distance);
    Serial.print(".");
  }
}

int calcDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // 30ms timeout prevents blocking when no object is in range
  duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) {
    return 400; // Out of range
  }
  return duration * 0.034 / 2;
}
