/*
 * ======================================================================================
 * PROJETO: SEMÁFORO INTELIGENTE COM ESP32 DEVKIT V1 (30 PINOS)
 * DISCIPLINA: Circuitos Básicos / Engenharia Elétrica - UFU
 * REVISÃO DE HARDWARE: 2.3d (Placa Face Simples com Sensores HC-SR04, IR e Display 7 Seg)
 * 
 * RECURSOS IMPLEMENTADOS:
 * 1. Controle Semafórico Inteligente (Verde, Amarelo, Vermelho) com FSM não-bloqueante
 * 2. Display de 7 Segmentos (Cátodo Comum) com contagem regressiva em tempo real
 * 3. Buzzer de Acessibilidade Urbana para pedestres (bipes sonoros no sinal vermelho)
 * 4. Botão Físico de Pedestre (SW1) com antirrepique por software (C3 não montado)
 * 5. Sensor Ultrassônico (HC-SR04) para medição de distância e detecção veicular
 * 6. Sensor Óptico Infravermelho (J1 IR) para detecção de passagem de veículos
 * 7. Wi-Fi Dual (Ponto de Acesso Próprio "Semaforo-ESP32-UFU" + Modo Estação)
 * 8. Servidor Web HTTP local (Porta 80) com painel de controle
 * 9. Bluetooth Classic SPP ("Semaforo-ESP32-UFU") para controle via terminal sem fio
 * 10. mDNS ("semaforo.local") para acesso direto pelo navegador no computador
 * ======================================================================================
 */

// WiFi fornece AP/estação; WebServer atende HTTP; ESPmDNS anuncia nome local;
// BluetoothSerial oferece comunicação Bluetooth Classic SPP no ESP32 original.
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <BluetoothSerial.h>

// ======================================================================================
// 1. MAPEAMENTO DE PINOS (REVISÃO DE HARDWARE 2.3d)
// ======================================================================================

// LEDs do Semáforo
const int PIN_LED_VM = 25; // D1 - LED Vermelho
const int PIN_LED_AM = 26; // D2 - LED Amarelo
const int PIN_LED_VD = 27; // D3 - LED Verde

// Display de 7 Segmentos Cátodo Comum (SC56-11EWA)
// HIGH acende o segmento através do resistor de 680 Ω
const int PIN_SEG_A = 23;  // Topo
const int PIN_SEG_B = 22;  // Superior Direito
const int PIN_SEG_C = 16;  // Inferior Direito
const int PIN_SEG_D = 17;  // Base
const int PIN_SEG_E = 18;  // Inferior Esquerdo
const int PIN_SEG_F = 21;  // Superior Esquerdo
const int PIN_SEG_G = 19;  // Barra Central

// Botão de Pedestre (SW1)
const int PIN_BOT_LOCAL = 32; // LOW quando pressionado (pull-up físico R18 10k; C3 não montado)

// Sensor Ultrassônico HC-SR04
const int PIN_US_TRIG = 33;   // Pulso de trigger de 10 µs
const int PIN_US_ECHO = 4;    // Entrada de eco protegida pelo divisor resistivo (3,23V)

// Sensor Infravermelho Digital (J1 IR)
const int PIN_IR_OUT = 13;    // Entrada digital de detecção veicular

// Buzzer de Acessibilidade (BZ1 / Transistor Q1 2N3904)
const int PIN_BUZZ_CTL = 14;  // Controle de áudio via transistor NPN

// ======================================================================================
// 2. CONFIGURAÇÕES DE REDE E CONECTIVIDADE
// ======================================================================================

// Ponto de Acesso (AP) criado pelo ESP32 (Funciona sem precisar de roteador externo)
const char* AP_SSID = "Semaforo-ESP32-UFU";
const char* AP_PASS = "12345678";

// Opcional: Se desejar conectar ao Wi-Fi existente da sua casa/universidade, preencha:
const char* STA_SSID = ""; // Deixe vazio "" para usar somente o Ponto de Acesso
const char* STA_PASS = "";

