#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT22.h> // Librería para DHT22

// 1. Configuración de Wi-Fi y MQTT
const char* ssid = "DEPTO";
const char* password = "departamento173";
const char* mqtt_server = "broker.hivemq.com";

// 2. Configuración del Sensor
#define DHTPIN 13 
DHT22 dht22(DHTPIN); // Objeto del sensor

// 3. Inicialización de Clientes
WiFiClient espClient;
PubSubClient client(espClient);

unsigned long lastMsg = 0;
const long interval = 5000;

void setup_wifi() {
  delay(10);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi conectado.");
}

void reconnect() {
  while (!client.connected()) {
    String clientId = "ESP32Client-" + String(random(0, 0xffff), HEX);
    if (client.connect(clientId.c_str())) {
      Serial.println("Conectado al broker MQTT");
    } else {
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  setup_wifi();
  client.setServer(mqtt_server, 1883);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  unsigned long now = millis();
  if (now - lastMsg > interval) {
    lastMsg = now;

    // Lectura del DHT22
    float temperatura = dht22.getTemperature();
    float humedad = dht22.getHumidity();

    // Verificación (la librería devuelve -999 si hay error)
    if (isnan(temperatura) || isnan(humedad) || temperatura == -999) {
      Serial.println("¡Error al leer del sensor DHT22!");
    } else {
      char tempString[8], humString[8];
      dtostrf(temperatura, 1, 2, tempString);
      dtostrf(humedad, 1, 2, humString);

      client.publish("/dispositivo/temperatura", tempString);
      client.publish("/dispositivo/humedad", humString);

      Serial.print("T: "); Serial.print(tempString);
      Serial.print("°C | H: "); Serial.print(humString);
      Serial.println("%");
    }
  }
}