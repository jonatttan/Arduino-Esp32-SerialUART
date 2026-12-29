#include <Arduino.h>
#include <SoftwareSerial.h>

// Cria uma porta serial nos pinos 10 (RX) e 11 (TX)
SoftwareSerial espSerial(10, 11);

// Pinos dos 4 relés
const int relePins[4] = {2, 3, 4, 5};

void setup() {
  Serial.begin(9600);      // USB livre para debug
  espSerial.begin(9600);   // Comunicação com a ESP32

  // Configura os relés (Lógica invertida: HIGH = desligado)
  for (int i = 0; i < 4; i++) {
    pinMode(relePins[i], OUTPUT);
    digitalWrite(relePins[i], HIGH);
  }

  Serial.println("Arduino pronto e aguardando comandos da ESP32...");
}

void loop() {
  if (espSerial.available()) {
    char comando = espSerial.read();

    switch (comando) {
      // Ligar relés (letras maiúsculas)
      case 'A': digitalWrite(relePins[0], LOW);  Serial.println("Rele 1 LIGADO"); break;
      case 'B': digitalWrite(relePins[1], LOW);  Serial.println("Rele 2 LIGADO"); break;
      case 'C': digitalWrite(relePins[2], LOW);  Serial.println("Rele 3 LIGADO"); break;
      case 'D': digitalWrite(relePins[3], LOW);  Serial.println("Rele 4 LIGADO"); break;

      // Desligar relés (letras minúsculas)
      case 'a': digitalWrite(relePins[0], HIGH); Serial.println("Rele 1 DESLIGADO"); break;
      case 'b': digitalWrite(relePins[1], HIGH); Serial.println("Rele 2 DESLIGADO"); break;
      case 'c': digitalWrite(relePins[2], HIGH); Serial.println("Rele 3 DESLIGADO"); break;
      case 'd': digitalWrite(relePins[3], HIGH); Serial.println("Rele 4 DESLIGADO"); break;
    }
  }
}