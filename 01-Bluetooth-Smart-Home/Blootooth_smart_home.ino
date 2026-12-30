// ==========================================
//  Sanket Chavan Experiment
//  Project: Smartphone Bluetooth Smart Home
//  Arduino UNO + HC-05 + 2-Channel Relay
//  YouTube: Sanket Chavan Experiment
// ==========================================

#include <SoftwareSerial.h>

SoftwareSerial bt(10, 11); // RX = D10 (HC-05 TX), TX = D11 (HC-05 RX via divider)

const int lightRelay = 7;
const int fanRelay   = 8;

void setup() {
  bt.begin(9600);
  Serial.begin(9600);

  pinMode(lightRelay, OUTPUT);
  pinMode(fanRelay, OUTPUT);

  // Active-LOW Relay: HIGH = OFF on startup (Safe Start)
  digitalWrite(lightRelay, HIGH);
  digitalWrite(fanRelay, HIGH);

  Serial.println("Sanket Chavan Experiment - Smart Home Ready!");
  bt.println("Sanket Chavan Experiment Ready!");
}

void loop() {
  if (bt.available()) {
    char cmd = bt.read();
    Serial.print("Received: ");
    Serial.println(cmd);

    if (cmd == '1') {
      digitalWrite(lightRelay, LOW);
      bt.println("LIGHT: ON");
    }
    else if (cmd == '2') {
      digitalWrite(lightRelay, HIGH);
      bt.println("LIGHT: OFF");
    }
    else if (cmd == '3') {
      digitalWrite(fanRelay, LOW);
      bt.println("FAN: ON");
    }
    else if (cmd == '4') {
      digitalWrite(fanRelay, HIGH);
      bt.println("FAN: OFF");
    }
    else if (cmd == 'A' || cmd == 'a') {
      digitalWrite(lightRelay, LOW);
      digitalWrite(fanRelay, LOW);
      bt.println("ALL: ON");
    }
    else if (cmd == '0') {
      digitalWrite(lightRelay, HIGH);
      digitalWrite(fanRelay, HIGH);
      bt.println("ALL: OFF");
    }
  }
}
