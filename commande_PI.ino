#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <SimpleTimer.h>
float erreur = 0.0;
float erreur_integree = 0.0;
float Kp = 1.0;      // ← à ajuster selon mon système
float Ki = 0.5;     // ← à ajuster selon mon système
float commande = 0.0;

SimpleTimer timer;
SimpleTimer timerAsservissement;

const int pinOfcommande = 9;
const int pinOfEncoder = 2;
const float impulNmbr = 304.0;  // 304 impulsions par tour
const int consigne = 530;

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

volatile unsigned long pulseCount = 0;  // Compteur d'impulsions
float currentRPM = 0.0;                 // Vitesse moyenne mesurée

int outValue = 0;

void setup() {
  pinMode(pinOfcommande, OUTPUT);
  pinMode(pinOfEncoder, INPUT);
  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("Échec OLED !");
    while (true)
      ;
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  attachInterrupt(digitalPinToInterrupt(pinOfEncoder), encoderISR, RISING);
  timerAsservissement.setInterval(20);
  timer.setInterval(200);  // Mettre à jour l'affichage toutes les 0.2 secondes
  analogWrite(pinOfcommande, 255);
}

void loop() {

  // Mettre à jour l'affichage toutes les 0.02 secondes
  if (timer.isReady()) {
    affiche();
  }

  // réglage PI toutes les 0.02 secondes
  if (timerAsservissement.isReady()) {
    calculerVitesse();
  }
}

void encoderISR() {
  pulseCount++;  // Incrémenter à chaque front montant
}

void affiche() {
  display.clearDisplay();
  display.setCursor(0, 0);


  display.print("consigne: ");
  display.print(consigne);
  display.println("tr/min");
  display.println("<><><><><>");

  display.print("Mesure: ");
  display.print(currentRPM, 1);
  display.println("tr/min");

  display.display();
}

void calculerVitesse() {
  noInterrupts();
  unsigned long totalPulses = pulseCount;
  pulseCount = 0;
  interrupts();

  float tours = (float)totalPulses / impulNmbr;
  currentRPM = tours * 60.0 / 0.02;  // tr/min (0.02 = 20ms)

  erreur = consigne - currentRPM;

  // Intégration de l'erreur (discrète)
  erreur_integree += erreur * 0.02;  // 0.02s = période d'échantillonnage Te

  // Anti-windup : limite l'accumulation excessive de l'intégrale
  if (erreur_integree > 500) erreur_integree = 500;
  if (erreur_integree < -500) erreur_integree = -500;

  // Commande PI
  commande = Kp * erreur + Ki * erreur_integree;

  // Saturation PWM
  if (commande < 0) commande = 0;
  if (commande > 255) commande = 255;

  analogWrite(pinOfcommande, commande);

  // Envoi vers notre traceur série
  Serial.print("Consigne:");
  Serial.print(consigne);
  Serial.print(",Mesure:");
  Serial.print(currentRPM);
  Serial.print(",Erreur:");
  Serial.print(erreur);
  Serial.print(",Commande:");
  Serial.println(commande);
}
