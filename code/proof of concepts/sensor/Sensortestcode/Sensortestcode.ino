const int sensorPins[8] = {A0, A1, A2, A3, A4, A5, A6, A7};
int sensorValues[8];
const int irEnablePin = 13;

bool debug = false; // standaard uit

void setup() {
  Serial.begin(9600);
  pinMode(irEnablePin, OUTPUT);
  digitalWrite(irEnablePin, HIGH); // of LOW afhankelijk van QR-8A
}

void loop() {
  // Check of er een commando binnenkomt
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim(); // spaties/enter wegdoen
    if (cmd == "start") {
      debug = true;
      Serial.println("Seriële communicatie AAN");
    } else if (cmd == "stop") {
      debug = false;
      Serial.println("Seriële communicatie UIT");
    }
  }

  // Lees sensoren
  for (int i = 0; i < 8; i++) {
    sensorValues[i] = analogRead(sensorPins[i]);
  }

  // Alleen printen als debug aan staat
  if (debug) {
    for (int i = 0; i < 8; i++) {
      Serial.print(sensorValues[i]);
      Serial.print("\t");
    }
    Serial.println();
  }

  delay(1000);
}