// Sanket Chavan (@sanket_chavan8883_)
// Project 02: Ultrasonic Mini Air-Defense Radar (Processing IDE)
// IMPORTANT:
// 1. Close Arduino IDE Serial Monitor before running this sketch.
// 2. Replace "COM3" below with your Arduino Uno's exact COM port.

import processing.serial.*;

Serial myPort;

String angle = "";
String distance = "";
String data = "";
String statusText = "ALL CLEAR";

float pixsDistance;
int iAngle = 90;
int iDistance = 400;
int index1 = 0;

void setup() {
  size(1200, 700);
  smooth();
  // Change "COM3" to match your Arduino COM port (e.g., "COM4" or "/dev/ttyUSB0")
  myPort = new Serial(this, "COM3", 9600);
  myPort.bufferUntil('.');
}

void draw() {
  // Motion blur fade effect
  noStroke();
  fill(0, 8);
  rect(0, 0, width, height - height * 0.08);

  fill(98, 245, 31);
  drawRadar();
  drawLine();
  drawObject();
  drawText();
}

void serialEvent(Serial myPort) {
  data = myPort.readStringUntil('.');
  if (data == null) return;
  data = trim(data);
  if (data.length() < 3) return;
  data = data.substring(0, data.length() - 1);

  index1 = data.indexOf(",");
  if (index1 > 0) {
    angle = data.substring(0, index1);
    distance = data.substring(index1 + 1, data.length());
    iAngle = int(angle);
    iDistance = int(distance);
  }
}

void drawRadar() {
  pushMatrix();
  translate(width / 2, height - height * 0.08);
  noFill();
  strokeWeight(2);
  stroke(98, 
