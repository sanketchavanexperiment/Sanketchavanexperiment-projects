/*
 * Sanket Chavan Experiment - Project 06: ESP32 Live Wi-Fi Battery Dashboard
 * Board: ESP32 Dev Module (WiFi.h & WebServer.h are built-in with esp32 board package)
 * GitHub: https://github.com/sanketchavanexperiment
 *
 * Pinout:
 * - Power: L298N 5V OUT -> ESP32 VIN (NEVER feed 7.4V directly to ESP32 VIN!)
 * - Common GND: ESP32 GND -> Battery/L298N/Arduino Common GND
 * - 0-25V DC Voltage Sensor: S -> GPIO 34, GND (-) -> GND, (+) -> Not Connected
 *
 * How to Open Dashboard (No App Required):
 * 1. Connect phone Wi-Fi to: FireRobot-Dashboard (Password: 12345678)
 * 2. Open Chrome and visit:  http://192.168.4.1
 */

#include <WiFi.h>
#include <WebServer.h>

const char* AP_SSID = "FireRobot-Dashboard";
const char* AP_PASS = "12345678";

const int VOLTAGE_PIN = 34;

// 0-25V module uses 30k + 7.5k resistor divider (5:1 ratio)
// Adjust CALIBRATION_FACTOR slightly (e.g., 1.05) if multimeter reading differs
const float DIVIDER_RATIO      = 5.0;
const float CALIBRATION_FACTOR = 1.00;

// 2S 18650 Li-ion Battery Pack Thresholds
const float V_MIN = 6.0;  // 0% (Discharge limit)
const float V_MAX = 8.4;  // 100% (Fully charged)

WebServer server(80);

float readBatteryVoltage() {
  long total = 0;
  const int samples = 20;
  for (int i = 0; i < samples; i++) {
    total += analogRead(VOLTAGE_PIN);
    delay(5);
  }
  float avgADC = total / (float)samples;
  float pinVoltage = (avgADC / 4095.0) * 3.3;
  return pinVoltage * DIVIDER_RATIO * CALIBRATION_FACTOR;
}

void handleRoot() {
  float voltage = readBatteryVoltage();
  int percent = (int)(((voltage - V_MIN) / (V_MAX - V_MIN)) * 100.0);
  if (percent < 0) percent = 0;
  if (percent > 100) percent = 100;

  String statusText  = "GOOD";
  String statusColor = "#00e676";
  if (percent < 25) {
    statusText  = "LOW - CHARGE NOW!";
    statusColor = "#ff5252";
  } else if (percent < 55) {
    statusText  = "MEDIUM";
    statusColor = "#ffca28";
  }

  String html = "<!DOCTYPE html><html><head>";
  html += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<meta http-equiv='refresh' content='2'>";
  html += "<title>Sanket Chavan Experiment - Fire Robot</title>";
  html += "<style>";
  html += "body{margin:0;padding:24px;font-family:sans-serif;background:#0b132b;color:#fff;text-align:center;}";
  html += ".card{max-width:360px;margin:20px auto;padding:24px;border-radius:18px;background:#1c2541;border:2px solid #00e5ff;}";
  html += "h2{margin:0 0 12px;color:#00e5ff;font-size:20px;}";
  html += ".volt{font-size:48px;font-weight:bold;margin:10px 0;}";
  html += ".bar-bg{width:100%;height:24px;background:#0b132b;border-radius:12px;overflow:hidden;margin:16px 0;}";
  html += ".bar-fill{height:100%;width:" + String(percent) + "%;background:" + statusColor + ";}";
  html += ".status{font-size:18px;font-weight:bold;color:" + statusColor + ";margin-top:8px;}";
  html += ".foot{font-size:12px;color:#90a4ae;margin-top:18px;}";
  html += "</style></head><body>";
  html += "<div class='card'>";
  html += "<h2>Fire Robot Battery Monitor</h2>";
  html += "<div class='volt'>" + String(voltage, 2) + " V</div>";
  html += "<div class='bar-bg'><div class='bar-fill'></div></div>";
  html += "<div>Battery Level: <b>" + String(percent) + "%</b></div>";
  html += "<div class='status'>" + statusText + "</div>";
  html += "<div class='foot'>Auto-refreshes every 2s • @sanket_chavan8883_</div>";
  html += "</div></body></html>";

  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.print("Dashboard live at: http://");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  server.handleClient();
}
