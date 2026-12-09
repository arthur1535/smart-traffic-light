# Sensores de tráfego — princípio físico e integração com o ESP32

> **Semáforo Inteligente | Engenharia Elétrica — UFU | PCB Rev. 2.4**  
> Dois sensores, duas grandezas físicas e uma decisão de controle: adaptar o tempo de verde à demanda veicular.

[Voltar ao README](../README.md) · [Conexões elétricas](Diagrama_Conexoes.md) · [Firmware](../Firmware/Semaforo_Inteligente_ESP32_Firmware.ino) · [Testes da maquete](TESTES_MAQUETE.md)

## 1. Visão geral

| | HC-SR04 — Ultrassônico | IR — Infravermelho |
|:--|:--|:--|
| Princípio físico | Reflexão de ondas sonoras | Reflexão de luz infravermelha |
| Informação | Distância em centímetros | Presença digital (HIGH/LOW) |
| Função no projeto | Detectar aproximação/presença | Registrar entrada de veículos na região de detecção |
| Interface | TRIG e ECHO | OUT |
| Conector | J2 | J1 |
| Alimentação | 5 V nominal | 3,3 V |
| GPIO | 33 e 4 | 13 |
| Ajuste | Limiares no firmware | Potenciômetro do módulo |

```mermaid
flowchart LR
    US["HC-SR04: distância"] --> F["Filtro + histerese"]
    IR["IR: presença"] --> B["Filtro temporal + borda"]
    F --> ESP["ESP32: máquina de estados"]
    B --> ESP
    P["Botão de pedestre"] --> ESP
    ESP --> L["LEDs da PCB"]
    ESP --> D["Display + buzzer"]
    ESP --> W["Painel web"]
```

## 2. Ultrassônico — HC-SR04

O módulo transmite uma onda sonora de aproximadamente 40 kHz, inaudível para humanos. A onda reflete no veículo e retorna ao receptor. O ESP32 mede o intervalo de tempo associado à ida e volta da onda.

```mermaid
sequenceDiagram
    participant E as ESP32
    participant U as HC-SR04
    participant V as Veículo
    E->>U: TRIG em HIGH por 10 µs
    U->>V: Pulso ultrassônico
    V-->>U: Eco refletido
    U-->>E: ECHO — largura proporcional ao tempo
    Note over E: Calcula distância e aplica histerese
```

### 2.1. Cálculo da distância

$$
d = \frac{v \cdot t}{2}
$$

Adotando velocidade do som de aproximadamente 343 m/s (cerca de 20 °C), a fórmula utilizada no firmware é:

$$
d_{cm} = \frac{0{,}0343 \cdot t_{\mu s}}{2}
$$

A divisão por dois é necessária porque o som percorre duas vezes a distância entre o sensor e o objeto.

| Tempo medido (aproximado) | Distância calculada |
|--:|--:|
| 292 µs | 5 cm |
| 583 µs | 10 cm |
| 758 µs | 13 cm |
| 1.166 µs | 20 cm |

### 2.2. Condicionamento elétrico

| Pino J2 | Sinal | Ligação |
|:--:|:--|:--|
| 1 | VCC | VIN/USB (5 V nominal) |
| 2 | TRIG | GPIO33 |
| 3 | ECHO | GPIO4 via divisor resistivo |
| 4 | GND | Terra comum |

O ECHO do HC-SR04 pode atingir 5 V. A PCB utiliza R22 = 2,2 kΩ e R23 = 3,3 kΩ para reduzir a tensão antes da entrada do ESP32.

$$
V_{GPIO4}=5\frac{3{,}3}{2{,}2+3{,}3}=3{,}0\text{ V}
$$

```text
ECHO (5 V) ── R22 (2,2 kΩ) ──┬── GPIO4 (~3 V)
                             │
                         R23 (3,3 kΩ)
                             │
                            GND
```

> [!IMPORTANT]
> Não conecte o ECHO de 5 V diretamente ao GPIO do ESP32. Utilize o divisor já presente na PCB.

### 2.3. Processamento no firmware

A função `lerUltrassom()` gera o pulso TRIG, mede ECHO com `pulseIn()` e calcula a distância. O timeout de 5.000 µs limita a espera e corresponde a uma distância teórica de aproximadamente 85,8 cm (percurso total de 171,5 cm); isso não garante o alcance físico do módulo.

