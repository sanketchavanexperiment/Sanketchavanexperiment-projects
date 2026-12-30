/*
 * Sanket Chavan Experiment - Project 06: Dual-Board Automatic + Bluetooth Fire Extinguisher Robot
 * Board: Arduino Uno (No external libraries needed - SoftwareSerial is built-in)
 * GitHub: https://github.com/sanketchavanexperiment
 *
 * Pinout:
 * - L298N (ENA & ENB Jumpers ON): IN1 -> D5, IN2 -> D4, IN3 -> D3, IN4 -> D2
 * - 3x IR Flame Sensors (Active-LOW): Left -> A0, Center -> A1, Right -> A2
 * - 5V 1-Ch Relay (HW-307, Active-LOW) -> D7 (Pump on separate 3.7V 18650 cell)
 * - 5V Buzzer (+) -> D8 | Red Alert LED (+ via 220 Ohm) -> D9
 * - HC-05 Bluetooth (9600 baud): TXD -> D10, RXD -> D11 (use 1k + 2k divider)
 *
 * Bluetooth Commands (Serial Bluetooth Terminal / RC App, PIN: 1234):
 * 'A' = Auto Fire Mode | 'M' = Manual Mode
 * 'F' = Forward | 'B' = Backward | 'L' = Left | 'R' = Right | 'S' = Stop
 * 'P' = Pump ON | 'X' = Pump OFF
 */

#include <SoftwareSerial.h>

// L298N Motor Pins
const int IN1 = 5;
const int IN2 = 4;
const int IN3 = 3;
const int IN4 = 2;

// 3x IR Flame Sensor Pins (Active-LOW: LOW = Fire Detected)
const int FLAME_LEFT   = A0;
const int FLAME_CENTER = A1;
const int FLAME_RIGHT  = A2;

// Relay, Buzzer & Alert LED Pins
const int RELAY_PUMP = 7;  // Active-LOW Relay (LOW = Pump ON, HIGH = Pump OFF)
const int BUZZER_PIN = 8;
const int LED_ALERT  = 9;

// HC-05 Bluetooth on D10 (RX) & D11 (TX)
SoftwareSerial btSerial(10, 11);

bool autoMode = true;

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(FLAME_LEFT, INPUT);
  pinMode(FLAME_CENTER, INPUT);
  pinMode(FLAME_RIGHT, INPUT);

  pinMode(RELAY_PUMP, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_ALERT, OUTPUT);

  // Safe startup state
  stopMotors();
  pumpOff();
  alertOff();

  Serial.begin(9600);
  btSerial.begin(9600);
  btSerial.println("Sanket Chavan Experiment Fire Robot Ready! Mode: AUTO");
}

void loop() {
  // Check incoming Bluetooth commands
  if (btSerial.available()) {
    char cmd = toupper(btSerial.read());

    if (cmd == 'A') {
      autoMode = true;
      stopMotors();
      pumpOff();
      alertOff();
      btSerial.println("Mode: AUTO FIRE DETECTION");
    } else if (cmd == 'M') {
      autoMode = false;
      stopMotors();
      pumpOff();
      alertOff();
      btSerial.println("Mode: MANUAL BLUETOOTH");
    } else if (!autoMode) {
      handleManualCommand(cmd);
    }
  }

  // Run Automatic Fire Detection & Extinguishing
  if (autoMode) {
    runAutoFireMode();
  }
}

void runAutoFireMode() {
  bool fireLeft   = (digitalRead(FLAME_LEFT)   == LOW);
  bool fireCenter = (digitalRead(FLAME_CENTER) == LOW);
  bool fireRight  = (digitalRead(FLAME_RIGHT)  == LOW);

  if (fireCenter) {
    // Fire directly ahead: stop & spray water
    stopMotors();
    alertOn();
    pumpOn();
  } else if (fireLeft) {
    // Fire on the left: rotate left toward fire
    pumpOff();
    alertOn();
    turnLeft();
  } else if (fireRight) {
    // Fire on the right: rotate right toward fire
    pumpOff();
    alertOn();
    turnRight();
  } else {
    // No fire detected: standby
    stopMotors();
    pumpOff();
    alertOff();
  }
}

void handleManualCommand(char cmd) {
  switch (cmd) {
    case 'F': moveForward();  break;
    case 'B': moveBackward(); break;
    case 'L': turnLeft();     break;
    case 'R': turnRight();    break;
    case 'S': stopMotors();   break;
    case 'P': pumpOn(); alertOn();   break;
    case 'X': pumpOff(); alertOff(); break;
  }
}

// --- Motor Control Helpers ---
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

void stopMotors() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

// --- Pump & Alert Helpers ---
void pumpOn()   { digitalWrite(RELAY_PUMP, LOW);  }  // Active-LOW Relay ON
void pumpOff()  { digitalWrite(RELAY_PUMP, HIGH); }  // Active-LOW Relay OFF

void alertOn()  { digitalWrite(BUZZER_PIN, HIGH); digitalWrite(LED_ALERT, HIGH); }
void alertOff() { digitalWrite(BUZZER_PIN, LOW);  digitalWrite(LED_ALERT, LOW);  }
