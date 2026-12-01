# Conferência mecânica da revisão 2.4 caseira

## DevKit de referência

ESP32 DevKit V1 de **30 pinos**, padrão DOIT, com módulo ESP-WROOM-32 e conector **Micro-USB tipo B** centralizado no lado curto oposto à antena. A interface usa dois soquetes fêmea PTH verticais de 1 × 15 pinos. O desenho de referência especifica **25,40 mm entre os eixos das fileiras**, passo longitudinal de **2,54 mm** e **35,56 mm** entre o primeiro e o último centro de cada fileira. O corpo de referência mede **28,30 × 51,50 mm**. Esses valores foram verificados em CAD e são corroborados por uma medição publicada de uma amostra com 25,40 mm entre fileiras e corpo de 28,33 × 51,45 mm. [Footprint de referência](https://raw.githubusercontent.com/syauqibilfaqih/ESP32-DevKit-V1-DOIT/main/ESP32_Footprints.pretty/ESP32_30pin.kicad_mod) · [Medição publicada, figura 47](https://www.theseus.fi/bitstream/10024/861214/2/Do_Ngoc.pdf)

No CAD de referência, a borda da antena fica a 7,86 mm do primeiro par de pinos e a borda do lado USB, a 8,08 mm do último par. A boca do conector fica a cerca de 9,09 mm do último par, próxima ao eixo entre os soquetes. Outro CAD do padrão DOIT posiciona as bordas a 6,04 mm e 9,90 mm, respectivamente. O desenho 1:1 usa a primeira geometria como referência. No gabinete, preveja acesso em linha reta para a carcaça do plugue e espaço para a curvatura do cabo. [CAD de referência](https://raw.githubusercontent.com/syauqibilfaqih/ESP32-DevKit-V1-DOIT/main/ESP32_Footprints.pretty/ESP32_30pin.kicad_mod) · [Segundo CAD](https://raw.githubusercontent.com/tyme2tb/doit-esp32-devkit-v1/main/kicad/Footprints/esp32_devkit_v1_doit.kicad_mod)

A especificação mecânica de compra é a distância entre as fileiras de **25,40 mm**, além da pinagem da tabela. A denominação comercial “DevKit V1 30 pinos” abrange variantes com outras medidas. Há, por exemplo, um shield vendido para DevKit de 30 pinos que especifica 25,8 mm entre fileiras. [Exemplo de variante](https://www.huinfinito.com.br/shields-placas-extensiveis/1929-shield-adaptador-expansor-esp32-30pinos.html)

## Geometria da placa-base

O contorno retangular mede **100,00 × 60,00 mm** (de `(8,00; 10,00)` a `(108,00; 70,00)` mm). Sem furos para parafusos. A ponta da antena da DevKit fica aproximadamente **5,86 mm além da borda superior** (`Y = 4,14` mm para borda em `Y = 10,00` mm). A boca do conector Micro-USB (`Y = 56,65` mm) fica a **13,35 mm da borda inferior** (`Y = 70,00` mm) com corredor frontal livre de componentes altos (sem o conector `J1` bloqueando o cabo USB, ao contrário da revisão anterior).

O modelo 3D posiciona a face inferior da DevKit 8,5 mm acima da superfície da placa-base. A altura montada depende dos soquetes e dos pinos da DevKit escolhida. Faça um encaixe a seco, incluindo o plugue e o cabo sobre a placa, para verificar o acesso. [Modelo da DevKit](../Hardware/Modelos_3D/ESP32_DevKit_V1_simplificado.wrl)

## Pinos de U1

Vista pela face de componentes, com a antena em cima e o Micro-USB embaixo. A tabela segue a numeração dos pads da placa do semáforo. Use os nomes serigrafados na DevKit para identificar sua orientação. [Pinagem do fornecedor](https://uelectronics.com/wp-content/uploads/2023/08/ESP32-DEVKIT-V1-usbc-y-microusb-Pinout.pdf) · [Pinagem de uma amostra](https://www.circuitstate.com/pinouts/doit-esp32-devkit-v1-wifi-development-board-pinout-diagram-and-reference/)

| Pad esquerdo | Identificação na DevKit | Pad direito | Identificação na DevKit |
| ---: | --- | ---: | --- |
| 1 | EN | 16 | GPIO23 |
| 2 | VP / GPIO36 | 17 | GPIO22 |
| 3 | VN / GPIO39 | 18 | TX0 / GPIO1 |
| 4 | GPIO34 | 19 | RX0 / GPIO3 |
| 5 | GPIO35 | 20 | GPIO21 |
| 6 | GPIO32 | 21 | GPIO19 |
| 7 | GPIO33 | 22 | GPIO18 |
| 8 | GPIO25 | 23 | GPIO5 |
| 9 | GPIO26 | 24 | TX2 / GPIO17 |
| 10 | GPIO27 | 25 | RX2 / GPIO16 |
| 11 | GPIO14 | 26 | GPIO4 |
| 12 | GPIO12 | 27 | GPIO2 |
| 13 | GPIO13 | 28 | GPIO15 |
| 14 | GND | 29 | GND |
| 15 | VIN | 30 | 3V3 |

## Display e buzzer

- **Kingbright SC56-11EWA**. Display vermelho de cátodo comum, corpo de 12,70 × 19,05 mm e dígito de 14,22 mm. Duas fileiras com passo de 2,54 mm e 15,24 mm entre centros, com furos de Ø1,00 mm. Com o ponto decimal no canto inferior direito, a fileira de baixo vai de 1 a 5 e a de cima vai de 10 a 6, da esquerda para a direita. A sequência dos pinos 1 a 10 é **e, d, K, c, DP, b, a, K, f, g**. O **LMS-5161AS** documentado usa a mesma geometria de pinos e pinagem. Na compra como 5161AS genérico, confira essas características antes da montagem. [Datasheet do SC56-11EWA](https://www.kingbrightusa.com/images/catalog/spec/sc56-11ewa.pdf) · [Datasheet da série 5161](https://www.electronicoscaldas.com/datasheet/5161_Series_7-Segment-LED-Displays.pdf)
- **Same Sky CMI-1275-03TH**. Buzzer magnético ativo de 3 V nominais, corpo Ø12 × 7,5 mm e terminais PTH Ø0,60 mm, separados por 7,60 mm. O footprint KiCad usa furos Ø1,00 mm e ilhas de 2,00 mm. O modelo 3D genérico do KiCad representa um corpo de Ø12 × 9,5 mm. Alinhe o positivo marcado na carcaça com o `+` na placa. [Datasheet e desenho mecânico](https://jp.sameskydevices.com/product/resource/cmi-1275-03th.pdf)
- **Chave tátil KFC-A06**. Corpo de 6 × 6 mm, altura de 4,3 mm e quatro terminais no retângulo de 6,50 × 4,50 mm. Confira com multímetro os dois pares de terminais na peça escolhida. Cada par deve ter continuidade permanente e os pares devem se conectar ao apertar o botão. [KFC-A06T-H](https://www.chinadaier.com/pt/kfc-06t-h-4-pin-tactile-switch/)
- **Q1 2N3904 em TO-92**. O footprint usa 2,54 mm entre centros de pinos adjacentes. Se o transistor vier com terminais retos a 1,27 mm, abra-os com alicate sem forçar a base do encapsulamento. Confira a sequência E–B–C na ficha da peça. [2N3904 onsemi](https://www.onsemi.com/pdf/datasheet/2n3904-d.pdf)

## Verificações pendentes na amostra física

1. Imprima o [molde A4 em escala 1:1](../Hardware/Fabricacao/Molde_Caseiro_A4_1a1.pdf) em tamanho real ou 100%. Antes de usar o molde, confirme as escalas de 50 mm impressas.
2. Meça com paquímetro de eixo a eixo nos dois extremos dos headers. Uma forma de calcular a distância entre eixos é medir a distância pelas faces externas de dois pinos e subtrair a largura de um pino. Confirme 25,40 mm entre fileiras e 35,56 mm do primeiro ao último pino de cada fileira.
3. Posicione o módulo sobre os centros impressos, com os componentes para cima, e confirme a orientação pela serigrafia. Encaixe os dois soquetes no módulo desenergizado para alinhá-los antes de soldar. Confirme o encaixe sem esforço, a folga dos componentes vizinhos e a passagem da carcaça do plugue Micro USB acima da placa-base.
4. Confira a região da antena com a DevKit encaixada. A antena do WROOM-32 ocupa 18,00 × 5,94 mm na ponta do módulo. A Espressif recomenda posicioná-la além da borda da placa-base quando possível e manter folga de 15 mm em relação ao gabinete. O alcance Wi-Fi exige ensaio com a montagem física. [Desenho do WROOM-32, seção 10.1](https://documentation.espressif.com/esp32-wroom-32_datasheet_en.html) · [Diretrizes de posicionamento de antena da Espressif](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32/pcb-layout-design.html#general-principles-of-pcb-layout-for-modules-positioning-a-module-on-a-base-board)

