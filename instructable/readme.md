# Instructable

Een instructable is een stappenplan - zonder verdere uitleg - hoe je vertrekkend van de bill of materials en gebruik makend van de technische tekeningen de robot kan nabouwen. Ook de nodige stappen om de microcontroller te compileren en te uploaden staan beschreven.  

### stap 1
bestel alle componenten uit de bill of materials  

### stap 2
Print het chassis met een 3D‑printer volgens de technische tekening.
Controleer dat alle bevestigingspunten voor motoren, sensoren en Arduino aanwezig zijn.

### stap 3
Motoren: lijm de motoren stevig achteraan het chassis.
Wielen: bevestig de wielen op de motorassen.
Volgwiel: monteer het volgwiel vooraan het chassis.
Sensor: lijm de lijnsensor aan de voorkant van het chassis, dicht bij de grond.
Arduino Nano: plaats de Arduino op het breakout board en zet vast met bouten en moeren.
Batterij: bevestig de batterij op de voorziene houder

### stap 4
Sluit alles aan volgens het elektrisch schema:
Arduino Nano ↔ Sensor (QTR‑8A)
Arduino Nano ↔ H‑brug (DRV8833)
Arduino Nano ↔ Bluetooth‑module (HC‑05)
Motoren ↔ Uitgangen van de H‑brug
Batterij ↔ Voeding van H‑brug en Arduino Nano
Drukknop ↔ Digitale pin van Arduino Nano
Gebruik Dupont kabels en zorg dat alle verbindingen stevig vastzitten.

### stap 5
Open de Arduino IDE.
Selecteer Board: Arduino Nano en Processor: ATMega328P.
Kies de juiste COM‑poort.
Compileer en upload de code naar de Arduino via USB.

### stap 6
Plaats de robot op een zwart oppervlak → stuur commando calibrate black via de Bluetooth‑app.
Plaats de robot op een wit oppervlak → stuur commando calibrate white.

### stap 7
Schakel de robot in met de batterijschakelaar.
Laat de robot rijden op een lijnvolgend parcours.
Pas parameters aan via de app of commando’s voor optimale prestaties.

### stap 8
Je line follower robot is nu volledig operationeel en klaar om lijnen te volgen
