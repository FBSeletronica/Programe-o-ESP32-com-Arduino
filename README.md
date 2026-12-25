# Programe o ESP32 com Arduino

Exemplos de código do curso [Domine o ESP32 com Arduino: Da Base aos Projetos Avançados](https://cursos.embarcados.com.br/cursos/franzininho-wifi-arduino-ide/), do Embarcados. Os códigos são abertos: você pode usar mesmo sem fazer o curso.

Vão de piscar um LED até Wi-Fi, MQTT, Bluetooth, FreeRTOS, baixo consumo e atualização de firmware pela rede.

## Como usar

1. Instale a [Arduino IDE](https://www.arduino.cc/en/software) e o pacote **esp32**, da Espressif, pelo Gerenciador de Placas. Use a versão 3.x. O passo a passo está em [Como programar o ESP32 na Arduino IDE](https://embarcados.com.br/como-programar-o-esp32-na-arduino-ide/).
2. Baixe este repositório em **Code > Download ZIP** ou clone:

   ```bash
   git clone https://github.com/FBSeletronica/Programe-o-ESP32-com-Arduino.git
   ```

3. Abra o arquivo `.ino` do exemplo na Arduino IDE.
4. Confira os pinos no início do código e ajuste para a sua placa.
5. Selecione a placa e a porta, grave e abra o Monitor Serial. A maioria dos exemplos usa 115200 bps.

Antes de gravar, preencha os seus dados:

- **Wi-Fi:** nome e senha da rede, no início do código. Nos exemplos de OTA, ficam no arquivo `credentials.h`.
- **OpenWeatherMap e ThingSpeak:** a chave de API da sua conta.
- **ESP-NOW:** em `esp-now-sender`, o endereço MAC da placa que recebe. Use `esp-now-get-mac-address` para descobrir.

Não publique suas senhas e chaves no GitHub.

## Placa e pinos

A maior parte dos exemplos usa os pinos da **Franzininho WiFi LAB01**, com ESP32-S2:

| Componente | GPIO |
| --- | --- |
| LED RGB (vermelho, verde, azul) | 14, 13, 12 |
| Botões 1 a 6 | 7, 6, 5, 4, 3, 2 |
| Buzzer | 17 |
| DHT11 | 15 |
| LDR | 1 |

Com outra placa ESP32, basta trocar os números. Alguns recursos dependem do chip:

| Exemplos | Funcionam em |
| --- | --- |
| Bluetooth clássico | ESP32 |
| BLE | ESP32, ESP32-S3, ESP32-C3 e outros com BLE. O ESP32-S2 não tem Bluetooth |
| USB (teclado, mouse, mídia, MSC) | ESP32-S2 e ESP32-S3 |
| DAC | ESP32 e ESP32-S2 |
| Tarefas em núcleos diferentes (`task_6`) | ESP32 e ESP32-S3 |

O exemplo `adc` lê o GPIO 1, onde fica o LDR da LAB01. No ESP32, troque `ADC_PIN` por uma entrada analógica, como o GPIO 32. O `dac` usa o GPIO 17 do ESP32-S2. No ESP32, use o GPIO 25.

## Exemplos

### Primeiros passos

| Exemplo | O que faz |
| --- | --- |
| [saida-digital](saida-digital) | Pisca um LED |
| [saida-digital-2](saida-digital-2) | Pisca três LEDs em sequência |
| [entrada-digital](entrada-digital) | Acende um LED com um botão |
| [entrada-digital-debounce](entrada-digital-debounce) | Lê um botão com debounce |
| [entrada-digital-debounce-teclas](entrada-digital-debounce-teclas) | Lê três botões com debounce |
| [interrupcao-gpio](interrupcao-gpio) | Conta pulsos com interrupção externa |
| [pwm-analogWrite](pwm-analogWrite) | Controla o brilho de um LED com `analogWrite` |
| [pwm-ledc](pwm-ledc) | Controla o brilho de um LED com o LEDC |
| [pwm-rgb-led](pwm-rgb-led) | Mistura cores em um LED RGB |
| [adc](adc) | Lê uma entrada analógica |
| [dac](dac) | Gera uma senoide |
| [touch](touch) | Detecta toque |

### Comunicação UART, I2C, SPI e I2S

| Exemplo | O que faz |
| --- | --- |
| [uart_comandos](UART/uart_comandos) | Controla o LED RGB por comandos no Monitor Serial |
| [uart_loopback](UART/uart_loopback) | Testa a UART1 com um fio entre TX e RX |
| [uart_duas_placas](UART/uart_duas_placas) | Comunicação entre duas placas pela UART1 |
| [i2c_scanner](I2C/i2c_scanner) | Procura dispositivos no barramento I2C |
| [LM75B](I2C/LM75B) | Lê o sensor de temperatura LM75B |
| [I2C master](I2C/master) e [slave](I2C/slave) | Comunicação I2C entre dois ESP32 |
| [find_spi_pins](SPI/find_spi_pins) | Mostra os pinos SPI padrão da placa |
| [SPI master](SPI/master) e [slave](SPI/slave) | SPI entre dois ESP32, sem biblioteca |
| [master_Spi_library](SPI/master_Spi_library) | Mestre SPI com a biblioteca `SPI.h` |
| [mic_i2s](I2S/mic_i2s) | Lê o microfone INMP441 |
| [mic_i2s_to_pc_serial](I2S/mic_i2s_to_pc_serial) | Envia o áudio ao PC pela serial, com script em Python |
| [mic_i2S_to_pc_wifi_udp_streaming](I2S/mic_i2S_to_pc_wifi_udp_streaming) | Envia o áudio ao PC por UDP, com script em Python |

### Sensores e display

| Exemplo | O que faz |
| --- | --- |
| [dht11](Sensores/dht11) | Lê temperatura e umidade |
| [dht11_sem_biblioteca](Sensores/dht11_sem_biblioteca) | Lê o DHT11 direto pelo protocolo |
| [ds18b20](Sensores/ds18b20) | Lê temperatura por 1-Wire |
| [bmp180](Sensores/bmp180) | Lê temperatura, pressão e altitude |
| [mpu6050](Sensores/mpu6050) | Lê acelerômetro e giroscópio |
| [oled](displays/oled) | Usa um display OLED SSD1306 de 128x64 |

### FreeRTOS

| Exemplo | O que faz |
| --- | --- |
| [task_1](FreeRTOS/task_1) | Cria tarefas |
| [task_2](FreeRTOS/task_2) | Deleta uma tarefa |
| [task_3](FreeRTOS/task_3) | Suspende e retoma uma tarefa |
| [task_4](FreeRTOS/task_4) | Passa parâmetros para a tarefa |
| [task_5](FreeRTOS/task_5) | Mede o uso de pilha (*high water mark*) |
| [task_6](FreeRTOS/task_6) | Executa tarefas em núcleos diferentes |
| [queue_1](FreeRTOS/queue_1) | Troca dados entre duas tarefas com uma fila |
| [queue_2](FreeRTOS/queue_2) | Envia para a fila a partir de uma interrupção |
| [queue_3](FreeRTOS/queue_3) | Lê a fila com e sem remover a mensagem |
| [queue_4](FreeRTOS/queue_4) | Controla um LED com um botão usando fila |
| [semaforo_1](FreeRTOS/semaforo_1) | Semáforo binário |
| [semaforo_2](FreeRTOS/semaforo_2) | Semáforo binário em uma interrupção |
| [semaforo_3](FreeRTOS/semaforo_3) | Semáforo contador em uma interrupção |
| [semaforo_4](FreeRTOS/semaforo_4) | Mutex e inversão de prioridade |
| [software_timer](FreeRTOS/software_timer) | Timers por software |
| [grupo_eventos](FreeRTOS/grupo_eventos) | Grupos de eventos |
| [task_notifications](FreeRTOS/task_notifications) | Notificações entre tarefas |

### Wi-Fi, HTTP e MQTT

| Exemplo | O que faz |
| --- | --- |
| [WiFi_scan](WiFi/WiFi_scan) | Lista as redes disponíveis |
| [WiFi_connect_desconnect](WiFi/WiFi_connect_desconnect) | Conecta e desconecta de uma rede |
| [WiFi_reconnect_events](WiFi/WiFi_reconnect_events) | Reconecta usando eventos |
| [WiFi_web_server](WiFi/WiFi_web_server) | Servidor web na rede local |
| [WiFi_web_server_AP](WiFi/WiFi_web_server_AP) | Servidor web com o ESP32 como ponto de acesso |
| [WiFi_WebSocket](WiFi/WiFi_WebSocket) | Página que controla LED e mostra botão e LDR em tempo real |
| [WiFi_HTTP](WiFi/WiFi_HTTP) | Consulta a previsão do tempo no OpenWeatherMap |
| [WiFi_HTTP_GET](WiFi/WiFi_HTTP_GET) e [WiFi_HTTP_POST](WiFi/WiFi_HTTP_POST) | Enviam dados para o ThingSpeak |
| [WiFi_MQTT_publisher](WiFi/WiFi_MQTT_publisher) | Publica leituras do DHT11 |
| [WiFi_MQTT_publisher_subscriber](WiFi/WiFi_MQTT_publisher_subscriber) | Publica leituras e controla LEDs por MQTT |

### ESP-NOW

| Exemplo | O que faz |
| --- | --- |
| [esp-now-get-mac-address](ESP-NOW/esp-now-get-mac-address) | Mostra o endereço MAC da placa |
| [esp-now-sender](ESP-NOW/esp-now-sender) e [esp-now-receiver](ESP-NOW/esp-now-receiver) | Um botão em uma placa controla o LED da outra |

Para projetos maiores com ESP-NOW, veja a biblioteca [ESPNowProtocol](https://github.com/FBSeletronica/ESPNowProtocol).

### Bluetooth

| Exemplo | O que faz |
| --- | --- |
| [bluetooth_serial](bluetooth/bluetooth_serial) | Controla um LED por Bluetooth clássico |
| [BLE1](bluetooth/BLE1) | Servidor BLE com serviços padrão e personalizado |
| [BLE2](bluetooth/BLE2) | Servidor BLE com leitura, escrita e controle de LED |
| [BLE3](bluetooth/BLE3) | Serial (UART) por BLE |
| [BLE4](bluetooth/BLE4) | Página web que lê o DHT11 e controla um LED por BLE |

### USB

| Exemplo | O que faz |
| --- | --- |
| [USB_HID](USB/USB_HID) | ESP32 como teclado |
| [USB_Mouse](USB/USB_Mouse) | ESP32 como mouse |
| [USB_ConsumerControl](USB/USB_ConsumerControl) | Controla volume e reprodução de mídia no PC |
| [USB_msc_firmware](USB/USB_msc_firmware) | Atualiza o firmware como se fosse um pendrive |

### Memória, OTA e baixo consumo

| Exemplo | O que faz |
| --- | --- |
| [preferences_gpio](preferences_gpio) | Guarda o estado de um LED na flash |
| [LittleFS](LittleFS) | Grava e lê arquivos na flash |
| [ota_web_updater](OTA/ota_web_updater) | Atualiza o firmware pelo navegador |
| [ota_github](OTA/ota_github) | Atualiza o firmware a partir do GitHub, por HTTPS |
| [light_sleep](Low-power/light_sleep) | Light sleep, acorda por timer |
| [light_sleep_gpio](Low-power/light_sleep_gpio), [touch](Low-power/light_sleep_touch) e [uart](Low-power/light_sleep_uart) | Light sleep, acorda por GPIO, toque ou serial |
| [deep_sleep_timer](Low-power/deep_sleep_timer) | Deep sleep, acorda por timer |
| [deep_sleep_ext0](Low-power/deep_sleep_ext0) e [ext1](Low-power/deep_sleep_ext1) | Deep sleep, acorda por um ou mais GPIOs |
| [deep_sleep_touch](Low-power/deep_sleep_touch) | Deep sleep, acorda por toque |

## Bibliotecas

Instale pelo Gerenciador de Bibliotecas apenas as do exemplo que você for usar. As outras já vêm com o pacote do ESP32.

| Biblioteca | Usada em |
| --- | --- |
| DHT sensor library (Adafruit) | DHT11, MQTT, OTA, BLE4 |
| PubSubClient | MQTT |
| Arduino_JSON | WiFi_HTTP |
| ESP Async WebServer e Async TCP | WiFi_WebSocket |
| OneWire e DallasTemperature | ds18b20 |
| Adafruit BMP085 Library | bmp180 |
| Adafruit MPU6050 e Adafruit Unified Sensor | mpu6050 |
| Adafruit SSD1306 e Adafruit GFX | oled |

## Quer aprender passo a passo?

As aulas em vídeo, com a explicação de cada assunto, estão no curso [Domine o ESP32 com Arduino](https://cursos.embarcados.com.br/cursos/franzininho-wifi-arduino-ide/).

Achou um erro ou ficou com dúvida em um exemplo? [Abra uma issue](https://github.com/FBSeletronica/Programe-o-ESP32-com-Arduino/issues) e diga a placa, a versão do pacote esp32 e a mensagem de erro.

## Licença

Código sob a [licença MIT](LICENSE). Autor: [Fábio Souza](https://github.com/FBSeletronica).
