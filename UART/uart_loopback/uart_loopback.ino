/*
 * Exemplo de UART - teste de loopback na UART1
 *
 * descrição: Envia um contador pela UART1 e confere se o mesmo valor volta
 * objetivo: Demonstrar o uso da Serial1 com pinos definidos no código
 *
 * Ligação na Franzininho WiFi LAB01:
 *  - Retire o jumper do buzzer (BZR), que usa o mesmo GPIO 17
 *  - No conector UART1, ligue U1TXD em U1RXD com um fio
 *
 * Autor: Fábio Souza
 */

#define UART1_TX 17       // U1TXD da LAB01. Em outra placa, use um GPIO livre
#define UART1_RX 18       // U1RXD da LAB01. Em outra placa, use um GPIO livre
#define BAUD_RATE 115200

int contador = 0;

void setup() {
  Serial.begin(115200);   // Monitor Serial
  Serial1.begin(BAUD_RATE, SERIAL_8N1, UART1_RX, UART1_TX);  // Atenção à ordem: RX e depois TX
  Serial1.setTimeout(100);                                   // Espera no máximo 100 ms pela resposta
}

void loop() {
  while (Serial1.available()) Serial1.read();       // Descarta sobras do teste anterior

  Serial1.println(contador);                        // Envia pela UART1
  String resposta = Serial1.readStringUntil('\n');  // Lê o que voltou
  resposta.trim();

  if (resposta == String(contador)) {
    Serial.println("OK: " + resposta);
  } else {
    Serial.println("Falha: verifique o fio entre TX e RX");
  }

  contador++;
  delay(1000);
}
