# Mapeamento Ponto a Ponto da Placa (Revisão 2.4 Compacta)

**Projeto:** Semáforo Inteligente com ESP32 para protótipo escolar em face simples  
**Dimensões da placa:** 100,00 × 60,00 mm (área 60,0 cm² — redução de 58,3% em relação à Rev. 2.3d)  
**Face inferior:** 156 segmentos de trilha em `B.Cu` (comprimento total 950.32 mm)  
**Face superior:** componentes THT organizados em blocos funcionais e 2 pontes de fio isolado (`W1` e `W6`)

---

## 1. Dados Técnicos de Fabricação

- Laminado FR-2 ou FR-4 de face simples (1,60 mm), medindo **100,00 × 60,00 mm** entre `(8,00; 10,00)` e `(108,00; 70,00)` mm.
- Largura de sinal de **0,85 mm** (`1,15 mm` no coletor `/BUZZ_K`), alimentação de **1,30 mm** e barramentos explícitos de terra de **1,20 mm e 1,30 mm**.
- Folga geral no cobre inferior de **0,90 mm**, folga entre trilhas e ao redor da zona de terra de **1,00 mm** (menor folga trilha-a-trilha medida: **1.135 mm**).
- **106 furos** (45 de Ø0,80 mm, 6 de Ø0,90 mm, 49 de Ø1,00 mm e 6 de Ø1,10 mm), com 0 violações DRC (`--severity-all`) e 0 avisos ERC.

---

## 2. Mapeamento Ponto a Ponto de Cada Componente

### 2.1. U1 — Módulo Microcontrolador ESP32 DevKit V1 (30 Pinos)
- **Origem do footprint:** (45.00 mm; 12.00 mm) | **Orientação:** 0° (Antena para o topo além da borda; Micro-USB livre voltado à base).

#### Fileira Esquerda (Pinos 1 a 15 — X = 45,00 mm)
| Pino | Coordenada (X; Y) | Rede | Destino no Circuito | Função Elétrica |
| :---: | :---: | :---: | :--- | :--- |
| **1** | (45.00; 12.00) | NC | Sem conexão na placa | Habilitação EN da DevKit |
| **2** | (45.00; 14.54) | NC | Sem conexão na placa | VP / GPIO36 (Entrada analógica) |
| **3** | (45.00; 17.08) | NC | Sem conexão na placa | VN / GPIO39 (Entrada analógica) |
| **4** | (45.00; 19.62) | NC | Sem conexão na placa | GPIO34 (Entrada digital) |
| **5** | (45.00; 22.16) | NC | Sem conexão na placa | GPIO35 (Entrada digital) |
| **6** | (45.00; 24.70) | `/BOT_LOCAL` | Trilha `B.Cu` até `SW1.1`, `R18.2` e `C3.1` | Entrada Botão Pedestre (GPIO32) |
| **7** | (45.00; 27.24) | `/US_TRIG` | Trilha até `J2.2` via ponte `W6` | Pulso Trigger HC-SR04 (GPIO33) |
| **8** | (45.00; 29.78) | `/LED_VM` | Trilha `B.Cu` até `R1.1` | LED Vermelho (GPIO25) |
| **9** | (45.00; 32.32) | `/LED_AM` | Trilha `B.Cu` até `R2.1` | LED Amarelo (GPIO26) |
| **10** | (45.00; 34.86) | `/LED_VD` | Trilha `B.Cu` até `R3.1` | LED Verde (GPIO27) |
| **11** | (45.00; 37.40) | `/BUZZ_CTL` | Trilha `B.Cu` até `R16.1` | Comando Buzzer (GPIO14) |
| **12** | (45.00; 39.94) | NC | Sem conexão na placa | GPIO12 (Strapping pin) |
| **13** | (45.00; 42.48) | `/IR_OUT` | Trilha `B.Cu` até `J1.2` | Entrada Digital IR (GPIO13) |
| **14** | (45.00; 45.02) | `/GND` | Plano de Terra (`B.Cu`) e `J1.3` | Terra comum (0 V) |
| **15** | (45.00; 47.56) | `/+5V_USB` | Trilha 1,30 mm até `C4.1` e `J2.1` | Barramento 5 V USB (`VIN`) |

