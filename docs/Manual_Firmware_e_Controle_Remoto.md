# Manual de Operação do Firmware e Controle Remoto (Wi-Fi, HTTP e Bluetooth)
**Projeto:** Semáforo Inteligente ESP32 — Revisão de Hardware 2.3d  
**Instituição:** Universidade Federal de Uberlândia (UFU) — Faculdade de Engenharia Elétrica  
**Data:** 19 de Novembro de 2026  
**Status do Firmware:** Compilado no ESP32 Dev Module com Huge APP: 1.691.704 bytes (53%). Teste na placa pendente.  

---

## 1. Visão Geral da Arquitetura do Firmware

O firmware foi desenvolvido especificamente para a **Revisão 2.3d** da placa de circuito impresso, integrando de forma concorrente e sem bloqueios (`non-blocking` com `millis()`):
1. **Controle Semafórico Automático e Inteligente:** Ajusta os tempos de verde com base na presença de veículos detectados pelos sensores ultrassônico (`HC-SR04`) e óptico infravermelho (`J1 IR`).
2. **Display de 7 Segmentos Cátodo Comum (`DS1`):** Contagem regressiva em tempo real dos segundos restantes para pedestres e motoristas.
3. **Buzzer de Acessibilidade Urbana (`BZ1` / `Q1`):** Emissão de bips sonoros compassados para deficientes visuais durante o sinal vermelho (travessia livre), acelerando o ritmo nos últimos 3 segundos.
4. **Botão Físico de Pedestre (`SW1`):** Leitura com antirrepique por software; `C3` fica sem montagem na revisão 2.3d.
5. **Servidor Web local (Porta 80 HTTP):** Painel interativo servido pela própria ESP32 para computador, tablet ou celular conectado ao Wi-Fi da placa.
6. **Bluetooth Classic Serial SPP (`Semaforo-ESP32-UFU`):** Controle remoto sem fio e telemetria via terminal serial Bluetooth do PC ou aplicativo de celular.

---

## 2. Como Gravar o Firmware no ESP32 pelo Arduino IDE

Abra a pasta `Firmware` no Arduino IDE pelo arquivo principal `Firmware.ino`. A implementação está em `Semaforo_Inteligente_ESP32_Firmware.ino` e o painel HTML em `PainelWeb.h`.

### Configurações Obrigatórias no Arduino IDE:

> [!IMPORTANT]
> O firmware combina Wi-Fi, servidor Web e Bluetooth Serial Classic. Compilou com 1.691.704 bytes. Selecione o esquema Huge APP para disponibilizar 3 MB de programa.

1. Abra `Firmware/Firmware.ino` no **Arduino IDE**.
2. No menu **Ferramentas (Tools)**, configure rigorosamente:
   - **Placa (Board):** `ESP32 Arduino` $\to$ **`ESP32 Dev Module`** (ou `DOIT ESP32 DEVKIT V1`).
   - **Partition Scheme (Esquema de Partição):** **`Huge APP (3MB No OTA/1MB SPIFFS)`**.
   - **Upload Speed (Velocidade):** `921600` (ou `115200`).
   - **CPU Frequency:** `240MHz (WiFi/BT)`.
   - **Porta (Port):** Selecione a porta COM correspondente à sua DevKit conectada no USB.
3. Clique no botão **Carregar (Upload)** (`Ctrl + U`).

---

## 3. Controle pelo Computador via Wi-Fi e HTTP

O ESP32 opera em modo de ponto de acesso autônomo, dispensando qualquer roteador externo ou internet (ideal para apresentações em salas de aula e bancadas da UFU).

### 3.1. Conexão Passo a Passo:
1. No seu computador (ou smartphone), abra a lista de redes Wi-Fi.
2. Conecte-se à rede:
   - **Nome da Rede (SSID):** `Semaforo-ESP32-UFU`
   - **Senha:** `12345678`
3. Após conectar, abra qualquer navegador web (Google Chrome, Microsoft Edge, Firefox) e acesse:
   - **Painel local:** `http://192.168.4.1` (use exatamente `http://`).

> [!NOTE]
> O computador ou celular deve estar conectado à rede Wi-Fi `Semaforo-ESP32-UFU`. Sem essa conexão, o endereço `192.168.4.1` não responde. A página é servida pela ESP32; abrir o arquivo HTML diretamente no computador não estabelece a comunicação.

### 3.2. Recursos do Dashboard Web Interativo:
- **Semáforo Animado:** As lâmpadas (Vermelha, Amarela e Verde) acendem com brilho neon e sombreamento sincronizados em tempo real com os LEDs físicos da placa.
- **Display Numérico Digital:** Mostra a contagem regressiva em segundos exatos sincronizada com o display de 7 segmentos físico.
- **Telemetria de Sensores em Tempo Real (Atualização a cada 1 s):**
  - Distância do ultrassom em centímetros com indicação de *"Veículo Detectado"* ou *"Pista Livre"*.
  - Status do sensor infravermelho óptico (`IR`).
  - Alerta do botão de pedestre (`AGUARDANDO` ou `SOLICITADO!`).
  - Estado do alarme sonoro (buzzer).
