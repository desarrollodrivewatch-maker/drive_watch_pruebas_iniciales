#include <WiFi.h>
#include <WebServer.h>

const char* WIFI_SSID = "TeleCentro-829e";
const char* WIFI_PASSWORD = "Maradona10@@";

const int TRIG_PIN = 5;
const int ECHO_PIN = 18;

WebServer server(80);

float lastDistance = -1;
unsigned long lastReadTime = 0;
const unsigned long SENSOR_INTERVAL = 300;

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  connectWiFi();

  server.on("/", handleRoot);
  server.on("/distance", handleDistance);
  server.onNotFound(handleNotFound);

  server.begin();

  Serial.println("Servidor iniciado.");
  Serial.print("Abrir en navegador: http://");
  Serial.println(WiFi.localIP());
}

void loop() {
  server.handleClient();

  unsigned long now = millis();

  if (now - lastReadTime >= SENSOR_INTERVAL) {
    lastReadTime = now;
    lastDistance = readDistanceCm();
  }
}

void connectWiFi() {
  Serial.println("Conectando a WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  int attempts = 0;

  while (WiFi.status() != WL_CONNECTED && attempts < 40) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("WiFi conectado.");
    Serial.print("IP del ESP32: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("No se pudo conectar al WiFi.");
  }
}

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    Serial.println("Sin lectura del sensor.");
    return -1;
  }

  float distance = duration * 0.0343 / 2;

  //Serial.print("Distancia: ");
  //Serial.print(distance);
  //Serial.println(" cm");

  return distance;
}

void handleRoot() {
  String html = "";
  html += "<!DOCTYPE html>";
  html += "<html>";
  html += "<head>";
  html += "<meta charset='UTF-8'>";
  html += "<title>ESP32 HC-SR04</title>";
  html += "</head>";
  html += "<body>";
  html += "<h1>ESP32 funcionando</h1>";
  html += "<p>Endpoint de distancia:</p>";
  html += "<a href='/distance'>/distance</a>";
  html += "</body>";
  html += "</html>";

  server.send(200, "text/html", html);
}

void handleDistance() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET");
  server.sendHeader("Access-Control-Allow-Headers", "*");

  String json = "{";
  json += "\"distance_cm\":";
  json += String(lastDistance, 2);
  json += ",";
  json += "\"status\":\"";

  if (lastDistance < 0) {
    json += "error";
  } else {
    json += "ok";
  }

  json += "\"";
  json += "}";

  server.send(200, "application/json", json);
}

void handleNotFound() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(404, "text/plain", "Ruta no encontrada");
}