// Nome mDNS para acesso no navegador do computador: http://semaforo.local
const char* MDNS_NAME = "semaforo";

// Instâncias de Comunicação
BluetoothSerial SerialBT;
WebServer httpServer(80);

// ======================================================================================
// 3. MÁQUINA DE ESTADOS E VARIÁVEIS DO SISTEMA
// ======================================================================================

enum EstadoSemaforo {
  FASE_VERDE,
  FASE_AMARELO,
  FASE_VERMELHO,
  MODO_MANUAL_VERDE,
  MODO_MANUAL_AMARELO,
  MODO_MANUAL_VERMELHO,
  MODO_EMERGENCIA_PISCANTE
};

EstadoSemaforo estadoAtual = FASE_VERDE;
bool modoManual = false;
bool modoEmergencia = false;
bool solicitacaoPedestre = false;

// Parâmetros de Temporização (em milissegundos) configuráveis pela Web / Bluetooth
unsigned long tempoVerde = 10000;    // 10 segundos
unsigned long tempoAmarelo = 3000;   // 3 segundos
unsigned long tempoVermelho = 10000; // 10 segundos

// Controle de tempo não-bloqueante
unsigned long momentoTransicao = 0;
unsigned long ultimoCicloSensores = 0;
unsigned long ultimoBeepBuzzer = 0;
bool estadoBuzzer = false;
bool estadoPiscaEmergencia = false;
unsigned long ultimoPiscaEmergencia = 0;

// Variáveis dos Sensores
// Distância negativa significa que não há medição válida disponível.
const float DISTANCIA_DETECCAO_CM = 10.0f;
const float DISTANCIA_LIBERACAO_CM = 13.0f;
const unsigned long TIMEOUT_ECHO_US = 5000; // Aproximadamente 85,8 cm de ida e volta.
const unsigned long FILTRO_IR_MS = 40;
const unsigned long VERDE_MINIMO_MS = 4000;
const unsigned long EXTENSAO_MS = 5000;
float distanciaUltrassom = -1.0f;
bool extensaoMemorizada = false;
bool leituraBrutaIR = false;
unsigned long mudancaIR = 0;
uint32_t passagensIR = 0;
bool veiculoDetectadoUS = false;
bool veiculoDetectadoIR = false;
bool botaoPressionado = false;
bool leituraAnteriorBotao = false;
unsigned long ultimaMudancaBotao = 0;
const unsigned long TEMPO_ANTIRREPIQUE_MS = 40;
int segundosRestantes = 0;

// Tabela de Segmentos do Display (0 a 9) - Cátodo Comum (HIGH = Aceso)
// Ordem dos bits: {A, B, C, D, E, F, G}
const uint8_t digitos7Seg[10][7] = {
  {1, 1, 1, 1, 1, 1, 0}, // 0
  {0, 1, 1, 0, 0, 0, 0}, // 1
  {1, 1, 0, 1, 1, 0, 1}, // 2
  {1, 1, 1, 1, 0, 0, 1}, // 3
  {0, 1, 1, 0, 0, 1, 1}, // 4
  {1, 0, 1, 1, 0, 1, 1}, // 5
  {1, 0, 1, 1, 1, 1, 1}, // 6
  {1, 1, 1, 0, 0, 0, 0}, // 7
  {1, 1, 1, 1, 1, 1, 1}, // 8
  {1, 1, 1, 1, 0, 1, 1}  // 9
};

// ======================================================================================
// 4. FUNÇÕES DE ACIONAMENTO DO HARDWARE
// ======================================================================================

