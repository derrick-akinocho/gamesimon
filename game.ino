#include <Wire.h>
#include "rgb_lcd.h"

// LCD
rgb_lcd lcd;

// Leds
const int ledGreenPIN = 8;
const int ledRedPIN = 6;
const int ledOrangePIN = 5;
const int ledWhitePIN = 7;
const int ledYellowPIN = 9;

// Moteur (ventilo)
const int motor = 4;

// Joystick
const int vertPIN = A2;
const int horzPIN = A3;
const int selPIN = 3;

// Paramètres du jeu
const int maxTENTS = 3;
const int maxNIV = 3;
int niv = 1;
int tents = 0;
bool mode = false; // false = facile, true = difficile
static bool menuShown = false;

// Séquence de LEDs
int seq[5]; // max 5 pour les 3 niveaux (3,4,5)
int lengthSeq = 3;

// Temps en secondes
unsigned long timeStart;
int timeMax = 15; // temps varie selon le niveau
bool waitingForInput = false;

// Variables de jeu
int inputSeq[5];
int inputIndex = 0;
bool gameStarted = false;
bool gameWon = false;

// ====== FONCTIONS ======
void setColor(int r, int g, int b) {
  lcd.setRGB(r, g, b);
}

void offLeds() {
  digitalWrite(ledGreenPIN, LOW);
  digitalWrite(ledYellowPIN, LOW);
  digitalWrite(ledOrangePIN, LOW);
  digitalWrite(ledRedPIN, LOW);
}

void onLeds(int num) {
  offLeds();
  switch (num) {
    case 0: digitalWrite(ledGreenPIN, HIGH); break;
    case 1: digitalWrite(ledYellowPIN, HIGH); break;
    case 2: digitalWrite(ledRedPIN, HIGH); break;
    case 3: digitalWrite(ledOrangePIN, HIGH); break;
  }
}

int readJoystick() {
  float vertValue, horzValue;
  int button;
  vertValue = analogRead(vertPIN) * (5.0 / 1023.0);
  horzValue = analogRead(horzPIN) * (5.0 / 1023.0);
  button = digitalRead(selPIN);

  if (horzValue < 1.0) return 2; // gauche
  if (horzValue > 4.0) return 3; // droite
  if (vertValue > 4.0) return 0; // haut
  if (vertValue < 1.0) return 1; // bas
  if (button == LOW) return 5;

  return -1; // aucune direction
}

void madeSequences() {
  randomSeed(analogRead(A0));
  for (int i = 0; i < lengthSeq; i++) {
    seq[i] = random(0, 4); // 0=Vert, 1=Jaune, 2=Orange, 3=Rouge
  }
}

void showSeq() {
  for (int i = 0; i < lengthSeq; i++) {
    onLeds(seq[i]);
    delay(mode ? 250 : 450);
    offLeds();
    delay(200);
  }
}

void startLevel() {
  // Réinitialisation variables
  inputIndex = 0;
  waitingForInput = false;

  // Génération de séquence
  lengthSeq = niv + 2; // niv1 => 3, niv2 => 4, niv3 => 5
  madeSequences();

  // Ajustement du temps selon mode
  if (mode) timeMax = 13 - niv; // difficile : temps réduit
  else timeMax = 15;           // facile : 8s

  // Affichage et lancement
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Niv: ");
  lcd.print(niv);
  lcd.setCursor(0, 1);
  lcd.print("LOADING...");
  delay(1000);

  showSeq();

  // Lancement du timer
  timeStart = millis();
  waitingForInput = true;
  inputIndex = 0;
}

void afficherEtat() {
  // (MODIF) Suppression du lcd.clear() => évite le clignotement
  lcd.setCursor(0, 0);
  lcd.print("Niv:  ");   // nettoie la zone
  lcd.setCursor(4, 0);
  lcd.print(niv);


  lcd.setCursor(6, 0);
  lcd.print(" Bad:");
  lcd.print(tents);

  lcd.setCursor(0, 1);
  lcd.print("SYS:");
  lcd.print((tents >= maxTENTS) ? "LOCK" : "UNLOCK ");

  int timeLeft = timeMax - (int)((millis() - timeStart) / 1000);
  if (timeLeft < 0) timeLeft = 0;

  lcd.setCursor(10, 1);
  lcd.print(" T:  ");
  lcd.setCursor(13, 1);
  lcd.print(timeLeft);
}