- **Controles Manuais pelo Computador:**
  - `🟢 Forçar Verde`: Abre o semáforo imediatamente para veículos.
  - `🟡 Forçar Amarelo`: Coloca em atenção.
  - `🔴 Forçar Vermelho`: Fecha para veículos e abre a travessia de pedestres.
  - `🚶 Solicitar Pedestre`: Simula remotamente o clique do botão físico `SW1`.
  - `🔄 Retornar ao Modo Automático`: Restabelece a lógica inteligente autônoma.
  - `⚠️ Alerta Noturno (Amarelo Piscante)`: Ativa modo de emergência/madrugada.
- **Configuração Dinâmica de Tempos:**
  - Três campos numéricos permitem alterar os tempos de Verde (5 a 30s), Amarelo (2 a 6s) e Vermelho (5 a 30s) sem regravar o microcontrolador.

---

## 4. Controle sem Fio pelo Computador ou Celular via Bluetooth

Além do painel Web local, a placa possui suporte a **Bluetooth Serial SPP**:

### 4.1. Pareamento:
1. Ative o Bluetooth do seu computador ou celular.
2. Procure por novos dispositivos e selecione: **`Semaforo-ESP32-UFU`**.
3. O pareamento é direto e não exige PIN.

### 4.2. Controle via Terminal Serial (PuTTY no PC ou App no Celular):
No computador, abra o **PuTTY** ou **TeraTerm** na porta COM virtual do Bluetooth gerada pelo Windows (velocidade 115200).  
No celular (Android), instale o aplicativo gratuito **"Serial Bluetooth Terminal"** (Kai Morich).

Envie qualquer um dos comandos de 1 caractere abaixo:

| Tecla / Comando | Ação Executada no Semáforo |
| :---: | :--- |
| **`A`** | Retorna ao **Modo Automático Inteligente**. |
| **`V`** | Força sinal **Verde** contínuo. |
| **`M`** | Força sinal **Amarelo** de atenção. |
| **`R`** | Força sinal **Vermelho** com liberação de pedestres. |
| **`P`** | Dispara solicitação de **Pedestre** (mesmo efeito de pressionar `SW1`). |
| **`E`** | Ativa o modo de **Emergência / Noturno** (Amarelo piscante). |
| **`S`** | Imprime o **Relatório Completo de Status e Sensores** no terminal. |

---

## 5. Mapeamento de Pinos e Sinais do Firmware

Para fins de conferência técnica ou defesa acadêmica perante a banca examinadora:

```text
ESP32 DevKit V1 (30 Pinos)
├── GPIO25 (Saída) ───► R1 470 Ω ───► D1 LED Vermelho
├── GPIO26 (Saída) ───► R2 470 Ω ───► D2 LED Amarelo
├── GPIO27 (Saída) ───► R3 470 Ω ───► D3 LED Verde
│
├── GPIO23 (Saída) ───► R4 680 Ω ───► Segmento A do Display
├── GPIO22 (Saída) ───► R5 680 Ω ───► Segmento B do Display
├── GPIO16 (Saída) ───► R6 680 Ω ───► Segmento C do Display
├── GPIO17 (Saída) ───► R7 680 Ω ───► Segmento D do Display
├── GPIO18 (Saída) ───► R8 680 Ω ───► Segmento E do Display
├── GPIO21 (Saída) ───► R9 680 Ω ───► Segmento F do Display
├── GPIO19 (Saída) ───► R10 680 Ω ──► Segmento G do Display
│
├── GPIO32 (Entrada) ◄── SW1 Botão de Pedestre (Pull-up R18 10 kΩ + antirrepique por software; C3 sem montagem)
├── GPIO33 (Saída) ────► J2.2 TRIG Ultrassom HC-SR04
├── GPIO4  (Entrada) ◄── J2.3 ECHO Ultrassom (Divisor R22 2,2 kΩ / R23 3,3 kΩ -> 3,23 V)
├── GPIO13 (Entrada) ◄── J1.2 OUT Sensor Infravermelho Digital
└── GPIO14 (Saída) ────► R16 470 Ω ──► Base Q1 2N3904 ──► Buzzer BZ1 (com D4 1N5819)
```

## Atualização dos sensores e da contagem

O ultrassom detecta até 10 cm e libera a partir de 13 cm, com filtro e histerese. Um timeout de 5 ms informa distância indisponível; não prova que a pista esteja livre. O IR ativo em LOW conta uma passagem por transição filtrada de livre para ocupado. Uma detecção ou passagem no verde memoriza no máximo 5 s adicionais; o pedido de pedestre prevalece após 4 s de verde. O display físico e o painel apresentam 9 para tempos acima de 9 s. Os parâmetros e limitações estão no [guia de estudo](GUIA_ESTUDO_FIRMWARE.md) e no [roteiro de testes](TESTES_MAQUETE.md).
