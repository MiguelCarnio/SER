#include <Arduino.h>

const int interruptor = 13;

bool estadoAnterior = HIGH;
unsigned long ultimoTempo = 0;
const unsigned long debounceDelay = 80;

void setup() {
  pinMode(interruptor, INPUT_PULLUP);
  Serial.begin(115200);
  Serial.println("ARDUINO_PRONTO");
}

void loop() {
  bool estadoAtual = digitalRead(interruptor);

  if (estadoAtual == LOW && estadoAnterior == HIGH) {
    unsigned long agora = millis();

    if ((agora - ultimoTempo) > debounceDelay) {
      Serial.println("EVENTO: BOTAO_CLICADO");
      ultimoTempo = agora;
    }
  }

  estadoAnterior = estadoAtual;
  delay(10);
}