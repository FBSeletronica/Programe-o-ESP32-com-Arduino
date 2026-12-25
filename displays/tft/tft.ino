/*
 * Exemplo para o display TFT ST7789 (IPS 240x240)
 *
 * descrição: Mostra textos, formas e cores no display TFT da Franzininho WiFi LAB01
 * objetivo: Demonstrar a inicialização e os comandos básicos de desenho
 *
 * Bibliotecas: Adafruit ST7735 and ST7789 Library e Adafruit GFX Library
 *
 * Na LAB01, os jumpers TFT_SCL, TFT_SDA, TFT_RES, TFT_DC e TFT_BKL precisam estar colocados
 *
 * Autor: Fábio Souza
 */

#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <SPI.h>

// Pinos do display na Franzininho WiFi LAB01
#define TFT_SCL 36   // Clock do SPI
#define TFT_SDA 35   // Dados do SPI (MOSI)
#define TFT_RES 11   // Reset do display
#define TFT_DC  10   // Seleciona comando ou dado
#define TFT_CS  -1   // Este módulo não tem o pino CS

#define LARGURA 240
#define ALTURA  240

Adafruit_ST7789 tft = Adafruit_ST7789(&SPI, TFT_CS, TFT_DC, TFT_RES);

void setup() {
  SPI.begin(TFT_SCL, -1, TFT_SDA, -1);   // SCK, MISO, MOSI, SS. O display só recebe dados
  tft.init(LARGURA, ALTURA, SPI_MODE3);  // Módulo sem CS: use o modo 3 do SPI
  tft.setRotation(0);                    // 0 a 3: gira a imagem em passos de 90 graus
}

void loop() {
  mostraTextos();
  delay(3000);
  mostraFormas();
  delay(3000);
  mostraCores();
  delay(3000);
}

void mostraTextos() {
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(3);                    // Tamanho 1 = 6x8 pixels por caractere
  tft.setCursor(10, 20);                 // Coluna (x) e linha (y), a partir do canto superior esquerdo
  tft.println("Franzininho");
  tft.setTextColor(ST77XX_YELLOW);
  tft.setTextSize(2);
  tft.setCursor(10, 70);
  tft.println("WiFi LAB01");
  tft.setCursor(10, 110);
  tft.setTextColor(ST77XX_CYAN);
  tft.printf("%d x %d pixels", tft.width(), tft.height());
}

void mostraFormas() {
  tft.fillScreen(ST77XX_BLACK);
  tft.drawRect(10, 10, 100, 70, ST77XX_GREEN);            // Só o contorno
  tft.fillRect(130, 10, 100, 70, ST77XX_GREEN);           // Preenchido
  tft.drawCircle(60, 150, 40, ST77XX_MAGENTA);
  tft.fillCircle(180, 150, 40, ST77XX_MAGENTA);
  tft.drawLine(10, 220, 230, 220, ST77XX_WHITE);
}

void mostraCores() {
  const uint16_t cores[] = {ST77XX_RED, ST77XX_GREEN, ST77XX_BLUE, ST77XX_YELLOW, ST77XX_CYAN, tft.color565(255, 128, 0)};
  const int total = sizeof(cores) / sizeof(cores[0]);
  const int faixa = ALTURA / total;
  for (int i = 0; i < total; i++) {
    tft.fillRect(0, i * faixa, LARGURA, faixa, cores[i]);
  }
}