#### Fileira Direita (Pinos 16 a 30 — X = 70,40 mm)
| Pino | Coordenada (X; Y) | Rede | Destino no Circuito | Função Elétrica |
| :---: | :---: | :---: | :--- | :--- |
| **16** | (70.40; 12.00) | `/SEG_A_CTL` | Trilha `B.Cu` até `R4.1` | Segmento A (GPIO23) |
| **17** | (70.40; 14.54) | `/SEG_B_CTL` | Trilha `B.Cu` até `R5.1` | Segmento B (GPIO22) |
| **18** | (70.40; 17.08) | NC | Sem conexão na placa | TX0 / GPIO1 (UART0) |
| **19** | (70.40; 19.62) | NC | Sem conexão na placa | RX0 / GPIO3 (UART0) |
| **20** | (70.40; 22.16) | `/SEG_F_CTL` | Trilha `B.Cu` até `R9.1` | Segmento F (GPIO21) |
| **21** | (70.40; 24.70) | `/SEG_G_CTL` | Trilha `B.Cu` até `R10.1` | Segmento G (GPIO19) |
| **22** | (70.40; 27.24) | `/SEG_E_CTL` | Trilha `B.Cu` até `R8.1` | Segmento E (GPIO18) |
| **23** | (70.40; 29.78) | NC | Sem conexão na placa | GPIO5 (Strapping pin) |
| **24** | (70.40; 32.32) | `/SEG_D_CTL` | Trilha `B.Cu` até `R7.1` | Segmento D (GPIO17) |
| **25** | (70.40; 34.86) | `/SEG_C_CTL` | Trilha `B.Cu` até `R6.1` | Segmento C (GPIO16) |
| **26** | (70.40; 37.40) | `/US_ECHO` | Trilha `B.Cu` até `R23.1` e `R22.2` | Retorno ECHO divisor (GPIO4) |
| **27** | (70.40; 39.94) | NC | Sem conexão na placa | GPIO2 (LED interno) |
| **28** | (70.40; 42.48) | NC | Sem conexão na placa | GPIO15 (Strapping pin) |
| **29** | (70.40; 45.02) | `/GND` | Plano de Terra (`B.Cu`), `C1.2`, `R23.2` | Terra comum (0 V) |
| **30** | (70.40; 47.56) | `/+3V3` | Trilha 1,30 mm até `C1.1` e `W1.1` | Saída regulada 3,3 V |

---
### 2.2. DS1 — Display de 7 Segmentos Cátodo Comum (SC56-11EWA)
- **Origem do footprint:** (93.00 mm; 34.74 mm) | **Orientação:** 0° (Dígito em pé no quadrante superior direito).

| Pino | Coordenada (X; Y) | Rede | Destino | Função |
| :---: | :---: | :---: | :--- | :--- |
| **1** | (93.00; 34.74) | `/SEG_E` | Trilha até `R8.2` | Segmento E |
| **2** | (95.54; 34.74) | `/SEG_D` | Trilha até `R7.2` | Segmento D |
| **3** | (98.08; 34.74) | `/GND` | Plano de Terra (`B.Cu`) | Cátodo Comum inferior |
| **4** | (100.62; 34.74) | `/SEG_C` | Trilha até `R6.2` | Segmento C |
| **5** | (103.16; 34.74) | NC | Sem conexão | Ponto Decimal (NC) |
| **6** | (103.16; 19.50) | `/SEG_B` | Trilha até `R5.2` | Segmento B |
| **7** | (100.62; 19.50) | `/SEG_A` | Trilha até `R4.2` | Segmento A |
| **8** | (98.08; 19.50) | `/GND` | Plano de Terra (`B.Cu`) | Cátodo Comum superior |
| **9** | (95.54; 19.50) | `/SEG_F` | Trilha até `R9.2` | Segmento F |
| **10** | (93.00; 19.50) | `/SEG_G` | Trilha até `R10.2` | Segmento G |

