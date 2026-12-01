# Validação da revisão 2.4

## Comparativo com a Revisão 2.3d

| Métrica | Revisão 2.3d | Revisão 2.4 (Compacta) | Ganho |
| --- | ---: | ---: | ---: |
| **Dimensões nominais** | 144,00 × 100,00 mm | **100,00 × 60,00 mm** | −44 mm larg. / −40 mm alt. |
| **Área da placa** | 14.400 mm² (144,0 cm²) | **6.000 mm² (60,0 cm²)** | **−58,3% de área** |
| **Comprimento total de trilhas** | 1373.59 mm | **950.32 mm** | **−30.8%** |
| **Segmentos de trilha (`B.Cu`)** | 166 | **156** | −10 segmentos |
| **Menor folga trilha-a-trilha** | 1.075 mm | **1.135 mm** | **+0.060 mm** |
| **Pontes de fio** | 2 (`W1` 14 mm, `W6` 12 mm) | 2 (`W1` 14 mm, `W6` 12 mm) | Mantidas fora da USB |

## Geometria

- O contorno mede **100,00 × 60,00 mm** entre os pontos (8,00; 10,00) e (108,00; 70,00) mm.
- A placa tem **106 furos** de componentes e jumpers (45 de Ø0,80 mm, 6 de Ø0,90 mm, 49 de Ø1,00 mm e 6 de Ø1,10 mm). Sem furos para parafusos.
- O cobre inferior tem **156 segmentos de trilha** em `B.Cu`. Largura de sinal de 0,85 mm (1,15 mm em `/BUZZ_K`), largura de alimentação (`/+3V3` e `/+5V_USB`) de 1,30 mm e largura dos barramentos explícitos de terra de 1,20 mm e 1,30 mm.
- A folga geral no cobre inferior é de 0,90 mm. Entre trilhas e ao redor da zona de terra, a regra exige 1,00 mm. As exceções se aplicam apenas a ilhas do mesmo componente (`U1`/`DS1` 0,78 mm, `J1`/`J2` 0,83 mm, `D1`–`D3` 0,73 mm, `C2` 0,53 mm).
- A menor folga medida entre trilhas de redes diferentes é de **1.135 mm** (entre `/US_ECHO` e `/GND`).
- A zona de terra em `B.Cu` usa folga de 1,00 mm, espessura mínima de 1,00 mm e contorno contínuo ao redor de toda a placa e sob o ESP32, com recorte livre de cobre sob a antena Wi-Fi (`Antena Wi-Fi / sem cobre`).

## Pontes de fio

| Ponte | Rede | Primeira ilha (X, Y) | Segunda ilha (X, Y) | Vão entre furos | Ligação |
|---|---|---|---|---:|---|
| **W1** | `/+3V3` | (76,20; 50,00) | (76,20; 64,00) | 14,00 mm | `U1.30 e C1.1` ↔ `J1.1, C2.1, BZ1.1, D4.1 e R18.1` |
| **W6** | `/US_TRIG` | (60,00; 38,50) | (60,00; 50,50) | 12,00 mm | `U1.7` ↔ `J2.2` |

## Relatórios

- DRC com **0 violações** (`--severity-all`), **0 pads desconectados** e **0 divergências de footprints**. [Relatório DRC](DRC.rpt).
- ERC com **0 erros e 0 avisos**. [Relatório ERC](ERC.rpt).
- [Relatório de furação](Furacao.rpt).
- [Auditoria dos Gerbers e da furação](CAM.json).
