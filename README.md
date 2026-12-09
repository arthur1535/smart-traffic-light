# Semáforo Inteligente com ESP32 — Projeto Hardware & Firmware (Rev. 2.4)

Projeto de **Semáforo Inteligente** baseado no **ESP32 DevKit V1 (30 pinos)** desenvolvido na **Faculdade de Engenharia Elétrica — Universidade Federal de Uberlândia (UFU)**, unindo placa de circuito impresso de **face simples (`100,00 × 60,00 mm`)** para corrosão caseira, sensores de tráfego, acessibilidade sonora e controle remoto sem fio via **Wi-Fi (Painel Web HTTP)** e **Bluetooth Classic (SPP)**.

---

## Demonstração em Vídeo e Fotos do Protótipo

- **Vídeo do protótipo funcionando em bancada (Google Drive):**
  [Assistir ao vídeo demonstrativo no Google Drive](https://drive.google.com/file/d/1TXpA0jvx-jLI3x5aMSKcn6B-w4lBf5as/view?usp=drive_link)

### Placa Física Montada e Testada

![Protótipo físico do Semáforo Inteligente ESP32 montado em placa de face simples](media/prototipo_montado.jpeg)

### Visualização 3D da PCB (Revisão 2.4 — 100 × 60 mm)

| Face Superior (Componentes) | Face Inferior (Cobre Exclusivo `B.Cu`) |
| :---: | :---: |
| ![Vista superior 3D da PCB Revisão 2.4](media/pcb_3d_top.png) | ![Vista inferior 3D da PCB Revisão 2.4 com trilhas em B.Cu](media/pcb_3d_bottom.png) |

---

## Principais Recursos

1. **Máquina de Estados Não Bloqueante (`millis()`):** ciclo completo Verde → Amarelo → Vermelho sem travar sensores ou comunicação sem fio.
2. **Display de 7 Segmentos (`DS1` — `SC56-11EWA`):** contagem regressiva em segundos sincronizada em tempo real com as fases do semáforo.
3. **Acessibilidade para Pedestres (`BZ1` + `SW1`):**
   - Botão físico `SW1` (`GPIO32`, antirrepique por software de `40 ms`) solicita travessia e encurta a fase verde (mínimo de `4 s`).
   - Buzzer ativo (`CMI-1275-03TH`, acionado via transistor `Q1` `2N3904` e diodo `D4`) emite bipes compassados (`1 bip/s`) no vermelho e acelera (`200 ms`) nos últimos `3 s`.
4. **Detecção Inteligente de Veículos:**
   - **Ultrassom `HC-SR04` (`J2`):** mede distância contínua via `TRIG` (`GPIO33`) e `ECHO` (`GPIO4` protegido pelo divisor resistivo `R22 = 2,2 kΩ` / `R23 = 3,3 kΩ`) e detecta a até `10 cm` e libera a partir de `13 cm`, com histerese e indicação de eco indisponível.
   - **Sensor Infravermelho Óptico (`J1` → `GPIO13`):** leitura digital ativa em nível baixo (`LOW`), filtrada e contada uma vez por entrada na região de detecção.
   - Uma presença ultrassônica ou passagem infravermelha durante o verde memoriza extensão única de **`+5 s`**; o pedido de pedestre tem prioridade após 4 s mínimos de verde.
5. **Painel Web Local (`HTTP` na porta 80 + `mDNS`):**
   - Cria rede própria Wi-Fi **`Semaforo-ESP32-UFU`** (senha `12345678`) e disponibiliza interface Web ao vivo em `http://192.168.4.1` (e `http://semaforo.local`) com status dos LEDs, contador, sensores, comandos manuais (`Automático`, `Forçar Verde/Amarelo/Vermelho`, `Pedestre`, `Amarelo Piscante`) e ajuste dinâmico de tempos.
6. **Controle Serial Bluetooth Classic (`SPP`):** pareamento direto em **`Semaforo-ESP32-UFU`** aceitando comandos `A`, `V`, `M`, `R`, `P`, `E` e `S`.

---

## Sensores de tráfego

| Sensor | Grandeza medida | Função no controle |
| :--- | :--- | :--- |
| HC-SR04 | Distância (cm) | Aproximação e presença, com filtro e histerese |
| Infravermelho (IR) | Estado digital HIGH/LOW | Registro de entrada na região de detecção |

**[Guia ilustrado dos sensores](docs/Sensores.md)** — princípios físicos, fórmulas, diagramas, pinagem, calibração e testes na maquete.

---

## Estrutura do Repositório

```text
smart-traffic-light/
├── Firmware/                  # Sketch Arduino IDE + Painel Web embarcado
│   ├── Firmware.ino           # Arquivo principal do sketch (abra este na Arduino IDE)
│   ├── Semaforo_Inteligente_ESP32_Firmware.ino
│   ├── PainelWeb.h            # Página HTML/CSS/JS em PROGMEM servida pela ESP32
│   ├── Painel_Semaforo.html   # Fonte HTML de referência
│   └── COMO_COMPILAR.md
├── Hardware/                  # Projeto completo no KiCad 10 (Revisão 2.4)
│   ├── Semaforo_Inteligente_ESP32.kicad_pro
│   ├── Semaforo_Inteligente_ESP32.kicad_sch
│   ├── Semaforo_Inteligente_ESP32.kicad_pcb
│   ├── Semaforo_Inteligente_ESP32.kicad_dru
│   ├── Semaforo.kicad_sym / Semaforo.pretty/ / Modelos_3D/
│   ├── BOM.csv                # Lista de materiais completa
│   ├── jumpers.json           # Coordenadas das pontes de fio W1 e W6
│   ├── Fabricacao/            # Molde A4 1:1, PDF do esquemático, Gerbers e ZIP
│   └── Verificacao/           # Relatórios DRC, ERC, Furação, CAM e Validação
├── docs/                      # Guias de montagem, pinagem e operação
│   ├── Conferencia_Mecanica.md
│   ├── Diagrama_Conexoes.md
│   ├── Manual_Firmware_e_Controle_Remoto.md
│   ├── Mapa_GPIO.md
│   └── Mapeamento_Placa_Ponto_a_Ponto.md
└── media/                     # Foto do protótipo montado e renders 3D da PCB
```

### Acesso Rápido aos Documentos Principais

- **Esquemático em PDF:** [Hardware/Fabricacao/Semaforo_Inteligente_ESP32.pdf](Hardware/Fabricacao/Semaforo_Inteligente_ESP32.pdf)
- **Molde Caseiro A4 (escala 1:1):** [Hardware/Fabricacao/Molde_Caseiro_A4_1a1.pdf](Hardware/Fabricacao/Molde_Caseiro_A4_1a1.pdf)
- **Gerbers & Furação Excellon (`.zip`):** [Hardware/Fabricacao/Semaforo_ESP32_Rev_2_4_Caseira_Gerbers_Excellon.zip](Hardware/Fabricacao/Semaforo_ESP32_Rev_2_4_Caseira_Gerbers_Excellon.zip)
- **Lista de Materiais (`BOM`):** [Hardware/BOM.csv](Hardware/BOM.csv)
- **Mapa de GPIOs:** [docs/Mapa_GPIO.md](docs/Mapa_GPIO.md)
- **Diagrama de Conexões e Conectores:** [docs/Diagrama_Conexoes.md](docs/Diagrama_Conexoes.md)
- **Mapeamento Ponto a Ponto & Testes de Continuidade:** [docs/Mapeamento_Placa_Ponto_a_Ponto.md](docs/Mapeamento_Placa_Ponto_a_Ponto.md)
- **Manual do Firmware & Controle Remoto:** [docs/Manual_Firmware_e_Controle_Remoto.md](docs/Manual_Firmware_e_Controle_Remoto.md)
- **Relatórios de Validação (`ERC = 0`, `DRC = 0`):** [Hardware/Verificacao/Validacao.md](Hardware/Verificacao/Validacao.md)

---

## Resumo de Hardware (Revisão 2.4)

| Parâmetro | Especificação |
| :--- | :--- |
| **Dimensões da PCB** | `100,00 × 60,00 mm` (`60,0 cm²` — redução de `58,3%` frente à Rev. 2.3d) |
| **Camadas de cobre** | Face simples exclusiva (`B.Cu`, `156` segmentos, `950,32 mm` totais) |
| **Folga mínima medida** | `1,135 mm` entre trilhas de redes diferentes (regra geral `0,90 mm`) |
| **Furação THT** | `106` furos (`Ø 0,80 / 0,90 / 1,00 / 1,10 mm`) |
| **Pontes de fio (top side)** | `W1` (`/+3V3`, `14,00 mm`) e `W6` (`/US_TRIG`, `12,00 mm` sob `U1`) |
| **Alimentação** | `5 V DC` pelo Micro-USB da ESP32 (`VIN` alimenta `J2` `HC-SR04`; `3V3` alimenta `BZ1`, `J1` e lógica) |
| **Validação KiCad 10** | `0` erros/avisos de ERC · `0` violações de DRC (`--schematic-parity --severity-all`) |

### Notas Práticas de Montagem (Validadas em Bancada)

- **Ligação do Sensor Infravermelho (`J1`):** na placa Rev. 2.4, o soquete `J1` está na sequência `1: +3V3 | 2: IR_OUT | 3: GND`. Como módulos comerciais de 3 pinos (ex.: `FC-51` / `HW-201`) costumam usar a ordem **`1: VCC | 2: GND | 3: OUT`**, conecte usando **3 cabinhos jumper cruzando os pinos 2 e 3**:
  - `J1` Pino 1 (`+3V3`) ➔ `VCC` do sensor
  - `J1` Pino 2 (`IR_OUT` / `GPIO13`) ➔ `OUT` do sensor
  - `J1` Pino 3 (`GND`) ➔ `GND` do sensor
- **Diodo `D4`:** especificado como Schottky `1N5819` (`DO-41`); o **`1N4007`** é substituto equivalente direto (mesmo encapsulamento `DO-41`, passo `7,62 mm` e função de roda livre para o buzzer).

---

## Como Compilar e Gravar o Firmware (Arduino IDE)

O sketch reúne Wi-Fi, servidor Web HTTP, mDNS e Bluetooth Classic SPP (~`1,69 MB` compilados), excedendo a partição padrão de `1,25 MB` (`1.310.720 bytes`).

1. Abra [`Firmware/Firmware.ino`](Firmware/Firmware.ino) na **Arduino IDE**.
2. Em **Ferramentas (`Tools`)**:
   - **Placa (`Board` → `esp32`):** selecione **`ESP32 Dev Module`** *(evite `DOIT ESP32 DEVKIT V1`, que trava o limite em `1.310.720 bytes` sem exibir o menu de partições)*.
   - **Partition Scheme:** **`Huge APP (3MB No OTA/1MB SPIFFS)`** *(libera `3.145.728 bytes` de programa)*.
   - **CPU Frequency:** `240MHz (WiFi/BT)` · **Flash Size:** `4MB (32Mb)` · **Upload Speed:** `921600` (ou `115200`).
3. Escolha a porta `COM` da placa e clique em **Carregar (`Upload`)**.

### Como Acessar o Painel Web e o Bluetooth

- **Wi-Fi / HTTP:** conecte o PC ou celular à rede **`Semaforo-ESP32-UFU`** (senha **`12345678`**) e acesse **`http://192.168.4.1`** (ou **`http://semaforo.local`**).
- **Bluetooth Classic:** pareie com **`Semaforo-ESP32-UFU`** (sem PIN) e abra um terminal serial (`115200` baud) enviando `A` (Automático), `V` (Verde), `M` (Amarelo), `R` (Vermelho), `P` (Pedestre), `E` (Emergência) ou `S` (Status).

## Estudo e testes

Consulte o [guia de estudo](docs/GUIA_ESTUDO_FIRMWARE.md), as [perguntas de apresentação](docs/PERGUNTAS_APRESENTACAO.md) e o [roteiro de testes físicos](docs/TESTES_MAQUETE.md).
