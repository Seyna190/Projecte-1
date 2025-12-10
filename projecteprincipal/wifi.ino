#include <WiFi.h>

const char *ssid = "vodafone9D90";
const char *password = "YMNY2Y5YDZYGMW";

void SetupWifi() {
  Serial.begin(115200);
  delay(100);
  Serial.println("\nConnectant a WiFi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n✅ WiFi connectat!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
  WifiConnected = true;
}

void CheckWifi() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("⚠️ Connexió WiFi perduda. Reconnectant...");
    WifiConnected = false;
    WiFi.disconnect();
    WiFi.reconnect();

    unsigned long startTime = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - startTime < 10000) {
      delay(500);
      Serial.print(".");
    }

    if (WiFi.status() == WL_CONNECTED) {
      Serial.println("\n✅ Reconnectat a WiFi!");
      WifiConnected = true;
    } else {
      Serial.println("\n❌ No s'ha pogut reconnectar a WiFi.");
    }
  } else {
    WifiConnected = true;
  }
}