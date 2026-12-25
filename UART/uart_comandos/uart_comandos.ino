/*
 * Exemplo de UART - comandos pelo Monitor Serial
 *
 * descrição: Recebe comandos de texto e controla o LED RGB
 * Comandos: vermelho, verde, azul, apaga, status
 * objetivo: Demonstrar como receber e tratar uma linha sem travar o loop
 *
 * No Monitor Serial, use 115200 bps e final de linha "Nova linha"
 *
 * Autor: Fábio Souza
 */

#define LED_VERMELHO 14   // Pino do LED Vermelho
#define LED_VERDE 13      // Pino do LED Verde
#define LED_AZUL 12       // Pino do LED Azul

String linha = "";        // Guarda os caracteres até chegar o fim da linha

void setup() {
  Serial.begin(115200);
  pinMode(LED_VERMELHO, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AZUL, OUTPUT);
}

void loop() {
  while (Serial.available()) {        // Há bytes no buffer de recepção?
    char c = Serial.read();           // Lê um byte por vez
    if (c == '\n') {                  // Fim da linha: o comando está completo
      trataComando(linha);
      linha = "";
    } else if (linha.length() < 32) { // Limita o tamanho para proteger a memória
      linha += c;
    }
  }
  // O loop continua livre para outras tarefas
}

void trataComando(String cmd) {
  cmd.trim();                         // Remove espaços e o '\r'
  cmd.toLowerCase();

  if (cmd == "vermelho") {
    digitalWrite(LED_VERMELHO, HIGH);
  } else if (cmd == "verde") {
    digitalWrite(LED_VERDE, HIGH);
  } else if (cmd == "azul") {
    digitalWrite(LED_AZUL, HIGH);
  } else if (cmd == "apaga") {
    digitalWrite(LED_VERMELHO, LOW);
    digitalWrite(LED_VERDE, LOW);
    digitalWrite(LED_AZUL, LOW);
  } else if (cmd == "status") {
    Serial.printf("R:%d G:%d B:%d\n", digitalRead(LED_VERMELHO), digitalRead(LED_VERDE), digitalRead(LED_AZUL));
    return;
  } else {
    Serial.println("Comando invalido: " + cmd);
    return;
  }
  Serial.println("OK: " + cmd);
}
