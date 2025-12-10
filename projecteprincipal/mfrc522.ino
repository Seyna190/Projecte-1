#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 5
#define RST_PIN 0

MFRC522 rfid(SS_PIN, RST_PIN);

void SetupRFID() {
  SPI.begin();
  rfid.PCD_Init();
  Serial.println("✅ Lector RFID inicialitzat.");
}

bool CheckRFID(String &tag) {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    return false;
  }

  tag = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    tag += String(rfid.uid.uidByte[i], HEX);
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  Serial.print("💳 Targeta detectada: ");
  Serial.println(tag);

  return true;
}