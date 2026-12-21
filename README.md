# CRANET-C6

Firmware experimental de um toolkit de diagnóstico de rede baseado em ESP32-C6, inspirado na arquitetura modular do CRANET original e adaptado ao hardware deste projeto PAP.

## Hardware alvo

- Waveshare ESP32-C6-DEV-KIT-N8-M (8 MB Flash, headers soldados)
- OLED SSD1327 128x128 por I2C
- Módulo microSD por SPI
- Módulo Ethernet W5500 (integração numa fase seguinte)
- Botões/teclado físico (fase seguinte)

## Alimentação e compatibilidade de hardware

A configuração de bateria planeada é 2 × 18650 de 3200 mAh em paralelo (1S2P: 3,6–3,7 V nominal, 4,2 V máximo, 6400 mAh teóricos). O TP4056 USB-C com proteção é compatível em princípio com um pack 1S2P corretamente emparelhado; o módulo carrega até 1 A no total e não oferece power-path para alimentar o dispositivo durante a carga. O LM317 listado inicialmente não é adequado para gerar 3,3 V a partir deste pack: é um regulador linear e não tem margem de entrada suficiente ao longo da descarga. É necessário selecionar um buck-boost 3,3 V com corrente adequada antes de alimentar a placa.

Ver [docs/HARDWARE_COMPATIBILITY.md](docs/HARDWARE_COMPATIBILITY.md) para condições, limitações, segurança e tarefas por validar.

## Estado atual — bring-up 0.2.0

- Informação do chip e recursos por Serial
- Scanner I2C
- Inicialização experimental do OLED SSD1327
- Teste de escrita e leitura do cartão microSD
- Heartbeat periódico com uptime e heap livre
- Compilação automática no GitHub Actions (PlatformIO)

**A compilação remota ainda tem de terminar com sucesso e o hardware ainda não foi testado fisicamente.** O OLED e a SD só podem ser considerados validados depois dos testes na placa.

## Pinout atual

O modelo N8-M é compatível em pinout com o ESP32-C6-DevKitC-1, conforme a documentação oficial Waveshare.

| Função | GPIO ESP32-C6 | Ligação |
|---|---:|---|
| OLED SDA | 18 | SDA |
| OLED SCL | 19 | SCL |
| SPI SCK | 6 | SCK/CLK da SD e W5500 |
| SPI MISO | 2 | MISO da SD e W5500 |
| SPI MOSI | 7 | MOSI da SD e W5500 |
| microSD CS | 11 | CS/SS da SD |
| W5500 CS | 3 | SCS/CS do W5500 |
| W5500 INT | 1 | INT do W5500 |
| W5500 RESET | 10 | RST do W5500 |

O SPI será partilhado com chip-selects separados. A integração do W5500 ainda não está ativa no firmware.

**Atenção:** confirma as etiquetas dos pinos no teu módulo antes de ligares. Alimenta os módulos com a tensão especificada pelo fabricante; os GPIO do ESP32-C6 são de 3,3 V e não toleram 5 V. Não ligar/desligar módulos com o circuito alimentado.

## Testes implementados

1. **I2C/OLED:** scanner I2C e inicialização do SSD1327 no endereço configurado (0x3D). O endereço real deve aparecer no monitor série.
2. **microSD:** montagem do cartão, criação de um ficheiro temporário, escrita, leitura, comparação e remoção do ficheiro.
3. **Heartbeat:** uptime e heap livre a cada 5 segundos.

O cartão deve estar formatado em FAT16/FAT32. Se o scanner detetar o OLED em 0x3C, alterar `OLED_I2C_ADDRESS` em `include/cranet_config.h`.

## Compilar localmente

1. Instala o Visual Studio Code e a extensão PlatformIO.
2. Abre a pasta do projeto.
3. Executa **PlatformIO: Build**.
4. Liga a placa e executa **PlatformIO: Upload**.
5. Abre o monitor série a 115200 baud.

Ambiente PlatformIO: `esp32-c6-devkitc-1`, framework Arduino.

## Compilação contínua

Cada push para `main` e cada Pull Request executa `pio run -e esp32-c6-devkitc-1` no GitHub Actions.

## Próximas fases

1. Validar o OLED e a microSD fisicamente.
2. Integrar W5500 e testar link, DHCP, DNS e ping.
3. Implementar interface, navegação por botões e registo de diagnósticos.

Este projeto é independente do repositório original `ashhim/cranet`.
