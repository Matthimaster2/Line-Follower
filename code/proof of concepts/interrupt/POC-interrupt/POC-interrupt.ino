// --- Pin configuratie ---
const int buttonPin = 4;   // Drukknop aangesloten op digitale pin 4
const int ledPin = 3;      // LED aangesloten op digitale pin 3

// --- Variabelen voor status en debouncing ---
volatile bool ledState = false;              // Houdt bij of LED aan of uit is
volatile unsigned long lastDebounceTime = 0; // Tijdstip van laatste knopactie
unsigned long debounceDelay = 50;            // Minimale tijd tussen twee geldige drukken (ms)

void setup() {
  // Stel pinnen in
  pinMode(buttonPin, INPUT_PULLUP);  // Knop als input met interne pull-up weerstand
  pinMode(ledPin, OUTPUT);           // LED als output

  // Koppel interrupt aan de knop
  // digitalPinToInterrupt(buttonPin) vertaalt pin naar interrupt-nummer
  // RISING = interrupt bij overgang van LOW naar HIGH
  attachInterrupt(digitalPinToInterrupt(buttonPin), buttonInterrupt, RISING);
}

void loop() {
  // Hoofdloop blijft vrij voor andere taken
  // De knop wordt volledig afgehandeld in de interruptfunctie
}

void buttonInterrupt() {
  // Lees de huidige status van de knop
  int buttonState = digitalRead(buttonPin);

  // Controleer of er genoeg tijd verstreken is sinds de laatste druk (debounce)
  if ((millis() - lastDebounceTime) > debounceDelay) {
    // Als knop HIGH is (afhankelijk van bedrading)
    if (buttonState == HIGH) {
      // Wissel de LED-status (toggle)
      ledState = !ledState;

      // Zet LED aan of uit volgens nieuwe status
      digitalWrite(ledPin, ledState);
    }

    // Update tijdstip van laatste geldige druk
    lastDebounceTime = millis();
  }
}
