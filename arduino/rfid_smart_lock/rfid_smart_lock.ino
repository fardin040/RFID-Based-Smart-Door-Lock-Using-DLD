/*
  RFID-Based Smart Door Lock — Using Digital Logic Design
  Group 13 | ETE Department | Submitted to Dr. Nursadul Mamun

  IMPORTANT: This firmware performs NO lock logic whatsoever.
  It only reads the RFID card UID and drives two GPIO pins:
    - D7 (signal A): pulses HIGH ~300-500ms on an AUTHORIZED card
    - D6 (signal B): pulses HIGH ~1s on an UNAUTHORIZED card (wrong-card alarm)

  Everything downstream (unlocking, timing, auto re-lock, status LEDs,
  buzzer, alarm, entry counter) is implemented entirely in 7400-series
  TTL hardware — see the full project report / README for the schematic.
*/

#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN    10
#define RST_PIN   9
#define OUT_PIN   7      // signal A: -> 74LS04 input AND 74LS74 CLK
#define ALARM_PIN 6      // signal B: -> Alarm LED AND 74LS32 (wrong-card alarm)

MFRC522 rfid(SS_PIN, RST_PIN);

// Store authorized UID(s) here — read your own card's UID via Serial Monitor first
byte authorizedUID[4] = {0xDE, 0xAD, 0xBE, 0xEF};

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  pinMode(OUT_PIN, OUTPUT);
  pinMode(ALARM_PIN, OUTPUT);
  digitalWrite(OUT_PIN, LOW);    // idle = LOW = no valid-card event
  digitalWrite(ALARM_PIN, LOW);  // idle = LOW = no alarm event
}

bool isAuthorized(MFRC522::Uid uid) {
  if (uid.size != 4) return false;
  for (byte i = 0; i < 4; i++) {
    if (uid.uidByte[i] != authorizedUID[i]) return false;
  }
  return true;
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    return;
  }

  if (isAuthorized(rfid.uid)) {
    Serial.println("Authorized card - pulsing A HIGH");
    digitalWrite(OUT_PIN, HIGH);
    delay(300);                    // 100ms-1s all work fine; only a clean edge matters
    digitalWrite(OUT_PIN, LOW);
  } else {
    Serial.println("Unauthorized card - pulsing B (alarm) HIGH");
    digitalWrite(ALARM_PIN, HIGH);
    delay(1000);                   // deliberately longer than the valid-scan beep
    digitalWrite(ALARM_PIN, LOW);
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();          // prevents the same tap from being read twice
  delay(1000);                     // debounce before next read
}
