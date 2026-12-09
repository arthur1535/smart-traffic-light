# Guia de estudo do firmware

## Visão geral
O ESP32 controla três LEDs, um display de um dígito e um buzzer. O HC-SR04 estima presença e o IR conta entradas em uma região da pista. Botão, painel HTTP e Bluetooth solicitam travessia ou selecionam modos. O processamento principal usa `millis()` e subtração de tempos sem esperar cada fase terminar. A leitura `pulseIn` bloqueia até 5 ms por amostra; a inicialização de Wi-Fi pode esperar, e o autoteste contém pequenos `delay`.

## Seções e funções
1. Bibliotecas: `WiFi` cria rede ou acessa roteador; `WebServer` responde HTTP; `ESPmDNS` anuncia nome local; `BluetoothSerial` implementa SPP no ESP32 clássico.
2. GPIOs: constantes vinculam o código às conexões da placa. `pinMode` define entrada ou saída; `digitalRead` lê nível e `digitalWrite` escreve HIGH (alto) ou LOW (baixo). O botão usa pull-up, portanto LOW significa pressionado; o IR também é ativo em LOW.
3. Estados e variáveis: o `enum` identifica fases e modos. `momentoTransicao` é a referência de tempo, `solicitacaoPedestre` guarda o pedido e `extensaoMemorizada` guarda a extensão por ciclo.
4. `acionarDisplay` consulta a tabela de segmentos do cátodo comum, onde HIGH acende; `acionarLeds` seleciona as luzes; `acionarBuzzer` liga o transistor do buzzer. `lerUltrassom` gera TRIG e mede ECHO. `atualizarSensores` trata botão, IR e distância.
5. `gerenciarSemaforo` executa a máquina de estados, mostra o dígito e gera os bipes durante o vermelho. A solicitação de pedestre tem prioridade após 4 s de verde. Uma presença US ou borda IR no verde memoriza uma única extensão de 5 s. A memória é limpa ao iniciar novo ciclo e ao retornar ao automático.
6–8. `PainelWeb.h` contém a página; `gerarJsonStatus` serializa dados; os quatro `handleHttp...` entregam página, estado, comandos e configurações; `processarComando` altera o modo; `verificarComandosBluetooth` interpreta caracteres. A página consulta periodicamente o HTTP e atualiza o conteúdo no navegador. JSON é texto com pares de nomes e valores.
9. `setup` executa uma vez, configura pinos e serviços; `loop` roda repetidamente, atende HTTP e Bluetooth, amostra sensores e executa a máquina de estados. `&&` significa E lógico, `||` significa OU e `!` negação; `if/else` escolhem caminhos, `switch` escolhe o estado.

## GPIOs preservados
| Função | GPIO |
|---|---|
| Vermelho, amarelo, verde | 25, 26, 27 |
| Segmentos A, B, C, D, E, F, G | 23, 22, 16, 17, 18, 21, 19 |
| Botão | 32 |
| Ultrassom TRIG, ECHO | 33, 4 |
| Infravermelho | 13 |
| Buzzer | 14 |

Consulte [Mapa_GPIO.md](Mapa_GPIO.md) para conexões da placa e restrições da DevKit.

## Máquina de estados
```mermaid
flowchart LR
 V[Verde: 10 s, até 15 s com extensão] --> A[Amarelo: 3 s]
 A --> R[Vermelho: 10 s e buzzer]
 R --> V
 P[Pedido pedestre] -->|Após mínimo de 4 s| A
 M[Comandos remoto: manual / emergência] -.-> V
```
Os valores de fase podem ser modificados pelo painel; os números acima são os padrões. O modo manual e o amarelo piscante são acionados por comandos.

## Sensores
```mermaid
flowchart TD
 S[Início da amostra] --> B[Filtrar botão: 40 ms estáveis]
 B --> I[Ler IR ativo em LOW]
 I --> F[Filtrar IR por 40 ms]
 F --> E{Borda de livre para ocupado?}
 E -->|Sim| C[Contar uma passagem e memorizar no verde]
 E -->|Não| U
 C --> U[TRIG 10 µs e pulseIn ECHO até 5000 µs]
 U --> D{Eco recebido?}
 D -->|Não| N[Distância desconhecida e presença liberada]
 D -->|Sim| L[Filtrar distância com peso 0,5]
 L --> H[Histerese: detecta em até 10 cm; libera a partir de 13 cm]
 N --> X[Fim]
 H --> X
```

O filtro IR só conta nova passagem depois da liberação e de outra entrada estável. A velocidade e o posicionamento do carrinho devem ser testados: uma passagem mais curta do que a janela de amostragem e filtragem pode não ser registrada. O potenciômetro ajusta a sensibilidade óptica. Para o ultrassom, primeira medida válida inicializa o filtro; ausência de eco invalida a leitura, não é uma distância zero. Superfícies inclinadas e absorventes podem causar ausência de eco mesmo com objeto presente.

## Fórmulas e exemplos
Velocidade aproximada do som: 343 m/s = 0,0343 cm/µs. A distância de ida é `d = duração × 0,0343 / 2`. Em 10 cm o eco dura aproximadamente 583 µs; em 13 cm, 758 µs. O limite de 5000 µs corresponde a aproximadamente 85,75 cm em condições ideais, suficiente em tempo para 13 cm; alcance real depende do sensor, geometria e ambiente.

Um veículo visto por US no segundo 2 deixa a extensão memorizada: o verde pode durar 15 s mesmo que saia no segundo 3. Se houver pedido no segundo 6, a transição para amarelo ocorre em seguida, sem aplicar a extensão. No segundo 2 o pedido aguarda até completar 4 s. No display de um único dígito, o tempo é arredondado para cima e limitado visualmente a 9; assim 10–15 aparecem como 9, e o painel informa o mesmo dígito físico. O display apagado é representado por −1 na API e traço no painel.

## Mudanças em relação ao original
O original iniciava distância em zero, mantinha uma medida antiga após timeout, usava limiar único de 25 cm e dependia da presença instantânea para estender. Agora há indicação de eco ausente, filtro inicializado corretamente, histerese 10/13 cm, contagem por borda IR e extensão memorizada. O painel separa passagem, presença, extensão e pedido. A compilação e os ensaios físicos são etapas distintas; consulte o roteiro de testes.
