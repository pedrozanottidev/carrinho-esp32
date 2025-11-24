// Carrinho ESP32 via Bluetooth (compatível com o PDF enviado)
// Autor: (adaptado para uso prático)
// Pinos conforme documento: GPIO13, GPIO27, GPIO26, GPIO25

#include "BluetoothSerial.h"

#define PIN1 13  // IN1 - motor 1 direção A
#define PIN2 27  // IN2 - motor 1 direção B
#define PIN3 26  // IN3 - motor 2 direção A
#define PIN4 25  // IN4 - motor 2 direção B

BluetoothSerial SerialBT;
char comando = 0;

void setup() {
  Serial.begin(115200);
  delay(100);

  // Inicializa Bluetooth com nome "Carrinho Falido"
  if (!SerialBT.begin("Carrinho Falido")) {
    Serial.println("Falha ao iniciar Bluetooth");
  } else {
    Serial.println("Bluetooth iniciado: Carrinho Falido");
  }

  // Configura os pinos como saída
  pinMode(PIN1, OUTPUT);
  pinMode(PIN2, OUTPUT);
  pinMode(PIN3, OUTPUT);
  pinMode(PIN4, OUTPUT);

  // Garante estado inicial desligado
  parar(); // função abaixo que zera todos os pinos

  Serial.println("Fim do setup. Aguardando comando via Bluetooth...");
  delay(2000); // atraso inicial conforme o PDF
}

void loop() {
  // lê apenas se houver dados
  if (SerialBT.available()) {
    comando = SerialBT.read();
    // normaliza para maiúscula (caso o app envie minúsculas)
    if (comando >= 'a' && comando <= 'z') comando = comando - 'a' + 'A';

    Serial.print("Recebido via BT: ");
    Serial.println(comando);

    executarComando(comando);

    // opcional: enviar confirmação ao app (útil para debug)
    SerialBT.print("ACK:");
    SerialBT.println(comando);
  }
  // small delay to avoid busy loop
  delay(5);
}

void executarComando(char c) {
  switch (c) {
    case 'F': { // Frente
      digitalWrite(PIN1, HIGH);
      digitalWrite(PIN2, LOW);
      digitalWrite(PIN3, HIGH);
      digitalWrite(PIN4, LOW);
      break;
    }

    case 'B': { // Ré
      digitalWrite(PIN1, LOW);
      digitalWrite(PIN2, HIGH);
      digitalWrite(PIN3, LOW);
      digitalWrite(PIN4, HIGH);
      break;
    }

    case 'R': { // Direita (girar pra direita — motor 1 liga horário)
      digitalWrite(PIN1, HIGH);
      digitalWrite(PIN2, LOW);
      digitalWrite(PIN3, LOW);
      digitalWrite(PIN4, LOW);
      break;
    }

    case 'L': { // Esquerda (girar pra esquerda — motor 2 liga horário)
      digitalWrite(PIN1, LOW);
      digitalWrite(PIN2, LOW);
      digitalWrite(PIN3, HIGH);
      digitalWrite(PIN4, LOW);
      break;
    }

    case 'I': { // Frente + Direita (descrito no PDF como 'I')
      digitalWrite(PIN1, HIGH);
      digitalWrite(PIN2, LOW);
      digitalWrite(PIN3, LOW);
      digitalWrite(PIN4, HIGH);
      break;
    }

    case 'G': { // Frente + Esquerda (descrito no PDF como 'G')
      digitalWrite(PIN1, LOW);
      digitalWrite(PIN2, HIGH);
      digitalWrite(PIN3, HIGH);
      digitalWrite(PIN4, LOW);
      break;
    }

    case 'J': { // Ré Direita (descrito no PDF como 'J')
      digitalWrite(PIN1, LOW);
      digitalWrite(PIN2, HIGH);
      digitalWrite(PIN3, LOW);
      digitalWrite(PIN4, LOW);
      break;
    }

    case 'H': { // Ré Esquerda (descrito no PDF como 'H')
      digitalWrite(PIN1, LOW);
      digitalWrite(PIN2, LOW);
      digitalWrite(PIN3, LOW);
      digitalWrite(PIN4, HIGH);
      break;
    }

    default: { // Parar (qualquer outro caractere)
      parar();
      break;
    }
  }
}

void parar() {
  digitalWrite(PIN1, LOW);
  digitalWrite(PIN2, LOW);
  digitalWrite(PIN3, LOW);
  digitalWrite(PIN4, LOW);
}