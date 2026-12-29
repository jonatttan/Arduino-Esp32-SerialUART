#include <Arduino.h>

// Pino TX2 padrão da ESP32 é o GPIO 17 (RX2 é o 16)
#define RXD2 16
#define TXD2 17

void setup() {
  Serial.begin(115200); // Monitor Serial da ESP32
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2); // Mesma velocidade do Arduino
  
  Serial.println("ESP32 iniciada. Enviando comandos...");
}

void loop() {
  // Liga os 4 relés um por um
  Serial2.print('A'); delay(1000);
  Serial2.print('B'); delay(1000);
  Serial2.print('C'); delay(1000);
  Serial2.print('D'); delay(2000);

  // Desliga os 4 relés um por um
  Serial2.print('a'); delay(1000);
  Serial2.print('b'); delay(1000);
  Serial2.print('c'); delay(1000);
  Serial2.print('d'); delay(2000);
}