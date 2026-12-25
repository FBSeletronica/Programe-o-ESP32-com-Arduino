/*
 * Exemplo de painel de sensores no display TFT ST7789
 *
 * descrição: Mostra temperatura e umidade do DHT11 e uma barra com o nível do LDR
 * objetivo: Atualizar só o que muda, para a tela não piscar
 *
 * Bibliotecas: Adafruit ST7735 and ST7789 Library, Adafruit GFX Library e DHT sensor library
 *
 * Na LAB01, coloque os jumpers do TFT, do DHT11 e do LDR
 *
 * Autor: Fábio Souza
 */

#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <SPI.h>
#include <DHT.h>

// Pinos do display na Franzininho WiFi LAB01
#define TFT_SCL 36
#define TFT_SDA 35
#define TFT_RES 11
#define TFT_DC  10
#define TFT_CS  -1   // Este módulo não tem o pino CS

#define LDR     1    // Entrada analógica do LDR
#define DHTPIN  15   // Pino do DHT11

// Posição e tamanho da barra do LDR
#define BARRA_X 10
#define BARRA_Y 205
#define BARRA_L 220
#define BARRA_A 20

Adafruit_ST7789 tft = Adafruit_ST7789(&SPI, TFT_CS, TFT_DC, TFT_RES);
DHT dht(DHTPIN, DHT11);

unsigned long ultimoDHT = 0;
unsigned long ultimoLDR = 0;

void setup() {
  dht.begin();
  SPI.begin(TFT_SCL, -1, TFT_SDA, -1);
  tft.init(240, 240, SPI_MODE3);         // Módulo sem CS: use o modo 3 do SPI
  tft.fillScreen(ST77XX_BLACK);
  desenhaFundo();
}

void loop() {
  if (millis() - ultimoDHT >= 2000) {    // O DHT11 precisa de um intervalo entre leituras
    ultimoDHT = millis();
    mostraValor(45, dht.readTemperature(), "C", ST77XX_ORANGE);
    mostraValor(125, dht.readHumidity(), "%", ST77XX_CYAN);
  }
  if (millis() - ultimoLDR >= 100) {
    ultimoLDR = millis();
    mostraBarra(analogRead(LDR));
  }
}

// Parte fixa da tela: desenhada uma única vez
void desenhaFundo() {
  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(10, 20);
  tft.print("Temperatura");
  tft.setCursor(10, 100);
  tft.print("Umidade");
  tft.setCursor(10, 180);
  tft.print("Luz");
  tft.drawRect(BARRA_X - 1, BARRA_Y - 1, BARRA_L + 2, BARRA_A + 2, ST77XX_WHITE);
}

// Escreve o valor com cor de fundo: o texto novo apaga o antigo sem limpar a tela
void mostraValor(int y, float valor, const char *unidade, uint16_t cor) {
  char texto[10];
  if (isnan(valor)) {
    snprintf(texto, sizeof(texto), "--.- %s", unidade);
  } else {
    snprintf(texto, sizeof(texto), "%4.1f %s", valor, unidade);
  }
  tft.setTextSize(4);
  tft.setTextColor(cor, ST77XX_BLACK);   // Cor da letra e cor de fundo
  tft.setCursor(10, y);
  tft.print(texto);
}

// Redesenha só as duas partes da barra: cheia e vazia
void mostraBarra(int leitura) {
  int cheio = map(leitura, 0, 4095, 0, BARRA_L);
  tft.fillRect(BARRA_X, BARRA_Y, cheio, BARRA_A, ST77XX_YELLOW);
  tft.fillRect(BARRA_X + cheio, BARRA_Y, BARRA_L - cheio, BARRA_A, ST77XX_BLACK);
}
