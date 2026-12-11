#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Broches du montage Mokxi (ESP32-S3)
const int N1 = 2, N2 = 41, N3 = 40;
const int P1 = 1, P2 = 42;
const int ALARME = 5; // A confirmer sur le montage original
const int SDA_PIN = 8, SCL_PIN = 9;
LiquidCrystal_I2C lcd(0x27, 20, 4);
int ancienNiveau = -2;
bool ancienSignal = false;
unsigned long derniereLecture = 0;

void setup() {
  Serial.begin(115200);
  pinMode(N1, INPUT_PULLUP);
  pinMode(N2, INPUT_PULLUP);
  pinMode(N3, INPUT_PULLUP);
  pinMode(P1, OUTPUT);
  pinMode(P2, OUTPUT);
  pinMode(ALARME, OUTPUT);
  digitalWrite(P1, LOW);
  digitalWrite(P2, LOW);
  digitalWrite(ALARME, LOW);
  Wire.begin(SDA_PIN, SCL_PIN);
  lcd.init();
  lcd.backlight();
}

void loop() {
  unsigned long maintenant = millis();
  if (maintenant - derniereLecture < 50) return;
  derniereLecture = maintenant;
  bool n1 = digitalRead(N1) == LOW;
  bool n2 = digitalRead(N2) == LOW;
  bool n3 = digitalRead(N3) == LOW;

  bool erreur = (n2 && !n1) || (n3 && !n2);
  int niveau = erreur ? -1 : n3 ? 3 : n2 ? 2 : n1 ? 1 : 0;
  // Choix du programme photographié : deux pompes ON en cas d'erreur.
  bool pompe1 = erreur || niveau >= 1;
  bool pompe2 = erreur || niveau >= 2;
  bool signal = erreur ? (maintenant / 600) % 2 :
                niveau == 3 ? (maintenant / 200) % 2 : false;
  digitalWrite(P1, pompe1 ? HIGH : LOW);
  digitalWrite(P2, pompe2 ? HIGH : LOW);
  if (signal != ancienSignal) {
    if (signal) tone(ALARME, 2000);
    else { noTone(ALARME); digitalWrite(ALARME, LOW); }
    ancienSignal = signal;
  }
  if (niveau != ancienNiveau) {
    lcd.clear();
    lcd.setCursor(0, 0);
    if (erreur) lcd.print("ERREUR NIVEAU");
    else if (niveau == 3) lcd.print("NIVEAU CRITIQUE");
    else { lcd.print("CITERNE : NIVEAU "); lcd.print(niveau); }
    lcd.setCursor(0, 1);
    lcd.print(pompe1 ? "P1:ON  " : "P1:OFF ");
    lcd.print(pompe2 ? "P2:ON" : "P2:OFF");
    lcd.setCursor(0, 2);
    lcd.print(erreur ? "ETAT SUR APPLIQUE" : niveau == 3 ? "VOYANT+SIRENE: ON" : "ALARME: OFF");
    Serial.printf("N1N2N3=%d%d%d -> niveau %d\n", n1, n2, n3, niveau);
    ancienNiveau = niveau;
  }
}