Quando não há eco, a função retorna -1, o firmware limpa a detecção e o painel web recebe distância nula. Ausência de eco não significa distância zero.

A primeira amostra válida inicializa o filtro. Nas seguintes, é utilizada uma média exponencial com peso de 50% para a leitura nova:

$$
d_f[k]=0{,}5d_f[k-1]+0{,}5d[k]
$$

Os limiares são aplicados à distância **filtrada**.

| Distância filtrada | Decisão |
|:--|:--|
| Até 10 cm | Detectado |
| Entre 10 e 13 cm | Mantém o estado anterior |
| A partir de 13 cm | Livre |
| Sem eco | Medição indisponível e detecção desativada |

```mermaid
stateDiagram-v2
    [*] --> Livre
    Livre --> Detectado: Distância até 10 cm
    Detectado --> Livre: Distância a partir de 13 cm
    Detectado --> Livre: Sem eco
    Livre --> Livre: Entre 10 e 13 cm
    Detectado --> Detectado: Entre 10 e 13 cm
```

A diferença de 3 cm entre os limiares é a **histerese**. Ela evita comutações repetidas quando o veículo oscila próximo ao limite.

## 3. Infravermelho — detecção óptica

O módulo contém um emissor infravermelho e um receptor. Quando um veículo entra na região sensível, parte da luz emitida é refletida para o receptor. O circuito comparador transforma essa informação em um sinal digital.

```mermaid
flowchart LR
    A["LED emissor IR"] -->|"Luz infravermelha"| B["Veículo"]
    B -->|"Luz refletida"| C["Receptor"]
    C --> D["Comparador + ajuste"]
    D --> E["OUT → GPIO13"]
```

O módulo não fornece uma distância em centímetros ao ESP32. Ele indica se existe um objeto dentro da região de detecção.

| Saída OUT | Interpretação no firmware |
|:--:|:--|
| HIGH (1) | Região livre |
| LOW (0) | Objeto detectado |

### 3.1. Conexão correta na PCB Rev. 2.4

| Pino J1 da PCB | Sinal | Pino correspondente no módulo |
|:--:|:--|:--|
| 1 | +3V3 | VCC |
| 2 | IR_OUT / GPIO13 | OUT |
| 3 | GND | GND |

```text
PCB J1                 Módulo IR (ordem comum)
1 — 3V3 ────────────── 1 — VCC
2 — OUT ────────╲  ╱── 2 — GND
                 ╳
3 — GND ────────╱  ╲── 3 — OUT
```

> [!WARNING]
> Confira os rótulos do módulo. Se a ordem for VCC/GND/OUT, cruze os jumpers de GND e OUT; mantenha 3V3 ligado a VCC. O cruzamento é físico, não uma alteração no firmware. Faça a montagem com a alimentação desligada.

### 3.2. Registro de passagem por borda

O firmware filtra a leitura digital com um intervalo nominal de 40 ms. Como a leitura dos sensores é executada aproximadamente a cada 60 ms, a confirmação geralmente ocorre na próxima amostra estável, não exatamente após 40 ms.

A contagem `passagensIR` aumenta apenas quando o estado filtrado muda de livre para detectado.

```text
Tempo →       1       2       3       4       5       6
OUT           HIGH    LOW     LOW     LOW     HIGH    LOW
Estado        Livre   Entrada Presença Presença Livre Entrada
Contagem      0       1       1       1       1       2
```

*Exemplo conceitual com estados já confirmados pelo filtro temporal.*

Um carrinho parado não é contado repetidamente. Para uma nova contagem, o sensor deve confirmar uma saída seguida de nova entrada. Isso registra eventos de entrada na região sensível; não mede velocidade, direção ou identidade do veículo, e veículos muito próximos podem ser contados como um só.

## 4. Integração com a máquina de estados

Na fase verde automática, uma presença detectada pelo ultrassônico **ou** uma nova entrada confirmada pelo IR habilita uma extensão única de 5 s. Essa decisão é memorizada até o próximo ciclo, mesmo que o carrinho saia do sensor.

```mermaid
flowchart TD
    A["Fase verde automática"] --> B{"Pedido de pedestre?"}
    B -->|Sim| C["Encerra verde após mínimo de 4 s"]
    B -->|Não| D{"Extensão memorizada?"}
    D -->|Sim| E["Verde base + 5 s"]
    D -->|Não| F["Verde base"]
    C --> G["Amarelo: 3 s"]
    E --> G
    F --> G
    G --> H["Vermelho: 10 s"]
    H --> I["Reinicia ciclo e memória de extensão"]
    I --> A
```

