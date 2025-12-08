/*
  Motorcontroller via Serial Monitor
  ----------------------------------
  Mogelijke commando's:

  - motorA forward <snelheid>   : Motor A vooruit met PWM-snelheid (0–255)
  - motorA backward <snelheid>  : Motor A achteruit met PWM-snelheid (0–255)
  - stopA                       : Motor A stoppen

  - motorB forward <snelheid>   : Motor B vooruit met PWM-snelheid (0–255)
  - motorB backward <snelheid>  : Motor B achteruit met PWM-snelheid (0–255)
  - stopB                       : Motor B stoppen

  - both forward <snelheid>     : Beide motoren vooruit met PWM-snelheid (0–255)
  - both backward <snelheid>    : Beide motoren achteruit met PWM-snelheid (0–255)
  - allstop                     : Beide motoren stoppen tegelijk

  - serialoff                   : Seriële communicatie uitschakelen (commando's worden genegeerd)
  - serialon                    : Seriële communicatie weer inschakelen
*/

// Gezamenlijke enable pin voor beide motoren
const int eep = 4;   // zet deze HIGH om de H-brug te enablen

// Motor A pinnen (PWM)
const int in1A = 5;
const int in2A = 6;

// Motor B pinnen (PWM)
const int in1B = 9;
const int in2B = 10;

bool serialActive = true;

void setup() {
  Serial.begin(9600);

  pinMode(eep, OUTPUT);
  pinMode(in1A, OUTPUT);
  pinMode(in2A, OUTPUT);
  pinMode(in1B, OUTPUT);
  pinMode(in2B, OUTPUT);

  digitalWrite(eep, HIGH);  // gezamenlijke enable aan

  stopMotorA();
  stopMotorB();

  Serial.println("Commando's: 'motorA forward 150', 'motorB backward 200', 'both forward 180', 'stopA', 'stopB', 'allstop', 'serialoff', 'serialon'.");
}

void loop() {
  if (!Serial.available()) return;

  String cmd = Serial.readStringUntil('\n');
  cmd.trim();
  cmd.toLowerCase();

  // Altijd verwerken, ook als serialActive false is
  if (cmd == "serialon") {
    serialActive = true;
    Serial.println("Seriële communicatie AAN");
    return;
  }
  if (cmd == "serialoff") {
    serialActive = false;
    Serial.println("Seriële communicatie UIT");
    return;
  }

  if (!serialActive) return;

  // Tokenize: t1 = doel (motora/motorb/both/stopa/stopb/allstop), t2 = richting, t3 = snelheid
  String t1, t2, t3;
  int p1 = cmd.indexOf(' ');
  if (p1 == -1) {
    t1 = cmd;
  } else {
    t1 = cmd.substring(0, p1);
    int p2 = cmd.indexOf(' ', p1 + 1);
    if (p2 == -1) {
      t2 = cmd.substring(p1 + 1);
    } else {
      t2 = cmd.substring(p1 + 1, p2);
      t3 = cmd.substring(p2 + 1);
    }
  }

  int speed = t3.length() ? constrain(t3.toInt(), 0, 255) : 0;

  // Motor A
  if (t1 == "motora") {
    if (t2 == "forward") {
      forwardMotorA(speed);
      Serial.print("Motor A vooruit met snelheid ");
      Serial.println(speed);
    } else if (t2 == "backward") {
      backwardMotorA(speed);
      Serial.print("Motor A achteruit met snelheid ");
      Serial.println(speed);
    } else if (t2 == "") {
      Serial.println("Ontbrekende richting voor motorA. Gebruik 'forward' of 'backward'.");
    } else {
      Serial.println("Onbekende richting voor motorA.");
    }
    return;
  }

  // Motor B
  if (t1 == "motorb") {
    if (t2 == "forward") {
      forwardMotorB(speed);
      Serial.print("Motor B vooruit met snelheid ");
      Serial.println(speed);
    } else if (t2 == "backward") {
      backwardMotorB(speed);
      Serial.print("Motor B achteruit met snelheid ");
      Serial.println(speed);
    } else if (t2 == "") {
      Serial.println("Ontbrekende richting voor motorB. Gebruik 'forward' of 'backward'.");
    } else {
      Serial.println("Onbekende richting voor motorB.");
    }
    return;
  }

  // Beide motoren tegelijk
  if (t1 == "both") {
    if (t2 == "forward") {
      forwardMotorA(speed);
      forwardMotorB(speed);
      Serial.print("Beide motoren vooruit met snelheid ");
      Serial.println(speed);
    } else if (t2 == "backward") {
      backwardMotorA(speed);
      backwardMotorB(speed);
      Serial.print("Beide motoren achteruit met snelheid ");
      Serial.println(speed);
    } else {
      Serial.println("Gebruik 'both forward <snelheid>' of 'both backward <snelheid>'.");
    }
    return;
  }

  // Stopcommando's
  if (t1 == "stopa") {
    stopMotorA();
    Serial.println("Motor A gestopt");
    return;
  }
  if (t1 == "stopb") {
    stopMotorB();
    Serial.println("Motor B gestopt");
    return;
  }
  if (t1 == "allstop") {
    stopMotorA();
    stopMotorB();
    Serial.println("Beide motoren gestopt");
    return;
  }

  // Onbekend
  Serial.println("Onbekend commando.");
}

// Motor A
void forwardMotorA(int speed) {
  analogWrite(in1A, speed);
  analogWrite(in2A, 0);
}
void backwardMotorA(int speed) {
  analogWrite(in1A, 0);
  analogWrite(in2A, speed);
}
void stopMotorA() {
  analogWrite(in1A, 0);
  analogWrite(in2A, 0);
}

// Motor B
void forwardMotorB(int speed) {
  analogWrite(in1B, speed);
  analogWrite(in2B, 0);
}
void backwardMotorB(int speed) {
  analogWrite(in1B, 0);
  analogWrite(in2B, speed);
}
void stopMotorB() {
  analogWrite(in1B, 0);
  analogWrite(in2B, 0);
}
