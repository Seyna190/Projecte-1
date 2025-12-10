// Variables d'estat
bool WifiConnected = false;
bool AWSConnected = false;

void setup() {
  // Iniciem cada mòdul
  SetupWifi();
  SetupRFID();
  SetupAWS();
}

void loop() {
  CheckWifi();

  // Si estem connectats a WiFi, connectem a AWS
  if (WifiConnected) {
    CheckAWS();

    // Si estem connectats a AWS mirem si hi ha targeta
    if (AWSConnected) {
      String tag;
      if (CheckRFID(tag)) {
        PublicaTag(tag);
      }
    }
  }

  delay(1000);
}
