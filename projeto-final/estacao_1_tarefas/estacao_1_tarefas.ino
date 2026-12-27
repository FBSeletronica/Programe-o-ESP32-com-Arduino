/*
 * Projeto final - Estação IoT
 * Aula 1: arquitetura e tarefas
 *
 * descrição: Uma tarefa lê o DHT11 e o LDR. Outra mostra os valores no display OLED.
 *            As duas trocam dados por uma fila e dividem a Serial com um mutex.
 * objetivo: Organizar um projeto em tarefas independentes com o FreeRTOS
 *
 * Bibliotecas: DHT sensor library, Adafruit Unified Sensor, Adafruit SSD1306 e Adafruit GFX Library
 *
 * Na Franzininho WiFi LAB01, os jumpers DHT11, LDR, OLED_SDA e OLED_SCL precisam estar colocados
 *
 * Autor: Fábio Souza
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// ==== PINOS (Franzininho WiFi LAB01) ====
#define DHTPIN 15             // No ESP32 comum, pode ser o mesmo
#define LDR_PIN 1             // No ESP32 comum, use por exemplo o GPIO 34
// O OLED usa os pinos I2C padrão da placa: 8 e 9 na LAB01, 21 e 22 no ESP32 comum

// ==== CONFIGURAÇÕES ====
#define DHTTYPE DHT11
#define OLED_ENDERECO 0x3C
#define INTERVALO_LEITURA_MS 2500   // Abaixo de 2 s, a biblioteca do DHT repete a leitura anterior
#define TEMPO_SEM_DADOS_MS 8000     // Sem leitura nova por esse tempo, o display avisa

// Tudo o que uma leitura contém. É este pacote que viaja pela fila
struct Leitura {
  float temperatura;   // Em °C. NAN quando o DHT11 falha
  float umidade;       // Em %. NAN quando o DHT11 falha
  int luz;             // De 0 a 100 %
};

DHT dht(DHTPIN, DHTTYPE);
Adafruit_SSD1306 display(128, 64, &Wire, -1);

QueueHandle_t filaLeituras;      // Leva a leitura mais recente até o display
SemaphoreHandle_t mutexSerial;   // Uma tarefa por vez usa a Serial

void taskSensores(void *pvParameters);
void taskDisplay(void *pvParameters);

void setup() {
  Serial.begin(115200);
  dht.begin();
  analogReadResolution(12);      // Leitura de 0 a 4095 em qualquer ESP32
  Wire.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ENDERECO)) {
    erroFatal("Não foi possível iniciar o display");
  }

  // Fila de 1 posição: só interessa o valor mais recente
  filaLeituras = xQueueCreate(1, sizeof(Leitura));
  mutexSerial = xSemaphoreCreateMutex();
  if (filaLeituras == NULL || mutexSerial == NULL) {
    erroFatal("Não foi possível criar a fila ou o mutex");
  }

  // A leitura tem prioridade maior: o display pode esperar, o sensor não
  BaseType_t sensoresOk = xTaskCreate(taskSensores, "Sensores", 4096, NULL, 2, NULL);
  BaseType_t displayOk = xTaskCreate(taskDisplay, "Display", 4096, NULL, 1, NULL);
  if (sensoresOk != pdPASS || displayOk != pdPASS) {
    erroFatal("Não foi possível criar as tarefas");
  }
}

void loop() {
  vTaskDelete(NULL);             // Todo o trabalho está nas tarefas: o loop não é mais necessário
}

// Lê os sensores em intervalos fixos e coloca o resultado na fila
void taskSensores(void *pvParameters) {
  TickType_t ultimaExecucao = xTaskGetTickCount();

  while (1) {
    Leitura leitura;
    leitura.temperatura = dht.readTemperature();
    leitura.umidade = dht.readHumidity();
    leitura.luz = map(analogRead(LDR_PIN), 0, 4095, 0, 100);

    xQueueOverwrite(filaLeituras, &leitura);   // Troca o valor antigo pelo novo, sem esperar
    imprimeLeitura(leitura);

    vTaskDelayUntil(&ultimaExecucao, pdMS_TO_TICKS(INTERVALO_LEITURA_MS));
  }
}

// Dorme até chegar uma leitura nova e então atualiza a tela
void taskDisplay(void *pvParameters) {
  Leitura leitura;
  mostraMensagem("Iniciando...");
  imprime("Display pronto");

  while (1) {
    if (xQueueReceive(filaLeituras, &leitura, pdMS_TO_TICKS(TEMPO_SEM_DADOS_MS)) == pdTRUE) {
      mostraLeitura(leitura);
    } else {
      mostraMensagem("Sem leitura");
      imprime("Nenhuma leitura nova chegou ao display");
    }
  }
}

void mostraLeitura(const Leitura &leitura) {
  bool dhtOk = !isnan(leitura.temperatura) && !isnan(leitura.umidade);

  desenhaTitulo();

  display.setCursor(0, 18);
  display.print("Temp.");
  display.setCursor(86, 18);
  display.print("Umid.");

  display.setTextSize(2);
  display.setCursor(0, 29);
  if (dhtOk) {
    display.print(leitura.temperatura, 1);
    display.print((char)247);                // Símbolo de grau na fonte do display
    display.print("C");
    display.setCursor(86, 29);
    display.print((int)leitura.umidade);
    display.print("%");
  } else {
    display.print("--");
    display.setCursor(86, 29);
    display.print("--");
  }

  // Barra de luz
  display.setTextSize(1);
  display.setCursor(0, 53);
  display.print("Luz");
  display.drawRect(24, 52, 74, 10, SSD1306_WHITE);
  display.fillRect(26, 54, map(leitura.luz, 0, 100, 0, 70), 6, SSD1306_WHITE);
  display.setCursor(103, 53);
  display.print(leitura.luz);
  display.print("%");

  display.display();                         // Só aqui os dados vão para a tela
}

void mostraMensagem(const char *mensagem) {
  desenhaTitulo();
  display.setCursor(0, 32);
  display.print(mensagem);
  display.display();
}

void desenhaTitulo() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("Estacao IoT");              // A fonte do display não tem letras acentuadas
  display.drawFastHLine(0, 11, 128, SSD1306_WHITE);
}

void imprimeLeitura(const Leitura &leitura) {
  char linha[80];
  if (isnan(leitura.temperatura) || isnan(leitura.umidade)) {
    snprintf(linha, sizeof(linha), "Falha na leitura do DHT11 | Luz: %d %%", leitura.luz);
  } else {
    snprintf(linha, sizeof(linha), "Temperatura: %.1f °C | Umidade: %.0f %% | Luz: %d %%",
             leitura.temperatura, leitura.umidade, leitura.luz);
  }
  imprime(linha);
}

// Todas as tarefas imprimem por aqui: com o mutex, uma mensagem não entra no meio da outra
void imprime(const char *mensagem) {
  xSemaphoreTake(mutexSerial, portMAX_DELAY);
  Serial.println(mensagem);
  xSemaphoreGive(mutexSerial);
}

// Repete a mensagem para que ela apareça mesmo se o Monitor Serial for aberto depois
void erroFatal(const char *mensagem) {
  while (1) {
    Serial.println(mensagem);
    delay(2000);
  }
}
