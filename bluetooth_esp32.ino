#include "BluetoothSerial.h"
#include "esp_camera.h"

BluetoothSerial SerialBT;

void setup() {
  // 1. Start Communication with Mega (Must match Mega's speed)
  Serial.begin(115200); 
  pinMode(4, OUTPUT);
  // 2. Start Bluetooth
  // The name in quotes is what you will see in your phone's Bluetooth settings
  SerialBT.begin("JERRY_BOT"); 
  Serial.println("Bluetooth Started! Open the App and connect.");
}

void loop() {
  // If the Phone sends a command (e.g., 'F')...
  if (SerialBT.available()) {
    char command = SerialBT.read();
    char cmd = SerialBT.read();

// If App sends 'W' (Front Lights On), turn on Flash
    if (cmd == 'W') { 
      analogWrite(4, 50); // Lights ON
    }
    // If App sends 'w' (Front Lights Off), turn off Flash
    else if (cmd == 'w') {
      digitalWrite(4, LOW); // Lights OFF
    }
    // ...Pass it immediately to the Mega
    Serial.write(command);
  }
}