// Apresenta um dígito ou apaga o display; registra exatamente o valor físico.
int digitoExibido = -1;
// Finalidade: Atualiza segmentos e valor exibido para o painel.
// Parâmetros e retorno: Recebe um dígito de 0 a 9 ou -1 para apagar.
void acionarDisplay(int numero) {
  digitoExibido = numero >= 0 && numero <= 9 ? numero : -1;
  if (numero < 0 || numero > 9) {
    // Apaga o display
    digitalWrite(PIN_SEG_A, LOW);
    digitalWrite(PIN_SEG_B, LOW);
    digitalWrite(PIN_SEG_C, LOW);
    digitalWrite(PIN_SEG_D, LOW);
    digitalWrite(PIN_SEG_E, LOW);
    digitalWrite(PIN_SEG_F, LOW);
    digitalWrite(PIN_SEG_G, LOW);
    return;
  }
  digitalWrite(PIN_SEG_A, digitos7Seg[numero][0]);
  digitalWrite(PIN_SEG_B, digitos7Seg[numero][1]);
  digitalWrite(PIN_SEG_C, digitos7Seg[numero][2]);
  digitalWrite(PIN_SEG_D, digitos7Seg[numero][3]);
  digitalWrite(PIN_SEG_E, digitos7Seg[numero][4]);
  digitalWrite(PIN_SEG_F, digitos7Seg[numero][5]);
  digitalWrite(PIN_SEG_G, digitos7Seg[numero][6]);
}

// Finalidade: Converte os valores lógicos em níveis digitais.
// Parâmetros e retorno: Recebe os estados desejados dos LEDs vermelho, amarelo e verde.
void acionarLeds(bool vm, bool am, bool vd) {
  digitalWrite(PIN_LED_VM, vm ? HIGH : LOW);
  digitalWrite(PIN_LED_AM, am ? HIGH : LOW);
  digitalWrite(PIN_LED_VD, vd ? HIGH : LOW);
}

// Finalidade: Aciona o transistor e mantém o estado informado ao painel.
// Parâmetros e retorno: Recebe verdadeiro para ligar o buzzer.
void acionarBuzzer(bool ligado) {
  estadoBuzzer = ligado;
  digitalWrite(PIN_BUZZ_CTL, ligado ? HIGH : LOW);
}

// O pulso de 10 µs inicia a emissão; pulseIn espera HIGH no ECHO até o timeout.
// Finalidade: Emite TRIG e mede o tempo em HIGH no ECHO.
// Parâmetros e retorno: Não recebe parâmetros; retorna distância em cm ou -1 sem eco.
float lerUltrassom() {
  digitalWrite(PIN_US_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_US_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_US_TRIG, LOW);

  unsigned long duracao = pulseIn(PIN_US_ECHO, HIGH, TIMEOUT_ECHO_US); // Limita a espera por eco a 5 ms
  if (duracao == 0) return -1.0f; // Sem eco: a distância é desconhecida
  return (duracao * 0.0343) / 2.0; // 0,0343 cm/µs; divide por 2 pela ida e volta
}

// Finalidade: Filtra botão e IR, conta bordas e atualiza presença ultrassônica.
// Parâmetros e retorno: Não recebe parâmetros nem retorna valor.
void atualizarSensores() {
  // Aceita a mudança somente após 40 ms estáveis; registra um evento por toque.
  bool leituraAtualBotao = (digitalRead(PIN_BOT_LOCAL) == LOW);
  unsigned long agoraBotao = millis();
  bool novoToque = false;
  if (leituraAtualBotao != leituraAnteriorBotao) {
    ultimaMudancaBotao = agoraBotao;
    leituraAnteriorBotao = leituraAtualBotao;
  }
  if (agoraBotao - ultimaMudancaBotao >= TEMPO_ANTIRREPIQUE_MS &&
      botaoPressionado != leituraAtualBotao) {
    botaoPressionado = leituraAtualBotao;
    novoToque = botaoPressionado;
  }
  if (novoToque && !solicitacaoPedestre) {
    solicitacaoPedestre = true;
    Serial.println("[PEDESTRE] Botão físico acionado! Prioridade solicitada.");
    SerialBT.println("[PEDESTRE] Botão físico acionado! Prioridade solicitada.");
  }

  // O IR ativo em LOW precisa permanecer estável antes de mudar de estado.
  bool irAtual = digitalRead(PIN_IR_OUT) == LOW;
  unsigned long agora = millis();
  if (irAtual != leituraBrutaIR) {
    leituraBrutaIR = irAtual;
    mudancaIR = agora;
  }
  if (agora - mudancaIR >= FILTRO_IR_MS && veiculoDetectadoIR != irAtual) {
    veiculoDetectadoIR = irAtual;
    if (irAtual) { // Apenas a borda de entrada conta; veículo parado conta uma vez.
      ++passagensIR;
      if (!modoManual && !modoEmergencia && estadoAtual == FASE_VERDE)
        extensaoMemorizada = true;
    }
  }

  // Inicializa o filtro com a primeira amostra válida; timeout não é distância zero.
  float d = lerUltrassom();
  if (d < 0) {
    distanciaUltrassom = -1.0f;
    veiculoDetectadoUS = false;
  } else {
    distanciaUltrassom = distanciaUltrassom < 0 ? d : 0.5f * distanciaUltrassom + 0.5f * d;
    if (distanciaUltrassom <= DISTANCIA_DETECCAO_CM) veiculoDetectadoUS = true;
    else if (distanciaUltrassom >= DISTANCIA_LIBERACAO_CM) veiculoDetectadoUS = false;
  }
  if (!modoManual && !modoEmergencia && estadoAtual == FASE_VERDE && veiculoDetectadoUS)
    extensaoMemorizada = true;
}

