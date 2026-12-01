# Diagrama de conexões — revisão 2.3d

Ao montar ou reaproveitar um chicote, confira a pinagem pelo quadro abaixo. Solde uma barra fêmea 1×4 em J2 e encaixe nela o sensor HC-SR04, conferindo a ordem dos pinos. Conecte o sensor IR em J1. O botão SW1 aciona o sinal de pedestre pela placa.

```text
Micro USB ──► DevKit U1 ── U1.30, 3V3 ──┬──► BZ1.1 (+)
                                       ├──► J1.1 (Sensor IR)
                                       ├──► C1 e C2 para GND
                                       └──► R18, pull-up do botão
                        ── U1.15, VIN ──┬──► J2.1 (+5V_USB ultrassom)
                                       └──► C4 para GND
U1.14 e U1.29 ── GND comum ──────────────► todos os retornos

GPIO25 ──── R1 470 Ω ──► D1 vermelho ── GND
GPIO26 ──── R2 470 Ω ──► D2 amarelo ── GND
GPIO27 ──── R3 470 Ω ──► D3 verde ──── GND

GPIO14 ── R16 470 Ω ──┬──► Q1 base (pino 2)
                      └── R17 3,3 kΩ ── GND
Q1 emissor (pino 1) ── GND
3V3 ──┬── BZ1 (+)     BZ1 (−) ──┬── Q1 coletor (pino 3)
      └── D4 cátodo   D4 ânodo ──┘

3V3 ── R18 10 kΩ ──┬── GPIO32
                    ├── SW1 normalmente aberto ── GND
                    └── C3 100 nF ──────────────── GND

GPIO33 ──► J2.2 (TRIG ultrassom - soquete fêmea)
J2.3 (ECHO) ── R22 2,2 kΩ ──┬──► GPIO4
                            └── R23 3,3 kΩ ── GND
```

O positivo de C2 (47 µF) fica em 3V3. O Micro USB da DevKit é a entrada para todo o circuito. VIN fornece a tensão derivada do USB a J2.

## Display DS1

Cada segmento acende com o respectivo GPIO em nível alto. Os sete resistores são de 680 Ω.

| Segmento | GPIO | Pad U1 | Resistor | Pino DS1 |
|---|---:|---:|---|---:|
| a | 23 | 16 | R4 | 7 |
| b | 22 | 17 | R5 | 6 |
| c | 16 | 25 | R6 | 4 |
| d | 17 | 24 | R7 | 2 |
| e | 18 | 22 | R8 | 1 |
| f | 21 | 20 | R9 | 9 |
| g | 19 | 21 | R10 | 10 |
| ponto decimal | — | — | — | 5, sem conexão |

Os cátodos comuns (pinos 3 e 8) ligam a GND. Visto de cima com o dígito em pé, a fileira superior vai de 10 a 6 e a inferior de 1 a 5, da esquerda para a direita. O ponto decimal fica embaixo à direita. [Desenho dimensional do SC56-11EWA](https://www.kingbrightusa.com/images/catalog/spec/sc56-11ewa.pdf)

## Conectores

Identifique o pino 1 na PCB e confira a ordem dos sinais do módulo antes de montar o chicote.

| Conector | Pino 1 | Pino 2 | Pino 3 | Pino 4 |
|---|---|---|---|---|
| J1 — Infravermelho | 3V3 | OUT → GPIO13 | GND | — |
| J2 — Ultrassom | 5 V nominal, VIN/USB | TRIG ← GPIO33, 3,3 V | ECHO → divisor → GPIO4 | GND |

- **J1** recebe sensor digital com alimentação e saída de 3,3 V. Se o sensor tiver saída de coletor aberto sem polarização, acrescente um pull-up de 10 kΩ para 3,3 V no chicote.
- **J2** prevê um HC-SR04 de 5 V com entrada TRIG que aceite 3,3 V. Confira a tensão de VIN com o sensor e o nível alto do ECHO no GPIO4. O divisor reduz um pulso ECHO de 5 V a cerca de 3 V. Um ECHO de 3,3 V cai para cerca de 2 V e fica abaixo do nível alto garantido do ESP32. [HC-SR04](https://cdn.sparkfun.com/datasheets/Sensors/Proximity/HCSR04.pdf) · [ESP32-WROOM-32](https://documentation.espressif.com/esp32-wroom-32_datasheet_en.html)

J1 fornece 3,3 V ao sensor IR e J2 recebe a alimentação derivada do USB. Faça as verificações de continuidade antes de conectar os sensores. [Testes de continuidade](Mapeamento_Placa_Ponto_a_Ponto.md#4-testes-de-continuidade-com-multímetro)

