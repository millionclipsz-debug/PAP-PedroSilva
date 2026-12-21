# Compatibilidade elétrica e alimentação — CRANET-C6

**Estado:** projeto elétrico preliminar; ainda não validado em bancada.  
**Objetivo:** registar o que é compatível, o que não é e o que falta confirmar antes de ligar as baterias.

## 1. Configuração de bateria escolhida

O projeto passa a considerar duas células 18650 de 3200 mAh em paralelo:

- Configuração: **1S2P** (uma célula em tensão, duas em paralelo).
- Tensão nominal do conjunto: aproximadamente **3,6–3,7 V**.
- Tensão máxima de carga: **4,2 V**.
- Capacidade nominal teórica: **6400 mAh (6,4 Ah)**, se ambas as células forem realmente 3200 mAh e estiverem em bom estado.
- A ligação em paralelo duplica a capacidade/corrente disponível; **não duplica a tensão**.

As duas células têm de ser do mesmo modelo/química/capacidade, estar em estado semelhante e ter tensões praticamente iguais antes de serem ligadas em paralelo. Não unir células com diferença de tensão significativa: pode ocorrer uma corrente de equalização muito elevada. Não soldar diretamente nas células sem equipamento e técnica adequados; usar suportes/contactos apropriados e proteção contra curto-circuito.

**Ainda falta identificar a marca/modelo exato das células e confirmar se são protegidas individualmente.** Não assumir que a inscrição “3200 mAh” garante a capacidade real.

## 2. TP4056 USB-C com proteção — compatível com 1S2P, com condições

Componente previsto: Bot'n Roll BAT02060  
https://www.botnroll.com/pt/li-po-1s/4662-m-dulo-de-carregamento-de-baterias-com-prote-o-de-carga-tp4056-usb-c.html

O TP4056 é um carregador linear para **uma célula Li-ion em tensão (1S)**, com terminação a 4,2 V. Como as duas 18650 estarão permanentemente em paralelo, eletricamente formam um pack 1S2P e podem ser carregadas por um carregador 1S, desde que as células sejam compatíveis e estejam corretamente emparelhadas.

Condições e limites:
- A corrente indicada para o módulo é até 1 A no total; não são 1 A por célula. Com células equilibradas, a corrente divide-se aproximadamente entre as duas.
- A carga de 6,4 Ah a 1 A demorará várias horas; o tempo real aumenta devido à fase de tensão constante.
- Confirmar que o módulo comprado é realmente a versão **com proteção** e identificar os terminais B+/B− e OUT+/OUT−. Ligar o pack aos terminais da bateria e o circuito ao lado de saída protegido, de acordo com a serigrafia/documentação do módulo.
- A proteção integrada do módulo deve ser dimensionada para a corrente máxima do sistema. O valor anunciado de proteção não substitui a verificação do consumo de pico.
- **O TP4056 não tem gestão de power-path/load-sharing.** Não assumir que é possível alimentar o CRANET e carregar a bateria em simultâneo ligando a carga diretamente à saída. Para funcionamento enquanto carrega, será necessário um circuito próprio de power-path; na primeira versão, manter o CRANET desligado durante a carga.
- Não ligar duas placas TP4056 com proteção em paralelo para carregar o mesmo pack.
- Não combinar células com proteções individuais diferentes sem validar o comportamento do pack. Preferir um pack coerente com uma única proteção 1S adequada.

## 3. LM317 1,5 A — não compatível como regulador principal

Componente previsto: Bot'n Roll FAL08083  
https://www.botnroll.com/pt/step-down/6003-m-dulo-conversor-dc-dc-step-down-lm317-1-5a.html

Apesar de a página o chamar “step-down”, o LM317 é um **regulador linear ajustável**, não um conversor buck comutado. O módulo anuncia entrada mínima de 4,2 V. O pack 1S2P só chega a 4,2 V quando está totalmente carregado e desce durante a descarga. Além disso, o LM317 precisa de margem entre entrada e saída para regular.

Conclusão: **não usar este módulo para obter 3,3 V a partir do pack 1S2P**. O problema não é apenas o calor; é também a falta de margem de tensão ao longo da descarga.

Referência técnica: Texas Instruments, LM317 — https://www.ti.com/product/LM317

## 4. Conversor necessário para o ESP32-C6 e periféricos

Para a alimentação principal, procurar um conversor **buck-boost (step-up/step-down) de 3,3 V**, com:
- Entrada que cubra aproximadamente 2,8–4,2 V (confirmar também o limite de descarga definido para as células/proteção).
- Saída regulada de 3,3 V.
- Pelo menos 1 A contínuo real; preferível margem de pico de 1,5 A ou superior.
- Proteção térmica e contra sobrecorrente, e documentação do fabricante.