// ======================================================================================
// 5. LÓGICA DO SEMÁFORO (MÁQUINA DE ESTADOS)
// ======================================================================================

// Finalidade: Executa a máquina de estados e atualiza saídas.
// Parâmetros e retorno: Não recebe parâmetros nem retorna valor.
void gerenciarSemaforo() {
  unsigned long agora = millis();

  // MODO EMERGÊNCIA (Amarelo Piscante)
  if (modoEmergencia) {
    acionarDisplay(-1);
    if (agora - ultimoPiscaEmergencia >= 500) {
      ultimoPiscaEmergencia = agora;
      estadoPiscaEmergencia = !estadoPiscaEmergencia;
      acionarLeds(false, estadoPiscaEmergencia, false);
      acionarBuzzer(false);
    }
    return;
  }

  // MODO MANUAL (Comando direto do PC ou Bluetooth)
  if (modoManual) {
    switch (estadoAtual) {
      case MODO_MANUAL_VERDE:
        acionarLeds(false, false, true);
        acionarDisplay(8); // Mostra símbolo livre ou 8
        acionarBuzzer(false);
        break;
      case MODO_MANUAL_AMARELO:
        acionarLeds(false, true, false);
        acionarDisplay(-1);
        acionarBuzzer(false);
        break;
      case MODO_MANUAL_VERMELHO:
        acionarLeds(true, false, false);
        acionarDisplay(0);
        acionarBuzzer(false);
        break;
      default:
        break;
    }
    return;
  }

  // MODO AUTOMÁTICO INTELIGENTE
  switch (estadoAtual) {
    case FASE_VERDE: {
      acionarLeds(false, false, true);
      acionarBuzzer(false);

      unsigned long decorrido = agora - momentoTransicao;
      unsigned long duracaoEfetiva = tempoVerde;

      // O pedido de pedestre prevalece; aguarda no mínimo quatro segundos.
      if (solicitacaoPedestre) duracaoEfetiva = VERDE_MINIMO_MS;
      else if (extensaoMemorizada) duracaoEfetiva += EXTENSAO_MS;

      if (decorrido >= duracaoEfetiva) {
        estadoAtual = FASE_AMARELO;
        momentoTransicao = agora;
        Serial.println("[SEMAFORO] Transição -> FASE AMARELO");
        SerialBT.println("[SEMAFORO] Transição -> FASE AMARELO");
      } else {
        segundosRestantes = (duracaoEfetiva - decorrido + 999) / 1000;
        acionarDisplay(segundosRestantes <= 9 ? segundosRestantes : 9);
      }
      break;
    }

    case FASE_AMARELO: {
      acionarLeds(false, true, false);
      acionarBuzzer(false);

      unsigned long decorrido = agora - momentoTransicao;
      if (decorrido >= tempoAmarelo) {
        estadoAtual = FASE_VERMELHO;
        momentoTransicao = agora;
        Serial.println("[SEMAFORO] Transição -> FASE VERMELHO (Travessia Pedestre)");
        SerialBT.println("[SEMAFORO] Transição -> FASE VERMELHO (Travessia Pedestre)");
      } else {
        segundosRestantes = (tempoAmarelo - decorrido + 999) / 1000;
        acionarDisplay(segundosRestantes <= 9 ? segundosRestantes : 9);
      }
      break;
    }

    case FASE_VERMELHO: {
      acionarLeds(true, false, false);

      unsigned long decorrido = agora - momentoTransicao;
      if (decorrido >= tempoVermelho) {
        estadoAtual = FASE_VERDE;
        momentoTransicao = agora;
        solicitacaoPedestre = false; // A travessia terminou.
        extensaoMemorizada = false; // Novo ciclo, nova decisão de extensão.
        acionarBuzzer(false);
        Serial.println("[SEMAFORO] Transição -> FASE VERDE");
        SerialBT.println("[SEMAFORO] Transição -> FASE VERDE");
      } else {
        segundosRestantes = (tempoVermelho - decorrido + 999) / 1000;
        acionarDisplay(segundosRestantes <= 9 ? segundosRestantes : 9);

        // Buzzer de Acessibilidade Urbana:
        // Nos últimos 3 segundos: bips rápidos (200 ms)
        // No início da travessia: bips compassados (1 bip a cada 1000 ms)
        unsigned long intervaloBeep = (segundosRestantes <= 3) ? 200 : 1000;
        unsigned long duracaoBeep = (segundosRestantes <= 3) ? 100 : 250;

        if (agora - ultimoBeepBuzzer >= intervaloBeep) {
          ultimoBeepBuzzer = agora;
          estadoBuzzer = true;
          acionarBuzzer(true);
        } else if (estadoBuzzer && (agora - ultimoBeepBuzzer >= duracaoBeep)) {
          estadoBuzzer = false;
          acionarBuzzer(false);
        }
      }
      break;
    }

    default:
      estadoAtual = FASE_VERDE;
      momentoTransicao = agora;
      break;
  }
}

