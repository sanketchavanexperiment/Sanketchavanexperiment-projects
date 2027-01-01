/*
 * SanketChavanExperiment - Project 06: ESP-NOW Hand-Gesture Robot (RX Robot Car)
 * Board: ESP32 Dev Module (Compatible with BOTH ESP32 Core 2.x and 3.x)
 * GitHub: https://github.com/sanketchavanexperiment/Sanketchavanexperiment-projects
 *
 * Wiring (ESP32 #2 -> L298N, ENA & ENB Jumpers ON):
 * - GPIO 27 -> IN1 | GPIO 26 -> IN2 | GPIO 25 -> IN3 | GPIO 33 -> IN4
 * - L298N OUT1/OUT2 -> Left Motors (2x Parallel)
 * - L298N OUT3/OUT4 -> Right Motors (2x Parallel)
 * - Power: 2x 18650 (7.4V) -> Switch -> L298N 12V IN | L298N 5V OUT -> ESP32 VIN
 * - Common GND: Battery (-) + L298N GND + ESP32 GND
 */

#include <WiFi.h>
#include <esp_now.h>

const int IN1 = 27;
const int IN2 = 26;
const int IN3 = 25;
const int IN4 = 33;

typedef struct {
  char cmd;
} Packet;

Packet rxData;
volatile char lastCmd = 'S';
volatile unsigned long lastRecvTime = 0;

void stopMotors() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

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

#if ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0)
void OnDataRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
#else
void OnDataRecv(const uint8_t *mac, const uint8_t *data, int len) {
#endif
  if (len == sizeof(rxData)) {
    memcpy(&rxData, data, sizeof(rxData));
    lastCmd = rxData.cmd;
    lastRecvTime = millis();
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  stopMotors();

  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init Failed!");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);
  Serial.println("RX Robot Ready!");
}

void loop() {
  // 500ms Fail-Safe Auto-Stop if glove turns OFF or goes out of range
  if (millis() - lastRecvTime > 500) {
    stopMotors();
    lastCmd = 'S';
    return;
  }

  switch (lastCmd) {
    case 'F': moveForward();  break;
    case 'B': moveBackward(); break;
    case 'L': turnLeft();     break;
    case 'R': turnRight();    break;
    default:  stopMotors();   break;
  }
}
