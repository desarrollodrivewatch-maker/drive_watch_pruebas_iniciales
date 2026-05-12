#include <WiFi.h>

// =====================
// Datos de WiFi
// =====================
const char* WIFI_SSID = "TeleCentro-829e";
const char* WIFI_PASSWORD = "Maradona10@@";

// =====================
// Pines HC-SR04
// =====================
const int TRIG_PIN = 5;
const int ECHO_PIN = 18;

// =====================
// LED interno ESP32
// =====================
const int LED_PIN = 2;

// =====================
// Variables de distancia
// =====================
float distanciaCm = -1;

unsigned long tiempoAnteriorMedicion = 0;
const unsigned long intervaloMedicion = 100;

// =====================
// Variables del LED
// =====================
unsigned long tiempoAnteriorLed = 0;
unsigned long intervaloLed = 1000;
bool estadoLed = LOW;

// =====================
// Variables WiFi
// =====================
unsigned long tiempoAnteriorWiFi = 0;
const unsigned long intervaloRevisionWiFi = 5000;

bool wifiIniciado = false;

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  iniciarWiFi();

  Serial.println("Sistema iniciado: HC-SR04 + LED + WiFi");
}

void loop() {
  unsigned long tiempoActual = millis();

  revisarWiFi(tiempoActual);
  medirDistanciaPeriodicamente(tiempoActual);
  actualizarLed(tiempoActual);
}

// =====================
// WiFi no bloqueante
// =====================
void iniciarWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  wifiIniciado = true;

  Serial.println("Intentando conectar a WiFi...");
}

void revisarWiFi(unsigned long tiempoActual) {
  if (tiempoActual - tiempoAnteriorWiFi >= intervaloRevisionWiFi) {
    tiempoAnteriorWiFi = tiempoActual;

    if (WiFi.status() == WL_CONNECTED) {
      Serial.print("WiFi conectado. IP: ");
      Serial.println(WiFi.localIP());
    } else {
      Serial.println("WiFi desconectado. Reintentando...");
      WiFi.disconnect();
      WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    }
  }
}

// =====================
// Medición periódica
// =====================
void medirDistanciaPeriodicamente(unsigned long tiempoActual) {
  if (tiempoActual - tiempoAnteriorMedicion >= intervaloMedicion) {
    tiempoAnteriorMedicion = tiempoActual;

    distanciaCm = medirDistancia();

    //Serial.print("Distancia: ");
/*
    if (distanciaCm < 0) {
      Serial.println("Sin lectura");
    } else {
      Serial.print(distanciaCm);
      Serial.println(" cm");
    }
    */

    actualizarVelocidadLed();
  }
}

// =====================
// Cambiar velocidad según distancia
// =====================
void actualizarVelocidadLed() {
  if (distanciaCm > 0 && distanciaCm <= 10) {
    intervaloLed = 80;
  } 
  else if (distanciaCm > 10 && distanciaCm <= 20) {
    intervaloLed = 150;
  } 
  else if (distanciaCm > 20 && distanciaCm <= 40) {
    intervaloLed = 300;
  } 
  else if (distanciaCm > 40 && distanciaCm <= 80) {
    intervaloLed = 600;
  } 
  else {
    intervaloLed = 1000;
  }
}

// =====================
// LED sin delay
// =====================
void actualizarLed(unsigned long tiempoActual) {
  if (tiempoActual - tiempoAnteriorLed >= intervaloLed) {
    tiempoAnteriorLed = tiempoActual;

    estadoLed = !estadoLed;
    digitalWrite(LED_PIN, estadoLed);
  }
}

// =====================
// HC-SR04
// =====================
float medirDistancia() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duracion = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duracion == 0) {
    return -1;
  }

  float distancia = duracion * 0.0343 / 2;

  return distancia;
}