// ======================================================================================
// 6. PÁGINA WEB DASHBOARD (HTML5 + CSS3 + JAVASCRIPT AJAX)
// ======================================================================================

#include "PainelWeb.h"

// ======================================================================================
// 7. SERVIÇOS WEB HTTP & HTTPS (HANDLERS)
// ======================================================================================

// Finalidade: Reúne o estado usado pelo painel HTTP.
// Parâmetros e retorno: Não recebe parâmetros; retorna uma String JSON.
String gerarJsonStatus() {
  String json = "{";
  json += "\"led_vm\":" + String(digitalRead(PIN_LED_VM) == HIGH ? "true" : "false") + ",";
  json += "\"led_am\":" + String(digitalRead(PIN_LED_AM) == HIGH ? "true" : "false") + ",";
  json += "\"led_vd\":" + String(digitalRead(PIN_LED_VD) == HIGH ? "true" : "false") + ",";
  json += "\"display\":" + String(digitoExibido) + ",";
  json += "\"dist_cm\":" + (distanciaUltrassom < 0 ? String("null") : String(distanciaUltrassom, 1)) + ",";
  json += "\"veic_us\":" + String(veiculoDetectadoUS ? "true" : "false") + ",";
  json += "\"veic_ir\":" + String(veiculoDetectadoIR ? "true" : "false") + ",";
  json += "\"passagens_ir\":" + String(passagensIR) + ",";
  json += "\"extensao_ativa\":" + String((estadoAtual == FASE_VERDE && !modoManual && !modoEmergencia && extensaoMemorizada && !solicitacaoPedestre) ? "true" : "false") + ",";
  json += "\"pedestre_ativo\":" + String(solicitacaoPedestre ? "true" : "false") + ",";
  json += "\"buzzer\":" + String(estadoBuzzer ? "true" : "false") + ",";
  json += "\"modo_auto\":" + String((!modoManual && !modoEmergencia) ? "true" : "false") + ",";

  String estStr = modoEmergencia ? "EMERGÊNCIA PISCANTE" : "VERDE";
  if (!modoEmergencia && digitalRead(PIN_LED_VM) == HIGH) estStr = "VERMELHO (TRAVESSIA)";
  else if (!modoEmergencia && digitalRead(PIN_LED_AM) == HIGH) estStr = "AMARELO (ATENÇÃO)";
  json += "\"estado_str\":\"" + estStr + "\",";

  String modoStr = "AUTOMÁTICO INTELIGENTE";
  if (modoEmergencia) modoStr = "ALERTA (PISCANTE)";
  else if (modoManual) modoStr = "CONTROLE MANUAL PC";
  json += "\"modo_str\":\"" + modoStr + "\"";
  json += "}";
  return json;
}

