#include <SoftwareSerial.h>

// RX van HC-05 naar pin 10 van Arduino
// TX van HC-05 naar pin 11 van Arduino
SoftwareSerial BTSerial(2, 3); // RX, TX

void setup() {
  // Start de hardware serial (USB naar PC)
  Serial.begin(9600);
  // Start de software serial (Bluetooth naar HC-05)
  BTSerial.begin(9600);

  Serial.println("HC-05 communicatie gestart. Typ iets in de Serial Monitor:");
}

void loop() {
  // Ontvang data van de HC-05 en stuur naar Serial Monitor
  if (BTSerial.available()) {
    char c = BTSerial.read();
    Serial.write(c);
  }

  // Ontvang data van de Serial Monitor en stuur naar HC-05
  if (Serial.available()) {
    char c = Serial.read();
    BTSerial.write(c);
  }
}
