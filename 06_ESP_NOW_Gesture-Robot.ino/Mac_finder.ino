/*
 * SanketChavanExperiment - Project 06: ESP-NOW Hand-Gesture Robot (MAC Address Finder)
 * Board: ESP32 Dev Module (Upload to RECEIVER ESP32 #2 ONLY)
 * Open Serial Monitor at 115200 baud and copy the printed MAC Address.
 */

#include <WiFi.h>

void setup() {
  Serial.begin(115200);
  delay(1000);
  WiFi.mode(WIFI_STA);
  Serial.print("RECEIVER ESP32 MAC ADDRESS: ");
  Serial.println(WiFi.macAddress());
}

void loop() {}
