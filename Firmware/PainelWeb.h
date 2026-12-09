#pragma once

const char DASHBOARD_HTML[] PROGMEM = R"SEMAFORO_HTML(
<!doctype html>
<html lang="pt-BR">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Semáforo ESP32 — UFU</title>
  <style>
    :root { font-family: system-ui, sans-serif; color: #e8eef8; background: #101827; }
    * { box-sizing: border-box; }
    body { max-width: 850px; margin: auto; padding: 18px; }
    h1 { font-size: 1.6rem; margin-bottom: 4px; }
    p { line-height: 1.5; }
    .muted { color: #aebbd0; }
    .card { background: #1d2a3d; border: 1px solid #40516a; border-radius: 14px; padding: 18px; margin: 15px 0; }
    .status { font-weight: 700; border-radius: 8px; padding: 10px; background: #50351d; }
    .status.ok { background: #174b39; }
    .lights { display: flex; gap: 14px; align-items: center; margin: 16px 0; }
    .lamp { width: 46px; height: 46px; border-radius: 50%; opacity: .22; border: 2px solid #ddd; }
    .lamp.on { opacity: 1; box-shadow: 0 0 18px currentColor; }
    #red { background: #f04747; color: #f04747; }
    #yellow { background: #f1ce43; color: #f1ce43; }
    #green { background: #48d58c; color: #48d58c; }
    .grid { display: grid; grid-template-columns: repeat(auto-fit, minmax(220px, 1fr)); gap: 10px; }
    button { border: 0; border-radius: 8px; padding: 12px; color: #fff; background: #315d9e; cursor: pointer; font-size: 1rem; }
    button:hover { filter: brightness(1.18); }
    button:disabled { opacity: .5; cursor: wait; }
    input { width: 100%; padding: 10px; margin: 5px 0 12px; border-radius: 6px; border: 1px solid #8290a6; font-size: 1rem; }
    label { display: block; }
    code { background: #0d1624; padding: 2px 5px; }
  </style>
</head>
<body>
  <h1>Semáforo inteligente ESP32</h1>
  <p class="muted">Painel local da placa — revisão 2.3d</p>
  <p id="conexao" class="status" role="status">Conectando à placa...</p>
  <section class="card">
    <h2>Estado atual</h2>
    <div class="lights" aria-label="Luzes do semáforo">
      <span id="red" class="lamp" title="Vermelho"></span>
      <span id="yellow" class="lamp" title="Amarelo"></span>
      <span id="green" class="lamp" title="Verde"></span>
      <strong id="fase">—</strong>
    </div>
    <div class="grid">
      <p>Modo: <strong id="modo">—</strong></p>
      <p>Display: <strong id="display">—</strong></p>
      <p>Distância: <strong id="distancia">—</strong></p>
      <p>Ultrassom: <strong id="ultrassom">—</strong></p>
      <p>Infravermelho: <strong id="infravermelho">—</strong></p>
      <p>Passagens IR: <strong id="passagens">—</strong></p>
      <p>Extensão: <strong id="extensao">—</strong></p>
      <p>Pedestre: <strong id="pedestre">—</strong></p>
      <p>Buzzer: <strong id="buzzer">—</strong></p>
    </div>
  </section>
  <section class="card">
    <h2>Controle</h2>
    <div class="grid">
      <button data-cmd="auto">Automático</button>
      <button data-cmd="pedestre">Solicitar pedestre</button>
      <button data-cmd="verde">Forçar verde</button>
      <button data-cmd="amarelo">Forçar amarelo</button>
      <button data-cmd="vermelho">Forçar vermelho</button>
      <button data-cmd="emergencia">Amarelo piscante</button>
    </div>
  </section>
  <section class="card">
    <h2>Tempos do ciclo automático</h2>
    <form id="tempos">
      <label>Verde (5–30 s)<input id="v" type="number" min="5" max="30" value="10" required></label>
      <label>Amarelo (2–6 s)<input id="a" type="number" min="2" max="6" value="3" required></label>
      <label>Vermelho (5–30 s)<input id="r" type="number" min="5" max="30" value="10" required></label>
      <button type="submit">Salvar tempos</button>
    </form>
  </section>
  <p class="muted">Conecte-se ao Wi-Fi <code>Semaforo-ESP32-UFU</code> e abra <code>http://192.168.4.1</code>. Esta página deve ser aberta pelo endereço da placa.</p>
  <script>
    const $ = id => document.getElementById(id);
    let emConsulta = false;
    async function pedir(caminho) {
      const ctrl = new AbortController();
      const timer = setTimeout(() => ctrl.abort(), 3500);
      try {
        const resposta = await fetch(caminho, { cache: 'no-store', signal: ctrl.signal });
        if (!resposta.ok) throw new Error('HTTP ' + resposta.status);
        return resposta;
      } finally { clearTimeout(timer); }
    }
    function conexao(ok, mensagem) {
      $('conexao').textContent = mensagem;
      $('conexao').classList.toggle('ok', ok);
    }
    async function consultar() {
      if (emConsulta) return;
      emConsulta = true;
      try {
        const dados = await (await pedir('/api/status')).json();
        $('red').classList.toggle('on', !!dados.led_vm);
        $('yellow').classList.toggle('on', !!dados.led_am);
        $('green').classList.toggle('on', !!dados.led_vd);
        $('fase').textContent = dados.estado_str;
        $('modo').textContent = dados.modo_str;
        $('display').textContent = dados.display >= 0 ? dados.display : '—';
        $('distancia').textContent = dados.dist_cm === null ? 'Sem eco' : Number(dados.dist_cm).toFixed(1) + ' cm';
        $('ultrassom').textContent = dados.veic_us ? 'Veículo detectado' : 'Livre';
        $('infravermelho').textContent = dados.veic_ir ? 'Veículo detectado' : 'Livre';
        $('passagens').textContent = dados.passagens_ir;
        $('extensao').textContent = dados.extensao_ativa ? 'Ativa (+5 s)' : 'Inativa';
        $('pedestre').textContent = dados.pedestre_ativo ? 'Solicitado' : 'Aguardando';
        $('buzzer').textContent = dados.buzzer ? 'Ligado' : 'Desligado';
        conexao(true, 'Placa conectada');
      } catch (erro) {
        conexao(false, 'Sem resposta da placa. Confira o Wi-Fi e abra http://192.168.4.1 (' + erro.message + ')');
      } finally { emConsulta = false; }
    }
    document.querySelectorAll('[data-cmd]').forEach(botao => botao.addEventListener('click', async () => {
      botao.disabled = true;
      try {
        await pedir('/api/control?cmd=' + encodeURIComponent(botao.dataset.cmd));
        await consultar();
      } catch (erro) { conexao(false, 'Comando não enviado: ' + erro.message); }
      finally { botao.disabled = false; }
    }));
    $('tempos').addEventListener('submit', async evento => {
      evento.preventDefault();
      const v = Number($('v').value), a = Number($('a').value), r = Number($('r').value);
      if (v < 5 || v > 30 || a < 2 || a > 6 || r < 5 || r > 30) return;
      try {
        await pedir('/api/config?v=' + v + '&a=' + a + '&r=' + r);
        conexao(true, 'Tempos salvos na placa');
      } catch (erro) { conexao(false, 'Tempos não salvos: ' + erro.message); }
    });
    consultar();
    setInterval(consultar, 1000);
  </script>
</body>
</html>

)SEMAFORO_HTML";