// Finalidade: Altera modos e pedidos recebidos por HTTP ou Bluetooth.
// Parâmetros e retorno: Recebe um comando textual; não retorna valor.
void processarComando(String cmd) {
  cmd.toLowerCase();
  if (cmd == "auto") {
    modoManual = false;
    modoEmergencia = false;
    estadoAtual = FASE_VERDE;
    momentoTransicao = millis();
    extensaoMemorizada = false;
    Serial.println("[CMD] Retornado ao MODO AUTOMÁTICO");
    SerialBT.println("[CMD] Retornado ao MODO AUTOMÁTICO");
  } else if (cmd == "verde") {
    modoManual = true;
    modoEmergencia = false;
    estadoAtual = MODO_MANUAL_VERDE;
    Serial.println("[CMD] Forçado: SINAL VERDE");
    SerialBT.println("[CMD] Forçado: SINAL VERDE");
  } else if (cmd == "amarelo") {
    modoManual = true;
    modoEmergencia = false;
    estadoAtual = MODO_MANUAL_AMARELO;
    Serial.println("[CMD] Forçado: SINAL AMARELO");
    SerialBT.println("[CMD] Forçado: SINAL AMARELO");
  } else if (cmd == "vermelho") {
    modoManual = true;
    modoEmergencia = false;
    estadoAtual = MODO_MANUAL_VERMELHO;
    Serial.println("[CMD] Forçado: SINAL VERMELHO");
    SerialBT.println("[CMD] Forçado: SINAL VERMELHO");
  } else if (cmd == "pedestre") {
    solicitacaoPedestre = true;
    Serial.println("[CMD] Solicitação Remota de Pedestre Ativada!");
    SerialBT.println("[CMD] Solicitação Remota de Pedestre Ativada!");
  } else if (cmd == "emergencia") {
    modoEmergencia = true;
    modoManual = false;
    Serial.println("[CMD] MODO EMERGÊNCIA (Piscante Amarelo)");
    SerialBT.println("[CMD] MODO EMERGÊNCIA (Piscante Amarelo)");
  }
}

// Handler HTTP Port 80
// Finalidade: Entrega o HTML do painel ao navegador.
// Parâmetros e retorno: Não recebe parâmetros nem retorna valor.
void handleHttpRoot() {
  httpServer.send_P(200, "text/html", DASHBOARD_HTML);
}

// Finalidade: Responde à consulta com o JSON atualizado.
// Parâmetros e retorno: Não recebe parâmetros nem retorna valor.
void handleHttpStatus() {
  httpServer.send(200, "application/json", gerarJsonStatus());
}

// Finalidade: Encaminha o argumento cmd ao controle.
// Parâmetros e retorno: Não recebe parâmetros nem retorna valor.
void handleHttpControl() {
  if (httpServer.hasArg("cmd")) {
    processarComando(httpServer.arg("cmd"));
  }
  httpServer.send(200, "text/plain", "OK");
}

