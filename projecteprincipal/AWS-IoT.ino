
// === CheckAWS i PublicaTag sense canvis (ja els tens perfectes) ===

#include "secrets.h"
#include <WiFiClientSecure.h>
#include <MQTTClient.h>
#include <ArduinoJson.h>

extern bool AWSConnected;  // 🔹 Afegeix això
extern bool WifiConnected; // (opcional, només si la uses aquí)

#define THINGNAME "ESP32"
#define AWS_IOT_SUBSCRIBE_TOPIC "iticbcn/aula43/sub"
#define AWS_IOT_PUBLISH_TOPIC   "iticbcn/aula43/pub"

WiFiClientSecure net = WiFiClientSecure();
MQTTClient client = MQTTClient(256);

void messageHandler(String &topic, String &payload) {
  Serial.println("📩 Missatge rebut:");
  Serial.print("Topic: ");
  Serial.println(topic);
  Serial.print("Payload: ");
  Serial.println(payload);
}

void SetupAWS() {
  Serial.println("Iniciant connexió amb AWS IoT...");
  net.setCACert(AWS_CERT_CA);
  net.setCertificate(AWS_CERT_CRT);
  net.setPrivateKey(AWS_CERT_PRIVATE);

  client.begin(AWS_IOT_ENDPOINT, 8883, net);
  client.onMessage(messageHandler);

  Serial.print("Connectant a AWS IoT...");
  if (client.connect(THINGNAME)) {
    Serial.println("\n✅ Connectat a AWS IoT!");
    client.subscribe(AWS_IOT_SUBSCRIBE_TOPIC);
    AWSConnected = true;
  } else {
    Serial.println("\n❌ Error al connectar a AWS.");
    AWSConnected = false;
  }
}

void CheckAWS() {
  if (!client.connected()) {
    AWSConnected = false;
    Serial.println("⚠️ AWS IoT desconnectat, reintentant...");
    if (client.connect(THINGNAME)) {
      Serial.println("✅ Reconnectat a AWS!");
      client.subscribe(AWS_IOT_SUBSCRIBE_TOPIC);
      AWSConnected = true;
    } else {
      Serial.println("❌ No s'ha pogut reconnectar a AWS.");
    }
  } else {
    AWSConnected = true;
    client.loop();
  }
}

void PublicaTag(String tagID) {
  if (!AWSConnected) return;

  StaticJsonDocument<200> doc;
  doc["thing"] = THINGNAME;
  doc["tag"] = tagID;
  doc["timestamp"] = millis();

  char jsonBuffer[256];
  serializeJson(doc, jsonBuffer);

  if (client.publish(AWS_IOT_PUBLISH_TOPIC, jsonBuffer)) {
    Serial.println("📤 Publicat a AWS IoT:");
    Serial.println(jsonBuffer);
  } else {
    Serial.println("❌ Error al publicar.");
  }
}
