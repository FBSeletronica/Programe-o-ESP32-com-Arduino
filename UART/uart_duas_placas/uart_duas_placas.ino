/*
 * Exemplo de UART - comunicação entre duas placas
 *
 * descrição: O botão 1 de uma placa inverte o LED verde da outra
 * objetivo: Demonstrar a troca de mensagens entre dois ESP32 pela UART1
 *
 * Grave este mesmo código nas duas placas.
 *
 * Ligação entre duas Franzininho WiFi LAB01:
 *  - Retire o jumper do buzzer (BZR) das duas, que usa o mesmo GPIO 17
 *  - U1TXD de uma no U1RXD da outra, nos dois sentidos
 *  - GND com GND
 *
 * Autor: Fábio Souza
 */

#define LED_VERDE 13      // Pino do LED Verde
#define BOTAO_1 7         // Pino do Botão 1
#define UART1_TX 17       // U1TXD da LAB01. Em outra placa, use um GPIO livre
#define UART1_RX 18       // U1RXD da LAB01. Em outra placa, use um GPIO livre
#define BAUD_RATE 115200  // Precisa ser igual nas duas placas

const unsigned long debounceDelay = 50;

String linha = "";
int buttonState = HIGH;
int lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;

void setup() {
  Serial.begin(115200);
  Serial1.begin(BAUD_RATE, SERIAL_8N1, UART1_RX, UART1_TX);  // Atenção à ordem: RX e depois TX
  pinMode(LED_VERDE, OUTPUT);
  pinMode(BOTAO_1, INPUT_PULLUP);
}

void loop() {
  leBotao();
  recebeMensagem();
}

// Envia uma mensagem a cada vez que o botão é pressionado
void leBotao() {
  int reading = digitalRead(BOTAO_1);
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }
  if ((millis() - lastDebounceTime) > debounceDelay && reading != buttonState) {
    buttonState = reading;
    if (buttonState == LOW) {
      Serial1.println("LED");
      Serial.println("Enviado: LED");
    }
  }
  lastButtonState = reading;
}

// Junta os bytes recebidos até o fim da linha e trata a mensagem
void recebeMensagem() {
  while (Serial1.available()) {
    char c = Serial1.read();
    if (c == '\n') {
      linha.trim();
      Serial.println("Recebido: " + linha);
      if (linha == "LED") {
        digitalWrite(LED_VERDE, !digitalRead(LED_VERDE));
      }
      linha = "";
    } else if (linha.length() < 32) {
      linha += c;
    }
  }
}