// Finalidade: Valida e aplica os tempos enviados pelo painel.
// Parâmetros e retorno: Não recebe parâmetros nem retorna valor.
void handleHttpConfig() {
  if (!httpServer.hasArg("v") || !httpServer.hasArg("a") || !httpServer.hasArg("r")) {
    httpServer.send(400, "text/plain", "Parametros ausentes");
    return;
  }
  long v = httpServer.arg("v").toInt();
  long a = httpServer.arg("a").toInt();
  long r = httpServer.arg("r").toInt();
  if (v < 5 || v > 30 || a < 2 || a > 6 || r < 5 || r > 30) {
    httpServer.send(400, "text/plain", "Tempos invalidos");
    return;
  }
  tempoVerde = v * 1000;
  tempoAmarelo = a * 1000;
  tempoVermelho = r * 1000;
  httpServer.send(200, "text/plain", "CONFIG_OK");
}

// ======================================================================================
// 8. GERENCIAMENTO DE BLUETOOTH SERIAL
// ======================================================================================

// Finalidade: Lê caracteres Bluetooth e os traduz em comandos.
// Parâmetros e retorno: Não recebe parâmetros nem retorna valor.
void verificarComandosBluetooth() {
  if (SerialBT.available()) {
    char c = SerialBT.read();
    switch (c) {
      case 'A': case 'a': processarComando("auto"); break;
      case 'V': case 'v': processarComando("verde"); break;
      case 'M': case 'm': processarComando("amarelo"); break;
      case 'R': case 'r': processarComando("vermelho"); break;
      case 'P': case 'p': processarComando("pedestre"); break;
      case 'E': case 'e': processarComando("emergencia"); break;
      case 'S': case 's':
        SerialBT.println("\n--- STATUS DO SEMAFORO ---");
        SerialBT.printf("Modo: %s | Estado: %s\n", modoManual ? "MANUAL" : (modoEmergencia ? "EMERGENCIA" : "AUTO"), 
                        digitalRead(PIN_LED_VM) ? "VERMELHO" : (digitalRead(PIN_LED_AM) ? "AMARELO" : "VERDE"));
        SerialBT.printf("Contador Display: %d seg\n", segundosRestantes);
        SerialBT.printf("Ultrassom: %.1f cm (Veiculo: %s)\n", distanciaUltrassom, veiculoDetectadoUS ? "SIM" : "NAO");
        SerialBT.printf("Sensor IR: %s\n", veiculoDetectadoIR ? "DETECTADO" : "LIVRE");
        SerialBT.printf("Pedestre Solicitado: %s\n", solicitacaoPedestre ? "SIM" : "NAO");
        SerialBT.println("--------------------------\n");
        break;
      default:
        break;
    }
  }
}

// ======================================================================================
// 9. SETUP & LOOP PRINCIPAL
// ======================================================================================

