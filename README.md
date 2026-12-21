# CRANET-C6

Firmware de diagnóstico de rede para a placa Waveshare ESP32-C6-DEV-KIT-N8-M, desenvolvido no âmbito do projeto PAP.

## Interface

O OLED SSD1327 de 128×128 apresenta uma interface monocromática simples, com seis ecrãs:

1. **Overview** — estado Ethernet, número de redes Wi-Fi, dispositivos BLE, microSD, uptime e RAM.
2. **Ethernet** — estado do link, DHCP, IP, gateway, máscara e DNS.
3. **Wi-Fi** — lista de redes detetadas, RSSI e indicação de rede aberta/protegida.
4. **Bluetooth LE** — lista de dispositivos anunciados e RSSI.
5. **Storage** — estado da microSD, capacidade, ficheiro de registo e estado de logging.
6. **System** — chip, uptime, memória livre, estado do sensor de bateria e interface de entrada.

A interface foi desenhada para o ecrã pequeno: tipografia legível, alinhamento consistente, informação curta e navegação previsível.

## Hardware alvo

- Waveshare ESP32-C6-DEV-KIT-N8-M (8 MB Flash, headers soldados)
- OLED 1,5" SSD1327 128×128 (I²C selecionado pelo resistor/jumper do módulo)
- microSD Funduino por SPI
- Ethernet W5500 por SPI
- Wi-Fi 6 integrado
- Bluetooth Low Energy integrado
- Teclado de membrana (modelo ainda por identificar)

## Pinout registado no firmware

| Função | GPIO |
|---|---:|
| OLED SDA / SCL | 18 / 19 |
| SPI SCK / MISO / MOSI | 6 / 2 / 7 |
| microSD CS | 11 |
| W5500 CS / RESET / INT | 3 / 10 / 1 |

O OLED usa I²C. A microSD e o W5500 partilham o mesmo bus SPI, com chip-selects independentes. O SPI é inicializado uma vez; os dois CS ficam em HIGH antes de iniciar os módulos. Wi-Fi e BLE usam os rádios integrados do ESP32-C6.

**Atenção:** confirmar o modo I²C do OLED e o pinout com os módulos reais antes de alimentar o conjunto. GPIO do ESP32-C6 são de 3,3 V; nunca aplicar 5 V nos sinais.

## Funcionalidades implementadas

- Arranque e diagnóstico básico da placa.
- Deteção do OLED SSD1327 nos endereços I²C 0x3C/0x3D.
- Inicialização do bus SPI partilhado.
- Montagem da microSD e teste de leitura/escrita.
- Registos em /cranet_log.txt e heartbeat a cada 60 segundos.
- Deteção do W5500, estado do link, DHCP, IP, gateway, máscara e DNS.
- Tentativa de DHCP automática quando o cabo Ethernet é ligado.
- Resolução DNS de example.com no arranque da interface Ethernet.
- Scan Wi-Fi manual, com SSID, RSSI e indicação de segurança.
- Scan BLE manual, com nome anunciado e RSSI.
- Interface OLED de seis ecrãs.

## Navegação temporária

Até o modelo do teclado físico ser confirmado, usa o Monitor Série a 115200 baud:

| Tecla | Ação |
|---|---|
| 1–6 | Abrir ecrã |
| n | Ecrã seguinte |
| p | Ecrã anterior |
| w | Scan Wi-Fi |
| b | Scan Bluetooth LE |
| r | Atualizar ecrã |

Os scans são iniciados manualmente; o firmware não tenta ligar-se a redes nem emparelhar dispositivos.

## Limitações conhecidas

- O teclado físico ainda não está integrado: falta a referência/fotografia correta e o pinout do módulo.
- A bateria não é monitorizada: falta um divisor de tensão para ADC. O TP4056 não fornece uma leitura de percentagem.
- Ping ICMP ainda não está implementado. O firmware mostra dados DHCP e executa uma consulta DNS; isso não deve ser confundido com um teste de ping.
- O firmware ainda precisa de validação elétrica e testes na placa com todos os módulos ligados em simultâneo.

## Alimentação

O pack planeado é 2 × 18650 3200 mAh em paralelo (1S2P, 3,6–3,7 V nominal, 4,2 V máximo, 6400 mAh teóricos). O TP4056 com proteção é um carregador 1S e pode carregar um pack 1S2P corretamente emparelhado, mas não tem power-path. O LM317 listado não é adequado como alimentação principal de 3,3 V para este pack; é necessário selecionar um buck-boost de 3,3 V adequado.

Lê docs/HARDWARE_COMPATIBILITY.md antes de ligares a bateria.

## Compilar e carregar

1. Instala Visual Studio Code e a extensão PlatformIO.
2. Abre a pasta do repositório.
3. Executa PlatformIO: Build.
4. Liga a placa e executa PlatformIO: Upload.
5. Abre o Monitor Série a 115200 baud.

Ambiente: esp32-c6-devkitc-1, framework Arduino.

## Pré-visualização web

Abre docs/preview.html para experimentar uma simulação da navegação num browser. Os valores apresentados nessa pré-visualização são fictícios e não são leituras do hardware.

## Validação

O código está integrado no repositório. A compilação automática é executada por GitHub Actions. A aprovação da compilação não substitui os testes físicos: ainda é necessário confirmar o OLED, o barramento SPI partilhado, o W5500, a microSD e a estabilidade da alimentação na placa real.