| Cenário | Verde com tempos padrão |
|:--|:--:|
| Nenhum evento veicular | 10 s |
| Presença ultrassônica no verde | 15 s |
| Entrada IR no verde | 15 s |
| Ambos os sensores acionados | 15 s |
| Solicitação de pedestre | Mínimo de 4 s; transição assim que aplicável |

O pedido de pedestre prevalece sobre a extensão. Os tempos base podem ser alterados no painel web. A contagem de entradas IR é independente da fase; apenas uma entrada durante o verde automático habilita a extensão.

## 5. Aplicação na maquete

Sugestão de montagem para uma base de 60 × 40 cm com PCB de 10 × 6 cm funcionando como o próprio semáforo:

```text
                 CALÇADA
       [HC-SR04]             [PCB / Semáforo]
            ↓                         │
 ┌─────────────────────────────┬───────────────┐
 │  → → →     [carro]   → → → │ faixa         │
 │ - - - - - - - - - - - - -  │ de pedestres  │
 │  ← ← ←     [carro]   ← ← ← │               │
 └─────────────────────────────┴───────────────┘
                  ↑
                 [IR]
                 CALÇADA
```

*Planta esquemática, sem escala. O posicionamento é uma proposta, não uma montagem já validada.*

- Instale o ultrassônico voltado para a lateral ou frente do carrinho, longe de paredes e objetos fixos no feixe.
- Posicione o IR próximo à pista e ajuste o potenciômetro com os carrinhos reais; 3–6 cm é apenas uma referência inicial de ajuste.
- Mantenha os sensores alinhados com a carroceria e teste carrinhos de diferentes cores e formatos.
- Confira a leitura de distância, presença, contagem IR e extensão no painel web.
- Ajuste a velocidade de passagem para que o IR possa confirmar a entrada e a saída. Não exponha o módulo a luz solar direta sem testar sua resposta.

## 6. Roteiro de demonstração

| Teste | Procedimento | Resultado esperado |
|:--|:--|:--|
| Pista livre | Retirar os carrinhos e iniciar um novo ciclo | Verde padrão de 10 s |
| Ultrassônico | Aproximar carrinho a 5–10 cm no verde | Presença e extensão para 15 s |
| Histerese | Após detectar, afastar lentamente até 11–12 cm e depois além de 13 cm | Mantém detecção na faixa intermediária; libera após o filtro ultrapassar o limiar |
| IR | Entrar e permanecer diante do sensor | Apenas uma contagem |
| IR — nova passagem | Retirar, aguardar confirmação de saída e aproximar novamente | Incrementa uma vez |
| Memória de extensão | Detectar no verde e depois retirar veículo | Extensão permanece ativa no ciclo |
| Pedestre | Solicitar travessia durante verde estendido | Prioridade respeitando o mínimo de 4 s |
| Ausência de eco | Apontar ultrassônico para área sem retorno útil | Distância indisponível, sem presença ultrassônica |

Os resultados são expectativas baseadas no código, não medições realizadas na maquete. Consulte [TESTES_MAQUETE.md](TESTES_MAQUETE.md) para a validação física.

## 7. Como explicar na apresentação

**Por que dois sensores?** O HC-SR04 fornece distância; o IR registra entradas numa região específica. São informações complementares, processadas pelo ESP32 para adaptar o sinal.

**Por que dividir o tempo por dois?** Porque o ultrassom percorre ida e volta entre o módulo e o obstáculo.

**Por que não usar um único limiar de distância?** A histerese reduz oscilações de estado próximas à fronteira de detecção.

**Por que detectar a borda do IR?** Para não contar um carrinho parado a cada leitura do loop.

**Por que memorizar a extensão?** Para evitar que o tempo de verde diminua abruptamente quando o veículo deixa a região sensível.

## Referências técnicas

- [Firmware do projeto](../Firmware/Semaforo_Inteligente_ESP32_Firmware.ino)
- [Mapa de GPIOs](Mapa_GPIO.md)
- [Datasheet HC-SR04](https://cdn.sparkfun.com/datasheets/Sensors/Proximity/HCSR04.pdf)
- [Datasheet ESP32-WROOM-32](https://documentation.espressif.com/esp32-wroom-32_datasheet_en.pdf)