void nextTryOrLose() {
  setColor(255, 165, 0); // ORANGE erreur

  if (tents >= maxTENTS) {
    setColor(0, 0, 255); // BLEU game over
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("SYSTEME LOCK");
    lcd.setCursor(0, 1);
    lcd.print("BURNINGGGGG....");
    blink(4000);
    delay(5000);

    // Reset jeu
    gameWon = false;
    gameStarted = false;
    menuShown = false; 
    niv = 1;
    tents = 0;
  } else {
    lcd.clear();
    lcd.print("Try again...");
    delay(1000);
    startLevel();
  }
}

void checkSequence() {
  bool ok = true;
  for (int i = 0; i < lengthSeq; i++) {
    if (inputSeq[i] != seq[i]) {
      ok = false;
      break;
    }
  }

  if (ok) {
    niv++;
    setColor(0, 255, 0); // VERT niveau suivant
    lcd.clear();
    lcd.print("VALID !");
    lcd.print(niv <= maxNIV ? niv : maxNIV);
    delay(1000);

    if (niv > maxNIV) {
      gameWon = true;
    } else {
      startLevel();
    }
  } else {
    tents++;
    lcd.clear();
    lcd.print("INCORRECT T_T ");
    delay(1000);
    nextTryOrLose();
  }
}

void winGame() {
  setColor(0, 0, 255); // BLEU victoire
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SECURITY ON :)");
  lcd.setCursor(0, 1);
  lcd.print("Good Game!");

  digitalWrite(ledWhitePIN, HIGH);
  digitalWrite(motor, HIGH); // ventilo ON

  delay(10000);

  digitalWrite(motor, LOW);
  digitalWrite(ledWhitePIN, LOW);

  // Reset jeu
  gameWon = false;
  gameStarted = false;
  menuShown = false;
  niv = 1;
  tents = 0;
}

void blink(int ms) {
  unsigned long start = millis();

  while (millis() - start < ms) {
    // ON
    digitalWrite(ledGreenPIN, HIGH);
    digitalWrite(ledYellowPIN, HIGH);
    digitalWrite(ledOrangePIN, HIGH);
    digitalWrite(ledRedPIN, HIGH);
    delay(150);

    // OFF
    offLeds();
    delay(150);
  }
}

// ====== SETUP ======
void setup() {
  pinMode(ledGreenPIN, OUTPUT);
  pinMode(ledRedPIN, OUTPUT);
  pinMode(ledOrangePIN, OUTPUT);
  pinMode(ledWhitePIN, OUTPUT);
  pinMode(ledYellowPIN, OUTPUT);

  // Joystick
  pinMode(vertPIN, INPUT);
  pinMode(horzPIN, INPUT);
  pinMode(selPIN, INPUT_PULLUP);
  digitalWrite(selPIN, HIGH);

  // Ventilo
  pinMode(motor, OUTPUT);
  digitalWrite(motor, LOW);

  lcd.begin(16, 2);
  Serial.begin(9600);
}

// ====== LOOP ======
void loop() {
  if (!gameStarted) {
    // Phase sélection mode
    if(!menuShown){
      setColor(255, 0, 0); // ROUGE au début
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("ALERTE INCENDIE");
      lcd.setCursor(0, 1);
      lcd.print("<-HARD : EASY->");
      menuShown = true;
    }

    int dir = readJoystick();
    if (dir == 2) { // gauche
      mode = false;
      gameStarted = true;
      startLevel();
    }
    if (dir == 3) { // droite
      mode = true;
      gameStarted = true;
      startLevel();
    }
  }

  if (gameStarted && !gameWon) {
    afficherEtat();

    if (waitingForInput) {
      int dir = readJoystick();

      if (dir >= 0 && dir <= 3) {
        inputSeq[inputIndex] = dir;
        inputIndex++;

        onLeds(dir);
        delay(200);
        offLeds();

        if (inputIndex >= lengthSeq) {
          waitingForInput = false;
          checkSequence();
        }
      }

      if (millis() - timeStart >= (unsigned long)timeMax * 1000UL) {
        waitingForInput = false;
        tents++;
        lcd.clear();
        lcd.print("Tims Up :(");
        delay(1000);
        nextTryOrLose();
      }
    }
  }

  if (gameWon) {
    winGame();
  }
}