---
### 2.3. Bloco Semáforo (D1, D2, D3 — LEDs 5 mm) e Pedestre (SW1)
- **D1 (LED Vermelho):** Origem (17.50; 30.00) mm — Pino 1 Cátodo `(17.50; 30.00)` → `/GND`, Pino 2 Ânodo `(20.04; 30.00)` → `/A_VM`.
- **D2 (LED Amarelo):** Origem (17.50; 36.50) mm — Pino 1 Cátodo `(17.50; 36.50)` → `/GND`, Pino 2 Ânodo `(20.04; 36.50)` → `/A_AM`.
- **D3 (LED Verde):** Origem (17.50; 43.00) mm — Pino 1 Cátodo `(17.50; 43.00)` → `/GND`, Pino 2 Ânodo `(20.04; 43.00)` → `/A_VD`.
- **SW1 (Botão Pedestre):** Origem (28.00; 18.80) mm, rot -90° — Pinos 1 (`/BOT_LOCAL`): `(28.00; 18.80)` e `(28.00; 25.30)`; Pinos 2 (`/GND`): `(23.50; 18.80)` e `(23.50; 25.30)`.

---
### 2.4. Sensores Externos (J1 IR, J2 Ultrassom) e Circuito de Áudio (BZ1, Q1, D4)
- **J1 (Barra fêmea 1×3 Sensor IR):** pos `(36.00; 56.00)` mm, rot 90° — Pino 1=`(36.00; 56.00)` `/+3V3`, Pino 2=`(38.54; 56.00)` `/IR_OUT`, Pino 3=`(41.08; 56.00)` `/GND`.
- **J2 (Barra fêmea 1×4 HC-SR04):** pos `(86.50; 63.80)` mm, rot 90° — Pino 1=`(86.50; 63.80)` `/+5V_USB`, Pino 2=`(89.04; 63.80)` `/US_TRIG`, Pino 3=`(91.58; 63.80)` `/US_ECHO_5V`, Pino 4=`(94.12; 63.80)` `/GND`.
- **BZ1 (Buzzer ativo CMI-1275-03TH):** pos `(17.00; 59.50)` mm, rot 0° — Pino 1=`(17.00; 59.50)` `/+3V3`, Pino 2=`(24.60; 59.50)` `/BUZZ_K`.
- **Q1 (Transistor NPN 2N3904):** pos `(26.00; 44.10)` mm, rot 0° — Pino 1=`(26.00; 44.10)` `/GND`, Pino 2=`(28.54; 44.10)` `/BUZZ_B`, Pino 3=`(31.08; 44.10)` `/BUZZ_K`.
- **D4 (Diodo Schottky 1N5819):** pos `(17.00; 51.20)` mm, rot 0° — Pino 1=`(17.00; 51.20)` `/+3V3`, Pino 2=`(24.62; 51.20)` `/BUZZ_K`.

