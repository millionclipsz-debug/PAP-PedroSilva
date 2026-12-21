# CRANET-C6

Firmware experimental de um toolkit de diagnóstico de rede baseado em ESP32-C6, inspirado na arquitetura modular do CRANET original e adaptado ao hardware deste projeto PAP.

## Hardware alvo

- ESP32-C6-DEV-KIT-N8-M
- OLED SSD1327 128x128 por I2C
- Módulo microSD por SPI
- Módulo Ethernet W5500 (integração numa fase seguinte)
- Botões/teclado físico (fase seguinte)

## Estado atual — bring-up 0.1.0

- Informação do chip e recursos por Serial
- Scanner I2C
- Inicialização experimental do OLED SSD1327
- Inicialização experimental do cartão microSD
- Heartbeat periódico com uptime e heap livre
- Configuração de hardware centralizada em `include/cranet_config.h`

**Ainda não foi compilado nem validado no hardware.** A API da biblioteca SSD1327 e a seleção do barramento SPI devem ser verificadas durante os primeiros testes.

## Segurança e pinout

Os GPIO definidos em `include/cranet_config.h` são apenas placeholders. Confirma o pinout exato da tua ESP32-C6-DEV-KIT-N8-M e a pinagem dos módulos antes de ligares qualquer componente. Não apliques 5 V aos GPIO do ESP32-C6.

O W5500 ainda não está integrado no firmware. A partilha do SPI com a microSD será implementada com chip-selects independentes e validação da compatibilidade das bibliotecas.

## Compilar

1. Instala o Visual Studio Code e a extensão PlatformIO.
2. Abre a pasta do projeto.
3. Liga a placa por USB.
4. Confirma/ajusta primeiro os GPIO em `include/cranet_config.h`.
5. Executa **PlatformIO: Build** e, após validação, **Upload**.
6. Abre o monitor série a 115200 baud.

Ambiente PlatformIO: `esp32-c6-devkitc-1`, framework Arduino.

## Estrutura

```text
include/   Configuração e interfaces dos módulos
src/       Implementações e ponto de entrada
platformio.ini
```

## Próximas fases

1. Validar compilação e arranque básico.
2. Confirmar OLED, I2C e microSD individualmente.
3. Integrar W5500 e testar link, DHCP, DNS e ping.
4. Implementar interface, navegação por botões e registo de diagnósticos.

Este projeto é independente do repositório original `ashhim/cranet`.
