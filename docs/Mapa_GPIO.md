# Mapa de GPIOs — revisão 2.3d

Vista superior da DevKit com a antena para cima e o Micro USB para baixo. Cada coluna da tabela avança da antena para o USB. A numeração U1 é a do símbolo e dos dois soquetes no projeto KiCad. `NC` indica que o pino não é ligado na placa base.

| U1 esq. | Pino na DevKit | Uso | U1 dir. | Pino na DevKit | Uso |
|---:|---|---|---:|---|---|
| 1 | EN | NC, habilitação do ESP32 | 16 | D23 | `SEG_A_CTL` → R4 → DS1.7 |
| 2 | VP / GPIO36 | NC, somente entrada | 17 | D22 | `SEG_B_CTL` → R5 → DS1.6 |
| 3 | VN / GPIO39 | NC, somente entrada | 18 | TX0 / GPIO1 | UART0 da DevKit |
| 4 | D34 | NC, somente entrada | 19 | RX0 / GPIO3 | UART0 da DevKit |
| 5 | D35 | NC, somente entrada | 20 | D21 | `SEG_F_CTL` → R9 → DS1.9 |
| 6 | D32 | `BOT_LOCAL` ← SW1 | 21 | D19 | `SEG_G_CTL` → R10 → DS1.10 |
| 7 | D33 | `US_TRIG` → J2.2 | 22 | D18 | `SEG_E_CTL` → R8 → DS1.1 |
| 8 | D25 | `LED_VM` → R1 → D1 | 23 | D5 | NC, strapping |
| 9 | D26 | `LED_AM` → R2 → D2 | 24 | TX2 / GPIO17 | `SEG_D_CTL` → R7 → DS1.2 |
| 10 | D27 | `LED_VD` → R3 → D3 | 25 | RX2 / GPIO16 | `SEG_C_CTL` → R6 → DS1.4 |
| 11 | D14 | `BUZZ_CTL` → R16 e Q1 | 26 | D4 | `US_ECHO` ← divisor de J2.3 |
| 12 | D12 | NC, strapping | 27 | D2 | NC, strapping |
| 13 | D13 | `IR_OUT` ← J1.2 | 28 | D15 | NC, strapping |
| 14 | GND | Terra comum | 29 | GND | Terra comum |
| 15 | VIN | `+5V_USB` → alimentação de J2, derivada do USB | 30 | 3V3 | Saída de alimentação regulada da DevKit |

- A placa usa 15 GPIOs. SW1 aciona GPIO32 em nível baixo. O rádio Wi-Fi integrado permite controle remoto sem consumir GPIOs adicionais.
- GPIO0 pertence ao circuito de boot da DevKit. GPIO6 a GPIO11 são reservados à flash. GPIO16 e GPIO17 exigem a versão ESP32-WROOM-32 ou WROOM-32E sem PSRAM. GPIO1 e GPIO3 continuam disponíveis à ponte USB–UART da própria DevKit.
- Todos os sinais deste mapa são digitais. A restrição de Wi-Fi ao ADC2 afeta conversões analógicas.

[Pinagem da DevKit de referência](https://cdn.espboards.net/boards/esp32doit-devkit-v1/docs/schematicsforesp32.pdf) · [Funções e restrições de GPIO, Espressif](https://docs.espressif.com/projects/esp-idf/en/v4.4.2/esp32/api-reference/peripherals/gpio.html)

