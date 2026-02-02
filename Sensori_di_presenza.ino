// sensori di presenza 

const int pinOttico = 6;    // sensore ottico (E18-D80NK)
const int pinInduttivo = 4; // sensore induttivo (PNP NO)
const int pinLed = 7;       // LED segnalazione

const unsigned long debounceDelay = 50; // ms
const unsigned long reportInterval = 500; // ms per stampa serial

int statoOttico = HIGH;
int statoInduttivo = LOW;
int lastOttico = HIGH;
int lastInduttivo = LOW;
unsigned long lastDebounceTimeOttico = 0;
unsigned long lastDebounceTimeInduttivo = 0;
unsigned long lastReportTime = 0;

void setup() {
  Serial.begin(9600);
  // Sensore ottico: resistenza esterna 10k tra D6 e +5V
  pinMode(pinOttico, INPUT_PULLUP);
  // Sensore induttivo: usare pin INPUT con pull-down esterno 10k verso GND sulla breadboard
  pinMode(pinInduttivo, INPUT);
  pinMode(pinLed, OUTPUT);
  digitalWrite(pinLed, LOW);
  Serial.println("Progetto ITS - Sensori presenza (breadboard) avviato");
}

void loop() {
  leggiSensori();
  aggiornaSegnalazione();
  if (millis() - lastReportTime >= reportInterval) {
    stampaStato();
    lastReportTime = millis();
  }
}

void leggiSensori() {
  int letturaOttico = digitalRead(pinOttico);
  if (letturaOttico != lastOttico) {
    lastDebounceTimeOttico = millis();
  }
  if ((millis() - lastDebounceTimeOttico) > debounceDelay) {
    if (letturaOttico != statoOttico) {
      statoOttico = letturaOttico;
    }
  }
  lastOttico = letturaOttico;

  int letturaInduttivo = digitalRead(pinInduttivo);
  if (letturaInduttivo != lastInduttivo) {
    lastDebounceTimeInduttivo = millis();
  }
  if ((millis() - lastDebounceTimeInduttivo) > debounceDelay) {
    if (letturaInduttivo != statoInduttivo) {
      statoInduttivo = letturaInduttivo;
    }
  }
  lastInduttivo = letturaInduttivo;
}

void aggiornaSegnalazione() {
  bool presenzaOttico = (statoOttico == LOW);   // LOW 
  bool presenzaInduttivo = (statoInduttivo == HIGH); // HIGH 

  if (presenzaOttico || presenzaInduttivo) {
    digitalWrite(pinLed, HIGH);
  } else {
    digitalWrite(pinLed, LOW);
  }
}

void stampaStato() {
  bool presenzaOttico = (statoOttico == LOW);
  bool presenzaInduttivo = (statoInduttivo == HIGH);

  Serial.print("Ottico: ");
  Serial.print(presenzaOttico ? "PRESENTE" : "ASSENTE");
  Serial.print("  |  Induttivo: ");
  Serial.print(presenzaInduttivo ? "PRESENTE" : "ASSENTE");
  Serial.print("  |  LED: ");
  Serial.println(digitalRead(pinLed) == HIGH ? "ON" : "OFF");
}