---
### 2.5. Resistores Axiais (Passo 7,62 mm) e Capacitores
| Ref | Origem (X; Y) | Rot | Pino 1 (X; Y) / Rede | Pino 2 (X; Y) / Rede |
| :---: | :---: | :---: | :--- | :--- |
| **R1** | (38.00; 28.60) | 180° | (38.00; 28.60) `/LED_VM` | (30.38; 28.60) `/A_VM` |
| **R2** | (38.00; 32.00) | 180° | (38.00; 32.00) `/LED_AM` | (30.38; 32.00) `/A_AM` |
| **R3** | (38.00; 35.40) | 180° | (38.00; 35.40) `/LED_VD` | (30.38; 35.40) `/A_VD` |
| **R4** | (77.00; 14.80) | 0° | (77.00; 14.80) `/SEG_A_CTL` | (84.62; 14.80) `/SEG_A` |
| **R5** | (77.00; 18.40) | 0° | (77.00; 18.40) `/SEG_B_CTL` | (84.62; 18.40) `/SEG_B` |
| **R6** | (77.00; 36.40) | 0° | (77.00; 36.40) `/SEG_C_CTL` | (84.62; 36.40) `/SEG_C` |
| **R7** | (77.00; 32.80) | 0° | (77.00; 32.80) `/SEG_D_CTL` | (84.62; 32.80) `/SEG_D` |
| **R8** | (77.00; 29.20) | 0° | (77.00; 29.20) `/SEG_E_CTL` | (84.62; 29.20) `/SEG_E` |
| **R9** | (77.00; 22.00) | 0° | (77.00; 22.00) `/SEG_F_CTL` | (84.62; 22.00) `/SEG_F` |
| **R10** | (77.00; 25.60) | 0° | (77.00; 25.60) `/SEG_G_CTL` | (84.62; 25.60) `/SEG_G` |
| **R16** | (38.00; 39.80) | 180° | (38.00; 39.80) `/BUZZ_CTL` | (30.38; 39.80) `/BUZZ_B` |
| **R17** | (29.00; 47.90) | 180° | (29.00; 47.90) `/BUZZ_B` | (21.38; 47.90) `/GND` |
| **R18** | (15.50; 14.50) | 0° | (15.50; 14.50) `/+3V3` | (23.12; 14.50) `/BOT_LOCAL` |
| **R22** | (91.50; 52.12) | 90° | (91.50; 52.12) `/US_ECHO_5V` | (91.50; 44.50) `/US_ECHO` |
| **R23** | (83.00; 44.50) | -90° | (83.00; 44.50) `/US_ECHO` | (83.00; 52.12) `/GND` |
| **C1** | (74.50; 47.56) | 90° | (74.50; 47.56) `/+3V3` | (74.50; 45.06) `/GND` |
| **C2** | (30.50; 63.60) | 0° | (30.50; 63.60) `/+3V3` | (32.50; 63.60) `/GND` |
| **C3** | (34.50; 21.50) | 90° | (34.50; 21.50) `/BOT_LOCAL` | (34.50; 19.00) `/GND` |
| **C4** | (80.50; 57.50) | -90° | (80.50; 57.50) `/+5V_USB` | (80.50; 60.00) `/GND` |

---
## 3. Pontes de Fio (Face de Componentes)

| Ponte | Rede | Primeira ilha (X; Y) | Segunda ilha (X; Y) | Vão entre furos | Ligação |
| :---: | :---: | :---: | :---: | ---: | :--- |
| **W1** | `/+3V3` | (76.20; 50.00) | (76.20; 64.00) | 14.00 mm | U1.30 e C1.1 ↔ J1.1, C2.1, BZ1.1, D4.1 e R18.1 |
| **W6** | `/US_TRIG` | (60.00; 38.50) | (60.00; 50.50) | 12.00 mm | U1.7 ↔ J2.2 |

---
## 4. Ordem de Montagem e Testes de Continuidade

1. **Passo 1:** Solde as pontes isoladas **`W1`** (14,00 mm) e **`W6`** (12,00 mm) pela face superior (a ponte `W6` fica sob o módulo ESP32).
2. **Passo 2:** Solde todos os resistores axiais (`R1`–`R10`, `R16`–`R18`, `R22`–`R23`) e o diodo **`D4`** (faixa prateada `K` à esquerda em `/+3V3`).
3. **Passo 3:** Solde **`Q1`**, os capacitores cerâmicos **`C1`** e **`C4`** (`C3` não montar / DNP).
4. **Passo 4:** Solde os soquetes fêmea 1×15 de **`U1`**, a barra 1×3 **`J1`** (IR) e a barra 1×4 **`J2`** (Ultrassom).
5. **Passo 5:** Solde **`SW1`**, **`DS1`** e **`BZ1`** (`+` voltado à esquerda).
6. **Passo 6:** Solde **`C2`** (`+` à esquerda em `/+3V3`) e os LEDs **`D1`, `D2`, `D3`**.
7. **Passo 7:** Faça o teste de continuidade com multímetro entre `GND` e `3V3`/`5V` antes de encaixar o módulo ESP32.