A exigência de corrente é importante: a Espressif recomenda uma alimentação de 3,3 V com capacidade não inferior a 500 mA para o ESP32-C6. O Wi-Fi pode ter picos de corrente elevados; o W5500, microSD e OLED acrescentam consumo. Dimensionar apenas pela corrente média não é suficiente.

Referências:
- ESP32-C6 Hardware Design Guidelines: https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32c6/schematic-checklist.html
- ESP32-C6 datasheet: https://www.espressif.com/sites/default/files/documentation/esp32-c6_datasheet_en.pdf

**Não foi ainda selecionado um módulo buck-boost específico.** Não ligar o pack diretamente ao pino 3V3 ou 5V da placa. Antes de escolher o ponto de entrada, confirmar o esquema/manual exato da Waveshare ESP32-C6-DEV-KIT-N8-M. A saída de 3,3 V do conversor deve alimentar apenas o rail/pino de 3V3 quando o fabricante da placa permitir explicitamente essa alimentação externa.

## 5. Restantes módulos

| Módulo | Estado | Notas |
|---|---|---|
| ESP32-C6 Waveshare N8-M | Compatível com o projeto, alimentação por confirmar | GPIO a 3,3 V. Confirmar o método de alimentação externa no manual da placa. |
| W5500 SPI (Bot'n Roll COM02058) | Compatível por interface, alimentação a validar | SPI 3,3 V; alimentar a 3,3 V estáveis. Reservar margem de corrente para Ethernet. |
| OLED 1,5" SSD1327 | Compatível se configurado em I2C | Confirmar resistor/jumper de seleção da interface e endereço I2C (0x3C/0x3D). |
| microSD Funduino | Compatível com lógica/alimentação de 3,3 V | A placa indicada não tem regulador; não aplicar 5 V nos sinais. |
| Teclado tátil | Por identificar | O URL enviado anteriormente era o mesmo do OLED; falta a referência correta. |

## 6. Pinout que está atualmente no firmware

O pinout abaixo é o que está registado em `include/cranet_config.h`; é uma proposta de firmware e ainda precisa de confirmação com a placa e os módulos reais.

| Função | GPIO |
|---|---:|
| OLED SDA | 18 |
| OLED SCL | 19 |
| SPI SCK | 6 |
| SPI MISO | 2 |
| SPI MOSI | 7 |
| microSD CS | 11 |
| W5500 CS | 3 |
| W5500 INT | 1 |
| W5500 RESET | 10 |

O W5500 e a microSD partilham o bus SPI com chip-selects separados. Confirmar também que os drivers usam o mesmo objeto SPI e que os dois CS ficam em HIGH quando o periférico não está selecionado.

## 7. Próximas verificações obrigatórias

1. Obter marca/modelo e estado das duas células 18650; medir cada célula individualmente antes da ligação em paralelo.
2. Confirmar no módulo TP4056 a presença e referência da proteção e identificar corretamente B+/B− e OUT+/OUT−.
3. Selecionar um buck-boost 3,3 V com capacidade de corrente documentada.
4. Confirmar o método de alimentação externa permitido pela Waveshare N8-M.
5. Confirmar o teclado correto e a interface física do OLED.
6. Só depois fechar o esquema elétrico, fazer teste de tensão sem ESP32, testar sob carga e integrar a gestão de bateria no firmware.

## Integração simultânea e software

O firmware inicializa o OLED em I2C e partilha um único bus SPI entre microSD e W5500, usando CS independentes. Wi-Fi e Bluetooth LE são rádios integrados no ESP32-C6 e têm módulos de scan no firmware. A navegação atual usa Monitor Série como fallback até o teclado físico ser identificado.

A página [docs/preview.html](preview.html) é uma demonstração de interface; os valores nela apresentados são fictícios.

A monitorização da bateria não está implementada: falta um divisor de tensão ligado a uma entrada ADC. O TP4056 não fornece uma medição de percentagem de bateria.

## Estado de validação

- [x] Arquitetura de bateria definida como 1S2P.
- [x] TP4056 identificado como carregador 1S; compatível em princípio com pack 1S2P.
- [x] LM317 excluído da alimentação principal 1S2P.
- [ ] Modelo/proteção das células confirmado.
- [ ] Buck-boost 3,3 V selecionado e testado.
- [ ] Alimentação externa da placa Waveshare confirmada.
- [ ] Testes físicos de autonomia, picos e temperatura concluídos.

**Nenhum teste elétrico ou físico é considerado concluído nesta fase.**
