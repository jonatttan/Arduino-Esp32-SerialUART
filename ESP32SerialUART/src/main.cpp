#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>

// Pinos UART2 para comunicação com o Arduino
#define RXD2 16
#define TXD2 17

// Pinos do Sensor Ultrassônico HC-SR04
const byte TRIG_PIN = 4;
const byte ECHO_PIN = 15;

// Pinos do Leitor RFID RC522 (Barramento VSPI padrão da ESP32)
const byte RFID_SS_PIN = 5;
const byte RFID_RST_PIN = 22;

const unsigned long ECHO_TIMEOUT_US = 30000UL;
const unsigned long ARM_DELAY_MS = 5000UL;
const float CRITICAL_DISTANCE_CM = 30.0f;

// UID autorizado (HEX, sem espaços)
const char AUTHORIZED_UID[] = "A3255697";

MFRC522 rfid(RFID_SS_PIN, RFID_RST_PIN);
bool systemEnabled = false;
bool alarmLatched = false;
unsigned long armStartedAtMs = 0;

// Envia comando serial para o Arduino acionar os relés 1 (Sistema) ou 4 (Alarme)
void setRemoteRelay(byte relayNumber, bool energized) {
  if (relayNumber == 1) {
    Serial2.print(energized ? 'A' : 'a');
  } else if (relayNumber == 4) {
    Serial2.print(energized ? 'D' : 'd');
  }
}

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);
  if (duration == 0) return -1.0f;
  return duration / 58.0f;
}

String currentUidHex() {
  String uid;
  for (byte i = 0; i < rfid.uid.size; ++i) {
    if (rfid.uid.uidByte[i] < 0x10) uid += '0';
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();
  return uid;
}

void handleCard() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;

  String uid = currentUidHex();
  Serial.print(F("UID lido: "));
  Serial.println(uid);

  if (uid.equals(AUTHORIZED_UID)) {
    systemEnabled = !systemEnabled;
    if (systemEnabled) {
      alarmLatched = false;
      armStartedAtMs = millis();
      setRemoteRelay(1, true);   // Liga Relé 1 no Arduino
      setRemoteRelay(4, false);  // Garante Relé 4 desligado no Arduino
      Serial.println(F("Sistema ATIVADO; monitoramento inicia em 5 segundos"));
    } else {
      setRemoteRelay(1, false);  // Desliga Relé 1 no Arduino
      setRemoteRelay(4, false);  // Desliga Relé 4 no Arduino
      alarmLatched = false;
      Serial.println(F("Sistema DESATIVADO; reles 1 e 4 desligados"));
    }
  } else {
    Serial.println(F("Cartao nao autorizado; estado nao alterado"));
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2); // UART para o Arduino

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  // Garante que os relés no Arduino iniciem desligados
  delay(500); 
  setRemoteRelay(1, false);
  setRemoteRelay(4, false);

  SPI.begin(); // Inicia VSPI nos pinos SCK=18, MISO=19, MOSI=23, SS=5
  rfid.PCD_Init();
  Serial.println(F("Pronto. Aproxime um cartao para ler seu UID."));
}

void loop() {
  handleCard();

  if (systemEnabled && !alarmLatched &&
      (long)(millis() - armStartedAtMs) >= (long)ARM_DELAY_MS) {
    float distanceCm = readDistanceCm();
    Serial.print(F("Distancia medida: "));
    Serial.println(distanceCm);
    if (distanceCm >= 0.0f && distanceCm < CRITICAL_DISTANCE_CM) {
      alarmLatched = true;
      setRemoteRelay(4, true); // Trava Relé 4 (Alarme) no Arduino
      Serial.println(F("Distancia < 30 cm: rele 4 travado ate desativar por RFID"));
    }
  }
  delay(50);
}
