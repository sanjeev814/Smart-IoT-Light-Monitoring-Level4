
#include <WiFi.h>
#include <PubSubClient.h>
#include "config.h"

WiFiClient espClient;
PubSubClient mqtt(espClient);

#define LDR_PIN 34
#define LED_PIN 18

unsigned long lastRead = 0;
unsigned long lastReconnect = 0;

const unsigned long READ_INTERVAL = 2000;
const unsigned long RECONNECT_INTERVAL = 5000;

struct Reading {
  int light;
  unsigned long time;
};

Reading bufferData[20];
int bufferCount = 0;

void saveReading(int value) {
  if (bufferCount < 20) {
    bufferData[bufferCount++] = {value, millis()};
  } else {
    for (int i = 1; i < 20; i++) {
      bufferData[i - 1] = bufferData[i];
    }
    bufferData[19] = {value, millis()};
  }
}

void connectWiFi() {
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  }
}

void connectMQTT() {
  if (WiFi.status() == WL_CONNECTED && !mqtt.connected()) {
    if (mqtt.connect("ESP32_Level4_Monitor")) {
      Serial.println("MQTT Connected");
    }
  }
}

void sendBuffer() {
  while (mqtt.connected() && bufferCount > 0) {
    char message[100];

    snprintf(message, sizeof(message),
      "{\"light\":%d,\"time\":%lu}",
      bufferData[0].light,
      bufferData[0].time);

    if (mqtt.publish(MQTT_TOPIC, message)) {
      Serial.println(message);

      for (int i = 1; i < bufferCount; i++) {
        bufferData[i - 1] = bufferData[i];
      }
      bufferCount--;
    } else {
      break;
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  mqtt.setServer(MQTT_SERVER, 1883);
  connectWiFi();
}

void loop() {
  unsigned long now = millis();

  if (now - lastRead >= READ_INTERVAL) {
    lastRead = now;

    int value = analogRead(LDR_PIN);

    digitalWrite(LED_PIN, value < 2000 ? HIGH : LOW);

    Serial.print("Light: ");
    Serial.println(value);

    saveReading(value);
  }

  if (now - lastReconnect >= RECONNECT_INTERVAL) {
    lastReconnect = now;

    if (WiFi.status() != WL_CONNECTED) {
      connectWiFi();
    } else if (!mqtt.connected()) {
      connectMQTT();
    }
  }

  mqtt.loop();

  if (mqtt.connected()) {
    sendBuffer();
  }
}
