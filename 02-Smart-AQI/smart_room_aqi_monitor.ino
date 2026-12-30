/*
 * Sanket Chavan Experiment
 * Project 02: Smart Room AQI & Weather Monitor
 * Hardware: ESP32 DevKit + MQ-135 + DHT11 + 0.96" I2C OLED (SSD1306, 0x3C)
 *
 * Wiring:
 * - OLED 0.96" I2C: VCC -> 3V3 | GND -> GND | SCL -> GPIO 22 | SDA -> GPIO 21
 * - DHT11 Sensor:   VCC -> 3V3 | DATA -> GPIO 4 | GND -> GND
 * - MQ-135 Sensor:  VCC -> VIN (5V) | GND -> GND | A0 -> GPIO 34 (ADC1)
 *
 * Required Libraries (Install via Arduino Library Manager):
 * 1. Adafruit SSD1306
 * 2. Adafruit GFX Library
 * 3. DHT sensor library (by Adafruit)
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C

#define DHTPIN 4
#define DHTTYPE DHT11
#define MQ135_PIN 34

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
DHT dht(DHTPIN, DHTTYPE);

String getAQIStatus(int aqi) {
  if (aqi <= 100) return "GOOD";
  if (aqi <= 200) return "MODERATE";
  return "POOR!";
}

void showOLED(int aqi, float t, float h) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Header
  display.setTextSize(1);
  display.setCursor(10, 0);
  display.println("ROOM AQI MONITOR");
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  // AQI Value & Status
  display.setTextSize(2);
  display.setCursor(0, 16);
  display.print("AQI: ");
  display.println(aqi);

  display.setTextSize(1);
  display.setCursor(0, 36);
  display.print("STATUS: ");
  display.println(getAQIStatus(aqi));

  // Temperature & Humidity
  display.drawLine(0, 48, 128, 48, SSD1306_WHITE);
  display.setCursor(0, 53);
  if (isnan(t) || isnan(h)) {
    display.println("DHT11: Check Wiring");
  } else {
    display.print("T:");
    display.print(t, 0);
    display.print("C   H:");
    display.print(h, 0);
    display.println("%");
  }

  display.display();
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("OLED not found! Check SDA(21), SCL(22) & 0x3C.");
    for (;;);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(8, 26);
  display.println("AQI MONITOR READY");
  display.display();
  delay(2000);
}

void loop() {
  int raw = analogRead(MQ135_PIN);
  int aqi = constrain(map(raw, 400, 3500, 20, 400), 0, 500);

  float t = dht.readTemperature();
  float h = dht.readHumidity();

  Serial.print("Raw: "); Serial.print(raw);
  Serial.print(" | AQI: "); Serial.print(aqi);
  Serial.print(" ("); Serial.print(getAQIStatus(aqi)); Serial.print(")");
  Serial.print(" | Temp: "); Serial.print(t);
  Serial.print("C | Hum: "); Serial.print(h); Serial.println("%");

  showOLED(aqi, t, h);
  delay(2000);
}