// Finalidade: Inicializa pinos, comunicações e temporização uma vez.
// Parâmetros e retorno: Não recebe parâmetros nem retorna valor.
void setup() {
  // Inicialização da Serial de Depuração
  Serial.begin(115200);
  delay(500);
  Serial.println("\n=======================================================");
  Serial.println("  INICIALIZANDO SEMÁFORO INTELIGENTE ESP32 (REV 2.3d)  ");
  Serial.println("  Engenharia Elétrica - Universidade Federal de Uberlândia");
  Serial.println("=======================================================");

  // Configuração dos Pinos de Saída (LEDs)
  pinMode(PIN_LED_VM, OUTPUT);
  pinMode(PIN_LED_AM, OUTPUT);
  pinMode(PIN_LED_VD, OUTPUT);
  acionarLeds(false, false, false);

  // Configuração dos Pinos do Display de 7 Segmentos
  pinMode(PIN_SEG_A, OUTPUT);
  pinMode(PIN_SEG_B, OUTPUT);
  pinMode(PIN_SEG_C, OUTPUT);
  pinMode(PIN_SEG_D, OUTPUT);
  pinMode(PIN_SEG_E, OUTPUT);
  pinMode(PIN_SEG_F, OUTPUT);
  pinMode(PIN_SEG_G, OUTPUT);
  acionarDisplay(-1); // Apagado inicialmente

  // Configuração do Buzzer
  pinMode(PIN_BUZZ_CTL, OUTPUT);
  acionarBuzzer(false);

  // Configuração das Entradas
  pinMode(PIN_BOT_LOCAL, INPUT_PULLUP); // Reforça o pull-up físico R18; C3 sem montagem
  pinMode(PIN_IR_OUT, INPUT);
  pinMode(PIN_US_TRIG, OUTPUT);
  pinMode(PIN_US_ECHO, INPUT);

  // Teste Rápido de LEDs e Display no Boot (Diagnóstico de Fábrica)
  Serial.println("[SELF-TEST] Testando periféricos da placa...");
  for (int i = 0; i <= 3; i++) {
    acionarLeds(i == 1, i == 2, i == 3);
    acionarDisplay(i);
    delay(200);
  }
  acionarLeds(false, false, false);
  acionarDisplay(-1);

  // Inicialização do Bluetooth Serial Classic
  Serial.println("[BT] Iniciando Bluetooth Serial SPP...");
  SerialBT.begin("Semaforo-ESP32-UFU");
  Serial.println("[BT] Bluetooth pronto! Nome de pareamento: Semaforo-ESP32-UFU");

  // Configuração do Wi-Fi (Modo AP + STA Híbrido)
  Serial.println("[WIFI] Configurando Ponto de Acesso (AP)...");
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(AP_SSID, AP_PASS);

  IPAddress myAPIP = WiFi.softAPIP();
  Serial.printf("[WIFI] Ponto de Acesso Criado! SSID: %s | Senha: %s\n", AP_SSID, AP_PASS);
  Serial.printf("[WIFI] Painel local: http://%s\n", myAPIP.toString().c_str());

  // Se houver rede local configurada, conecta:
  if (strlen(STA_SSID) > 0) {
    Serial.printf("[WIFI] Conectando a rede local %s...\n", STA_SSID);
    WiFi.begin(STA_SSID, STA_PASS);
    int tentativas = 0;
    while (WiFi.status() != WL_CONNECTED && tentativas < 20) {
      delay(500);
      Serial.print(".");
      tentativas++;
    }
    if (WiFi.status() == WL_CONNECTED) {
      Serial.printf("\n[WIFI] IP STA: http://%s\n", WiFi.localIP().toString().c_str());
    } else {
      Serial.println("\n[WIFI] Tempo esgotado para rede STA. Operando no modo AP.");
    }
  }

  // Inicialização do mDNS (semaforo.local)
  if (MDNS.begin(MDNS_NAME)) {
    Serial.printf("[MDNS] Painel: http://%s.local\n", MDNS_NAME);
  }

  // Inicialização dos Servidores Web
  // 1. Servidor HTTP (Porta 80)
  httpServer.on("/", HTTP_GET, handleHttpRoot);
  httpServer.on("/api/status", HTTP_GET, handleHttpStatus);
  httpServer.on("/api/control", HTTP_GET, handleHttpControl);
  httpServer.on("/api/config", HTTP_GET, handleHttpConfig);
  httpServer.begin();
  Serial.println("[HTTP] Servidor Web padrão ativo na porta 80!");


  // Início do ciclo semafórico
  estadoAtual = FASE_VERDE;
  momentoTransicao = millis();
  Serial.println("\n[SISTEMA] Semáforo em operação contínua!\n");
}

// Finalidade: Atende comunicação, sensores e máquina de estados repetidamente.
// Parâmetros e retorno: Não recebe parâmetros nem retorna valor.
void loop() {
  // Atendimento das requisições HTTP (Porta 80)
  httpServer.handleClient();

  // Atendimento dos comandos via Bluetooth Serial
  verificarComandosBluetooth();

  // Atualização periódica dos sensores (a cada 60 ms para estabilidade de leitura)
  unsigned long agora = millis();
  if (agora - ultimoCicloSensores >= 60) {
    ultimoCicloSensores = agora;
    atualizarSensores();
  }

  // Lógica principal do semáforo e temporização
  gerenciarSemaforo();
}
