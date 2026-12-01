#include <Arduino.h>

#define PIN_RX_STM32 18
#define PIN_TX_STM32 17

void setup() {
  Serial.begin(115200);                                      // Hacia PC (Python)
  Serial1.begin(115200, SERIAL_8N1, PIN_RX_STM32, PIN_TX_STM32); // Hacia STM32
  delay(500);
  Serial.println("# Puente ESP32-S3 <-> STM32 iniciado");
}

void loop() {
  // 1. De STM32 hacia Python
  while (Serial1.available()) {
    String linea = Serial1.readStringUntil('\n');
    linea.trim();
    if (linea.length() > 0) {
      Serial.println(linea);
    }
  }

  // 2. De Python hacia STM32
  while (Serial.available()) {
    String comando = Serial.readStringUntil('\n');
    comando.trim();
    if (comando.length() > 0) {
      Serial1.println(comando);
    }
  }
}
