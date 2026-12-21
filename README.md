# CRANET-C6

Firmware experimental de um toolkit de diagnóstico de rede baseado em ESP32-C6, inspirado na arquitetura modular do CRANET original e adaptado ao hardware deste projeto PAP.

## Hardware alvo

- Waveshare ESP32-C6-DEV-KIT-N8-M (8 MB Flash, headers soldados)
- OLED SSD1327 128x128 por I2C
- Módulo microSD por SPI
- Módulo Ethernet W5500 por SPI
- Teclado/botões físicos (por identificar)

## Alimentação e compatibilidade

A bateria planeada é 2 × 18650 de 3200 mAh em paralelo (1S2P, 3,6–3,7 V nominal, 4,2 V máximo, 6400 mAh teóricos). O TP4056 com proteção é compatível em princípio com um pack 1S2P corretamente emparelhado, mas carrega até 1 A no total e não tem power-path. O LM317 listado não é adequado para gerar 3,3 V ao longo da descarga; falta selecionar um buck-boost 3,3 V adequado.

Ver [docs/HARDWARE_COMPATIBILITY.md](docs/HARDWARE_COMPATIBILITY.md) antes de ligares a bateria.

## Estado atual

- Diagnóstico do chip e recursos por Serial
- Scanner I2C
- Inicialização experimental do OLED SSD1327
- Teste de escrita/leitura da microSD
- Integração inicial W5500: deteção do controlador, estado do link, DHCP, IP/gateway/máscara/DNS e teste de resolução DNS
- Tentativa automática de DHCP quando o cabo é ligado depois do arranque
- Heartbeat periódico com uptime e heap livre
- GitHub Actions / PlatformIO configurado para compilar em cada push e Pull Request

**Importante:** o código foi enviado para o GitHub, mas ainda não existe confirmação de compilação bem-sucedida nem teste físico. A função ping ICMP ainda não está implementada.

## Pinout atual

| Função | GPIO ESP32-C6 |
|---|---:|
| OLED SDA | 18 |
| OLED SCL | 19 |
| SPI SCK | 6 |
| SPI MISO | 2 |
| SPI MOSI | 7 |
| microSD CS | 11 |
| W5500 CS | 3 |
| W5500 INT | 1 (reservado) |
| W5500 RESET | 10 |

W5500 e microSD partilham o bus SPI com chip-selects separados. Confirmar as etiquetas dos pinos e a revisão exata da placa antes de ligar. Os GPIO do ESP32-C6 são de 3,3 V e não toleram 5 V.

## Testes implementados

1. **I2C/OLED:** scanner I2C e inicialização SSD1327 no endereço configurado (0x3D; confirmar se o scanner deteta 0x3C).
2. **microSD:** montagem FAT16/FAT32, criação, escrita, leitura, comparação e remoção de ficheiro temporário.
3. **W5500:** deteção do controlador, leitura do link, DHCP, impressão dos parâmetros de rede e consulta DNS de example.com.
4. **Heartbeat:** uptime e heap livre a cada 5 segundos.

Os testes só ficam validados depois de executados na placa real com o cabo Ethernet e cartão inseridos.

## Compilar localmente

1. Instala Visual Studio Code e a extensão PlatformIO.
2. Abre a pasta do projeto.
3. Executa **PlatformIO: Build**.
4. Liga a placa e executa **PlatformIO: Upload**.
5. Abre o monitor série a 115200 baud.

Ambiente PlatformIO: `esp32-c6-devkitc-1`, framework Arduino.

## Próximas fases

1. Confirmar compilação automática e corrigir eventuais erros.
2. Testar OLED, microSD e W5500 fisicamente.
3. Implementar ping ICMP e testes de conectividade.
4. Identificar o teclado correto e implementar navegação de menus.
5. Criar ecrãs de diagnóstico e registo dos resultados na microSD.

Este projeto é independente do repositório original `ashhim/cranet`.
