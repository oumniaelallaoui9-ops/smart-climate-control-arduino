
#include <DHT.h>
#include <Servo.h>

// ===== CONFIGURATION =====

#define DHTPIN 2
#define DHTTYPE DHT22

#define FAN_PIN 8
#define SERVO_PIN 9

#define LED_GREEN 10
#define LED_YELLOW 11
#define LED_RED 12

DHT dht(DHTPIN, DHTTYPE);
Servo volet;

bool ventilateur = false;
bool voletOuvert = false;

void setup() {

  Serial.begin(9600);

  dht.begin();

  pinMode(FAN_PIN, OUTPUT);

  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_RED, OUTPUT);

  digitalWrite(FAN_PIN, LOW);

  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_YELLOW, LOW);
  digitalWrite(LED_RED, LOW);

  volet.attach(SERVO_PIN);
  volet.write(0);

  Serial.println("SYSTEME CLIMATIQUE DEMARRE");
  Serial.println("VOLET FERME A 0 DEGRE");
}

void loop() {

  // ===== LECTURE DU DHT22 =====

  float temperature = dht.readTemperature();
  float humidite = dht.readHumidity();

  if (isnan(temperature) || isnan(humidite)) {

    Serial.println("ERREUR CAPTEUR DHT22");

    ventilateur = false;
    voletOuvert = false;

    digitalWrite(FAN_PIN, LOW);

    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_RED, LOW);

    volet.write(0);

    delay(2000);
    return;
  }

  // ===== VENTILATEUR ET VOLET =====

  if (temperature >= 28) {

    ventilateur = true;
    voletOuvert = true;

  }
  else if (temperature <= 25) {

    ventilateur = false;
    voletOuvert = false;

  }

  digitalWrite(FAN_PIN, ventilateur ? HIGH : LOW);

  volet.write(voletOuvert ? 90 : 0);

  // ===== ETAT DU SYSTEME =====

  String etat;

  if (temperature >= 35) {
    etat = "CRIT";
  }
  else if (temperature >= 28) {
    etat = "WARN";
  }
  else {
    etat = "NORMAL";
  }

  // ===== COMMANDE DES LED =====

  // Eteindre les 3 LED avant de choisir celle qui doit s'allumer
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_YELLOW, LOW);
  digitalWrite(LED_RED, LOW);

  if (temperature >= 35) {

    digitalWrite(LED_RED, HIGH);

  }
  else if (temperature >= 28) {

    digitalWrite(LED_YELLOW, HIGH);

  }
  else {

    digitalWrite(LED_GREEN, HIGH);

  }

  // ===== AFFICHAGE SERIE =====

  Serial.println("----------------------------");

  Serial.print("Temperature : ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidite : ");
  Serial.print(humidite);
  Serial.println(" %");

  Serial.print("Ventilateur : ");
  Serial.println(ventilateur ? "ON" : "OFF");

  Serial.print("Servomoteur : ");
  Serial.println(voletOuvert ? "90 degres (OUVERT)" : "0 degre (FERME)");

  Serial.print("Etat : ");
  Serial.println(etat);

  if (temperature >= 35) {
    Serial.println("!!! ALERTE CRITIQUE : SURCHAUFFE !!!");
    Serial.println("LED ROUGE ALLUMEE");
  }
  else if (temperature >= 28) {
    Serial.println("ATTENTION : TEMPERATURE ELEVEE !");
    Serial.println("LED JAUNE ALLUMEE");
  }
  else {
    Serial.println("OK : TEMPERATURE NORMALE");
    Serial.println("LED VERTE ALLUMEE");
  }

  // ===== DONNEES POUR PYTHON =====

  Serial.print("CLIM,temp=");
  Serial.print(temperature, 1);

  Serial.print(",hum=");
  Serial.print(humidite, 1);

  Serial.print(",fan=");
  Serial.print(ventilateur ? 1 : 0);

  Serial.print(",win=");
  Serial.print(voletOuvert ? 1 : 0);

  Serial.print(",state=");
  Serial.println(etat);

  delay(2000);
}
