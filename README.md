# CRANET-C6

Firmware experimental de diagnóstico de rede baseado em ESP32-C6, desenvolvido para o projeto PAP.

## Hardware alvo

- Waveshare ESP32-C6-DEV-KIT-N8-M (8 MB Flash, headers soldados)
- OLED 1,5" SSD1327 128×128 (I²C selecionado pelo resistor/jumper do módulo)
- microSD Funduino por SPI
- Ethernet W5500 por SPI
- Wi-Fi 6 integrado
- Bluetooth Low Energy integrado
- Teclado de membrana (modelo ainda por identificar)

## Arquitetura de ligações simultâneas

- OLED usa I²C (SDA 18 / SCL 19).
- microSD e W5500 partilham o mesmo bus SPI (SCK 6 / MISO 2 / MOSI 7), com CS independentes.
- W5500 CS 3, RESET 10 e INT 1 (INT reservado nesta versão).
- O SPI é inicializado uma vez e os dois CS ficam em HIGH antes de iniciar os módulos.

| Função | GPIO |
|---|---:|
| OLED SDA / SCL | 18 / 19 |
| SPI SCK / MISO / MOSI | 6 / 2 / 7 |
| microSD CS | 11 |
| W5500 CS / RESET / INT | 3 / 10 / 1 |

**Atenção:** o OLED tem de estar configurado em I²C através do resistor de seleção na placa. Se estiver em SPI, este firmware não o deteta na ligação atual.

## Software integrado

- Arranque e diagnóstico do ESP32-C6.
- Inicialização SSD1327 com deteção dos endereços I²C 0x3C e 0x3D.
- Inicialização do SPI partilhado e teste de leitura/escrita microSD.
- Registo de arranque e heartbeat em `/cranet_log.txt`.
- Inicialização W5500, estado de link, DHCP, IP, gateway, máscara e DNS.
- Teste de resolução DNS.
- Scan de redes Wi-Fi próximas (acionado pelo utilizador).
- Scan de dispositivos Bluetooth LE próximos (acionado pelo utilizador).
- Menu OLED: Dashboard, Ethernet, Wi-Fi, Bluetooth LE, Armazenamento e Sistema.
- Navegação de desenvolvimento pelo Monitor Série: teclas `1`–`6`, `n`, `p`, `w` e `b`.

## Pré-visualização do software

Abre [docs/preview.html](preview.html) para experimentar o menu e os ecrãs simulados num browser. Os valores de rede mostrados nessa página são fictícios e servem apenas para demonstrar a interface.

## Entradas ainda por finalizar

- O link de teclado enviado até agora apontava novamente para o OLED; falta o modelo/foto do teclado de membrana. Por isso, a navegação física ainda não tem GPIO atribuídos. O Monitor Série é apenas um backend temporário de desenvolvimento.
- Não existe divisor de tensão nem sensor de bateria no material identificado; a tensão/capacidade da bateria não pode ser medida pelo firmware nesta versão.
- Ping ICMP e testes de conectividade avançados ainda não estão implementados.

## Alimentação

O pack planeado é 2 × 18650 3200 mAh em paralelo (1S2P, 3,6–3,7 V nominal, 4,2 V máximo, 6400 mAh teóricos). O TP4056 com proteção é carregador 1S e pode carregar um pack 1S2P corretamente emparelhado, mas não tem power-path. O LM317 listado não serve como alimentação principal de 3,3 V para este pack; é necessário selecionar um buck-boost de 3,3 V adequado.

Ver [docs/HARDWARE_COMPATIBILITY.md](docs/HARDWARE_COMPATIBILITY.md) antes de ligares a bateria.

## Compilar

1. Instala Visual Studio Code e a extensão PlatformIO.
2. Abre a pasta do projeto.
3. Executa **PlatformIO: Build**.
4. Liga a placa e executa **PlatformIO: Upload**.
5. Abre o Monitor Série a 115200 baud.

Ambiente PlatformIO: `esp32-c6-devkitc-1`, framework Arduino.

## Estado de validação

O firmware e o preview estão no GitHub. A compilação automática está a ser executada pelo GitHub Actions. Ainda não há validação elétrica nem testes físicos na placa; os estados apresentados no preview não são leituras reais.

Este projeto é independente do repositório original `ashhim/cranet`.
