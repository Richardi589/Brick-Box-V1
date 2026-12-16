#include "WifiWebServer.h"
#include "InversionConfig.h"

// =====================================================================
//         HTML + CSS + JS интерфейс пульта (поворот на 90 градусов)
// =====================================================================
static const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="ru">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no,viewport-fit=cover">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<meta name="mobile-web-app-capable" content="yes">
<meta name="theme-color" content="#121418">
<title>Brick Box V1</title>
<style>
  *{box-sizing:border-box;user-select:none;-webkit-user-select:none;-webkit-touch-callout:none;-webkit-tap-highlight-color:transparent;touch-action:none;}
  html,body{margin:0;padding:0;width:100%;height:100%;overflow:hidden;background:#121418;color:#fff;font-family:system-ui,sans-serif;}
  #app{
    position:fixed;
    top:0; left:0;
    width:100%; height:100%;
    display:flex;
    flex-direction:column;
    transform-origin:top left;
    overflow:hidden;
  }
  @media (orientation: portrait) {
    #app{
      width:100vh;
      height:100vw;
      transform:rotate(90deg) translateY(-100%);
    }
  }
  header{
    display:flex;
    justify-content:space-between;
    align-items:center;
    padding:6px calc(48px + env(safe-area-inset-bottom, 0px)) 6px calc(14px + env(safe-area-inset-top, 0px));
    background:#1b1f26;
    border-bottom:1px solid #2c323d;
    font-size:14px;
    flex-shrink:0;
    height:44px;
  }
  @media (orientation: landscape) {
    header{
      padding:6px calc(52px + env(safe-area-inset-right, 0px)) 6px calc(16px + env(safe-area-inset-left, 0px));
    }
  }
  .status{display:flex;align-items:center;gap:8px;font-weight:600;white-space:nowrap;}
  .hdr-center{display:flex;align-items:center;gap:10px;}
  .dot{width:10px;height:10px;border-radius:50%;background:#e74c3c;flex-shrink:0;}
  .dot.ok{background:#2ecc71;box-shadow:0 0 8px #2ecc71;}
  .btn-top{background:#2c323d;border:none;color:#fff;padding:6px 12px;border-radius:6px;font-size:13px;white-space:nowrap;}
  .btn-top:active{background:#3d4554;}
  .btn-top{background:#2c323d;border:none;color:#fff;padding:6px 12px;border-radius:6px;font-size:13px;white-space:nowrap;}
  .btn-top:active{background:#3d4554;}
  .btn-top.open{background:#e67e22;border:1px solid #f39c12;color:#fff;}
  .btn-fs{padding:6px 11px;font-size:15px;font-weight:700;background:#344054;border:1px solid #4b5b75;}

   .main{
    flex:1;
    display:flex;
    justify-content:space-between;
    align-items:center;
    padding:8px 46px 4px calc(38px + env(safe-area-inset-top, 0px));
    gap:10px;
  }
  @media (orientation: landscape) {
    .main{
      padding-left:calc(38px + env(safe-area-inset-left, 0px));
    }
  }
  .stick-box{position:relative;width:90px;height:230px;background:#1b1f26;border:2px solid #2f3642;border-radius:24px;display:flex;align-items:center;justify-content:center;flex-shrink:0;}
  .stick-box.horiz{width:230px;height:110px;margin-right:10px;}
  .knob{position:absolute;width:64px;height:64px;border-radius:50%;background:radial-gradient(circle at 30% 30%,#4da3ff,#1d6ed8);box-shadow:0 4px 12px rgba(0,0,0,0.5);pointer-events:none;will-change:transform;}
  .knob.steer{background:radial-gradient(circle at 30% 30%,#ff9f43,#ee5253);}
  .knob.m5mode{background:radial-gradient(circle at 30% 30%,#a55eea,#8854d0);}
  .label{position:absolute;bottom:6px;font-size:11px;color:#8892a0;pointer-events:none;}
  .center-panel{display:flex;flex-direction:column;gap:5px;align-items:center;}
  .row{display:flex;gap:8px;align-items:center;}
  .act-btn{width:64px;height:40px;border-radius:10px;border:1px solid #384150;background:#232832;color:#fff;font-weight:700;font-size:13px;}
  .act-btn:active,.act-btn.active{background:#3498db;border-color:#5dade2;}
  .act-btn.dimmed{opacity:0.35;}
  .gb-panel{display:none;align-items:center;gap:6px;background:#1b1f26;border:1px solid #16a085;border-radius:10px;padding:3px 6px;}
  .gb-btn{width:42px;height:34px;border-radius:8px;border:1px solid #1abc9c;background:#145a4c;color:#fff;font-weight:800;font-size:15px;}
  .gb-btn:active{background:#1abc9c;color:#000;}
  .gb-ind{min-width:68px;text-align:center;font-size:12px;font-weight:700;color:#2ecc71;font-family:monospace;}
  .horn-btn{width:136px;height:34px;border-radius:10px;border:1px solid #d68910;background:#b9770e;color:#fff;font-weight:700;font-size:13px;}
  .horn-btn:active{background:#f39c12;}
  .stop-btn{width:136px;height:36px;border-radius:10px;border:none;background:#c0392b;color:#fff;font-weight:700;font-size:13px;}
  footer{text-align:center;font-size:10px;color:#57606f;padding:2px 0 4px 0;letter-spacing:0.5px;flex-shrink:0;}

  /* Меню настроек со слайдером справа и безопасным отступом от системной панели */
  #cfg{
    display:none;
    position:absolute;
    top:44px; left:0; right:0; bottom:0;
    background:rgba(18,20,24,0.98);
    z-index:20;
    padding:8px 50px 10px 14px;
  }
  .cfg-box{
    display:flex;
    width:100%;
    height:100%;
    max-width:540px;
    margin:0 auto;
    gap:10px;
    overflow:hidden;
  }
  #cfgViewport{
    flex:1;
    height:100%;
    overflow:hidden;
    position:relative;
  }
  #cfgContent{
    will-change:transform;
    padding-bottom:14px;
  }
  #cfgBar{
    width:52px;
    height:100%;
    background:#171b22;
    border:1px solid #343d4d;
    border-radius:14px;
    display:flex;
    flex-direction:column;
    align-items:center;
    justify-content:space-between;
    padding:6px 0;
    flex-shrink:0;
  }
  .bar-btn{
    width:40px;
    height:32px;
    border-radius:8px;
    border:1px solid #3d4756;
    background:#252b36;
    color:#fff;
    font-size:15px;
    font-weight:700;
    display:flex;
    align-items:center;
    justify-content:center;
    flex-shrink:0;
  }
  .bar-btn:active{background:#3498db;}
  #cfgTrack{
    position:relative;
    width:44px;
    flex:1;
    margin:6px 0;
    display:flex;
    justify-content:center;
    align-items:stretch;
  }
  #cfgRail{
    width:12px;
    height:100%;
    background:#232832;
    border-radius:6px;
    border:1px solid #3a4352;
    pointer-events:none;
  }
  #cfgThumb{
    position:absolute;
    left:5px;
    top:0;
    width:34px;
    height:48px;
    border-radius:17px;
    background:linear-gradient(180deg,#54a8ff,#1d6ed8);
    border:2px solid #99ccff;
    box-shadow:0 2px 8px rgba(0,0,0,0.7);
    pointer-events:none;
    will-change:transform;
  }

  .cfg-grid{display:grid;grid-template-columns:repeat(2,1fr);gap:8px;width:100%;}
  .chk{display:flex;align-items:center;gap:10px;background:#1b1f26;padding:10px 12px;border-radius:10px;font-size:13px;}
  .chk.wide{grid-column:span 2;background:#222731;border:1px solid #343d4d;}
  input[type=checkbox]{width:20px;height:20px;}
  .ang-btn{width:64px;height:42px;border-radius:10px;border:1px solid #384150;background:#232832;color:#fff;font-weight:700;font-size:13px;}
  .ang-btn.active{background:#2ecc71;border-color:#58d68d;color:#000;}
  .ang-btn.custom{background:#f39c12;border-color:#f5b041;color:#000;}
  .ang-input{width:80px;padding:6px;border-radius:8px;border:1px solid #384150;background:#0e1116;color:#fff;font-size:14px;user-select:text;-webkit-user-select:text;}
  .ang-input.custom{border-color:#f39c12;}
  .ang-cur{font-size:11px;color:#8892a0;}
  .zero-btn{width:100%;height:42px;border-radius:10px;border:1px solid #2980b9;background:#1f618d;color:#fff;font-weight:700;font-size:13px;}
  .zero-btn:active{background:#3498db;}
  .zero-btn.done{background:#27ae60;border-color:#2ecc71;}
</style>
</head>
<body>
<div id="app">
  <header>
    <div class="status"><span class="dot" id="dot"></span><span id="st">Подключение...</span></div>
    <div class="hdr-center">
      <div id="vals" style="font-family:monospace;color:#9aa4b2;">T:0 S:0</div>
      <button class="btn-top" id="btnCfg" onclick="toggleCfg()">⚙ Настройки</button>
      <button class="btn-top btn-fs" onclick="toggleFS()" title="На весь экран">⛶</button>
    </div>
  </header>

  <div class="main">
    <div class="stick-box" id="stickT">
      <div class="knob" id="knobT"></div>
      <div class="label">ГАЗ / НАЗАД</div>
    </div>

    <div class="center-panel">
      <div class="gb-panel" id="gbPanel">
        <button class="gb-btn" onclick="send('G-1')">◀</button>
        <div class="gb-ind" id="gbInd">П1 (0°)</div>
        <button class="gb-btn" onclick="send('G1')">▶</button>
      </div>
      <div class="row">
        <button class="act-btn" data-cmd="A100" data-rel="A0">M3 +</button>
        <button class="act-btn" data-cmd="B100" data-rel="B0">M4 +</button>
      </div>
      <div class="row">
        <button class="act-btn" data-cmd="A-100" data-rel="A0">M3 -</button>
        <button class="act-btn" data-cmd="B-100" data-rel="B0">M4 -</button>
      </div>
      <div class="row">
        <button class="act-btn m5-btn" data-cmd="P-100" data-rel="P0">↺ M5</button>
        <button class="act-btn m5-btn" data-cmd="P100" data-rel="P0">M5 ↻</button>
      </div>
      <button class="horn-btn" onclick="send('H')">🔊 БИП-БИП</button>
      <button class="stop-btn" onclick="send('R')">СТОП (R)</button>
    </div>

    <div class="stick-box horiz" id="stickS">
      <div class="knob steer" id="knobS"></div>
      <div class="label" id="lblSteer">РУЛЬ (SERVO)</div>
    </div>
  </div>

  <footer>Brick Box V1 • ESP32-S3 5CH + 2 GeekServo Controller</footer>

  <div id="cfg">
    <div class="cfg-box">
      <div id="cfgViewport">
        <div id="cfgContent">
          <div class="cfg-grid">
            <div class="chk wide" style="flex-direction:column;align-items:stretch;gap:8px;border-color:#16a085;">
              <label style="display:flex;align-items:center;gap:10px;font-weight:700;color:#2ecc71;">
                <input type="checkbox" id="chkGb" onchange="toggleGearbox(this.checked)">
                Режим КПП для GeekServo 2 (пошагово)
              </label>
              <div id="gbStepRow" style="display:flex;align-items:center;gap:8px;">
                <span style="font-size:12px;color:#9aa4b2;">Шаг:</span>
                <button class="ang-btn" id="gbs_45" onclick="setGbStep(45)">45° (5 поз)</button>
                <button class="ang-btn" id="gbs_90" onclick="setGbStep(90)">90° (3 поз)</button>
              </div>
              <div style="font-size:11px;color:#8892a0;">При включении встаёт в Позицию 1 (0° / Нейтраль). Кнопки ◀ / ▶ на главном экране или крестовина ◀ / ▶ на геймпаде.</div>
            </div>

            <div class="chk wide" style="flex-direction:column;align-items:stretch;gap:8px;">
              <b>Центровка GeekServo (0° / 1500 мкс)</b>
              <div class="row" style="display:flex;gap:8px;">
                <button class="zero-btn" id="btnZero1" onclick="centerServo(1)">🎯 Центр Серво 1</button>
                <button class="zero-btn" id="btnZero2" onclick="centerServo(2)">🎯 Центр Серво 2</button>
              </div>
              <button class="zero-btn" id="btnZeroAll" onclick="centerServo(0)">🎯 Установить оба в 0 (1500 мкс)</button>
            </div>

            <div class="chk wide" style="flex-direction:column;align-items:stretch;gap:10px;">
              <b>Угол GeekServo 1</b>
              <div class="row" style="display:flex;gap:6px;">
                <button class="ang-btn" id="a1_45"  onclick="setAngle(1,45)">45°</button>
                <button class="ang-btn" id="a1_90"  onclick="setAngle(1,90)">90°</button>
                <button class="ang-btn" id="a1_180" onclick="setAngle(1,180)">180°</button>
              </div>
              <div style="display:flex;align-items:center;gap:8px;">
                <span>Своё значение:</span>
                <input type="number" id="ang1" min="10" max="180" step="1" value="90"
                       class="ang-input"
                       oninput="onCustomInput(1, this.value)"
                       onchange="setAngle(1, this.value)">
                <span>°</span>
              </div>
              <div class="ang-cur">Текущий: <b id="cur1">—</b>°</div>
            </div>

            <div class="chk wide" id="blkAngle2" style="flex-direction:column;align-items:stretch;gap:10px;">
              <b>Угол GeekServo 2 (обычный режим)</b>
              <div class="row" style="display:flex;gap:6px;">
                <button class="ang-btn" id="a2_45"  onclick="setAngle(2,45)">45°</button>
                <button class="ang-btn" id="a2_90"  onclick="setAngle(2,90)">90°</button>
                <button class="ang-btn" id="a2_180" onclick="setAngle(2,180)">180°</button>
              </div>
              <div style="display:flex;align-items:center;gap:8px;">
                <span>Своё значение:</span>
                <input type="number" id="ang2" min="10" max="180" step="1" value="90"
                       class="ang-input"
                       oninput="onCustomInput(2, this.value)"
                       onchange="setAngle(2, this.value)">
                <span>°</span>
              </div>
              <div class="ang-cur">Текущий: <b id="cur2">—</b>°</div>
            </div>

            <label class="chk wide"><input type="checkbox" id="chkSwap" onchange="toggleStickMode(this.checked)">Поменять Левый и Правый стик местами (GeekServo ↔ MK/Lego Servo)</label>
            <label class="chk"><input type="checkbox" onchange="send('I1'+(this.checked?1:0))">Инверсия M1</label>
            <label class="chk"><input type="checkbox" onchange="send('I2'+(this.checked?1:0))">Инверсия M2</label>
            <label class="chk"><input type="checkbox" onchange="send('I3'+(this.checked?1:0))">Инверсия M3</label>
            <label class="chk"><input type="checkbox" onchange="send('I4'+(this.checked?1:0))">Инверсия M4</label>
            <label class="chk"><input type="checkbox" onchange="send('I5'+(this.checked?1:0))">Инверсия M5</label>
            <label class="chk"><input type="checkbox" onchange="send('Ig'+(this.checked?1:0))">Инверсия Серво 1</label>
            <label class="chk"><input type="checkbox" onchange="send('IG'+(this.checked?1:0))">Инверсия Серво 2</label>
            <label class="chk"><input type="checkbox" onchange="send('D'+(this.checked?1:0))">Режим ALT (4x4)</label>
          </div>
        </div>
      </div>

      <div id="cfgBar">
        <button class="bar-btn" onclick="stepCfgScroll(-120)">▲</button>
        <div id="cfgTrack">
          <div id="cfgRail"></div>
          <div id="cfgThumb"></div>
        </div>
        <button class="bar-btn" onclick="stepCfgScroll(120)">▼</button>
      </div>
    </div>
  </div>
</div>

<script>
let ws, tVal=0, sVal=0, lastSentT=0, lastSentS=0, lastSendTime=0;
const dot=document.getElementById('dot'), st=document.getElementById('st'), vals=document.getElementById('vals');

function isPortrait(){
  return window.innerHeight > window.innerWidth;
}

/* Автоматическая подгонка под реальную видимую область экрана */
function syncViewportSize(){
  const app = document.getElementById('app');
  const vw = window.visualViewport ? window.visualViewport.width : window.innerWidth;
  const vh = window.visualViewport ? window.visualViewport.height : window.innerHeight;
  if(isPortrait()){
    app.style.width = vh + 'px';
    app.style.height = vw + 'px';
  } else {
    app.style.width = vw + 'px';
    app.style.height = vh + 'px';
  }
  if(document.getElementById('cfg').style.display === 'block'){
    applyCfgOffset(cfgOffset);
  }
}

window.addEventListener('resize', syncViewportSize);
window.addEventListener('orientationchange', ()=> setTimeout(syncViewportSize, 120));
if(window.visualViewport){
  window.visualViewport.addEventListener('resize', syncViewportSize);
}

function toggleFS(){
  const el = document.documentElement;
  if(!document.fullscreenElement && !document.webkitFullscreenElement){
    if(el.requestFullscreen) el.requestFullscreen().catch(()=>{});
    else if(el.webkitRequestFullscreen) el.webkitRequestFullscreen();
  } else {
    if(document.exitFullscreen) document.exitFullscreen().catch(()=>{});
    else if(document.webkitExitFullscreen) document.webkitExitFullscreen();
  }
  setTimeout(syncViewportSize, 150);
}

function applyGearboxUI(enabled, stepDeg){
  document.getElementById('chkGb').checked = enabled;
  document.getElementById('gbPanel').style.display = enabled ? 'flex' : 'none';
  document.getElementById('blkAngle2').style.opacity = enabled ? '0.45' : '1';
  [45,90].forEach(v=>{
    const b = document.getElementById('gbs_'+v);
    if(b) b.classList.toggle('active', v === stepDeg);
  });
}

function toggleGearbox(on){
  send('M' + (on ? '1' : '0'));
  const step = document.getElementById('gbs_45').classList.contains('active') ? 45 : 90;
  applyGearboxUI(on, step);
}

function setGbStep(deg){
  send('K' + deg);
  const on = document.getElementById('chkGb').checked;
  applyGearboxUI(on, deg);
}

function centerServo(which){
  sVal = 0;
  lastSentS = 0;
  const knob = document.getElementById('knobS');
  if(knob) knob.style.transform = 'translate3d(0px, 0px, 0)';
  send('Z' + which);

  const btnId = (which === 1) ? 'btnZero1' : (which === 2 ? 'btnZero2' : 'btnZeroAll');
  const btn = document.getElementById(btnId);
  if(btn){
    const oldText = btn.textContent;
    btn.classList.add('done');
    btn.textContent = '✓ Установлено в 0';
    setTimeout(()=>{
      btn.classList.remove('done');
      btn.textContent = oldText;
    }, 1000);
  }
}

function highlightAngle(servo, deg){
  [45,90,180].forEach(v=>{
    const b = document.getElementById('a'+servo+'_'+v);
    if(b){ b.classList.remove('active'); b.classList.remove('custom'); }
  });
  const inp = document.getElementById('ang'+servo);
  if(inp) inp.classList.remove('custom');

  if([45,90,180].includes(deg)){
    const b = document.getElementById('a'+servo+'_'+deg);
    if(b) b.classList.add('active');
  } else {
    if(inp) inp.classList.add('custom');
  }
  const cur = document.getElementById('cur'+servo);
  if(cur) cur.textContent = deg;
  if(inp) inp.value = deg;
}

function setAngle(servo, deg){
  deg = Math.max(10, Math.min(180, parseInt(deg) || 90));
  send((servo === 1 ? 'x' : 'X') + deg);
  highlightAngle(servo, deg);
}

function markCustom(servo){
  [45,90,180].forEach(v=>{
    const b = document.getElementById('a'+servo+'_'+v);
    if(b){ b.classList.remove('active'); b.classList.remove('custom'); }
  });
  const inp = document.getElementById('ang'+servo);
  if(inp) inp.classList.add('custom');
}

function onCustomInput(servo, val){
  markCustom(servo);
  const deg = parseInt(val);
  if(!isNaN(deg) && deg >= 10 && deg <= 180){
    send((servo === 1 ? 'x' : 'X') + deg);
    const cur = document.getElementById('cur'+servo);
    if(cur) cur.textContent = deg;
  }
}

function toggleStickMode(isM5){
  send('Is' + (isM5 ? '1' : '0'));
  const lbl = document.getElementById('lblSteer');
  const knob = document.getElementById('knobS');
  lbl.textContent = isM5 ? 'M5 (ПОВОРОТ)' : 'РУЛЬ (SERVO)';
  if(isM5) knob.classList.add('m5mode');
  else     knob.classList.remove('m5mode');
  document.querySelectorAll('.m5-btn').forEach(b=>{
    if(isM5) b.classList.add('dimmed');
    else     b.classList.remove('dimmed');
  });
}

function send(msg){
  if(ws && ws.readyState===1 && ws.bufferedAmount < 64){
    ws.send(msg);
    lastSendTime = performance.now();
  }
}

function connect(){
  ws = new WebSocket('ws://'+location.hostname+':81/');
  ws.onopen = ()=>{
    dot.classList.add('ok');
    st.textContent='Brick Box V1';
    send('Q');
  };
  ws.onclose = ()=>{
    dot.classList.remove('ok');
    st.textContent='Переподключение...';
    setTimeout(connect,1000);
  };
  ws.onmessage = (ev)=>{
    const m = ev.data;
    if(m[0] === 'x' && m.length > 1){
      highlightAngle(1, parseInt(m.substring(1)));
    } else if(m[0] === 'X' && m.length > 1){
      highlightAngle(2, parseInt(m.substring(1)));
    } else if(m[0] === 'M' && m.length > 1){
      const parts = m.substring(1).split(',');
      const en = (parts[0] === '1');
      const stDeg = parseInt(parts[1]) || 90;
      applyGearboxUI(en, stDeg);
    } else if(m[0] === 'G' && m.length > 1){
      const parts = m.substring(1).split(',');
      const idx = parseInt(parts[0]) || 0;
      const deg = parseInt(parts[2]) || 90;
      document.getElementById('gbInd').textContent = 'П' + (idx + 1) + ' (' + (idx * deg) + '°)';
    }
  };
}
connect();

function syncJoy(force){
  const now = performance.now();
  if(!force && tVal===lastSentT && sVal===lastSentS) return;
  if(!force && (now - lastSendTime) < 35) return;
  lastSentT = tVal;
  lastSentS = sVal;
  send('J'+tVal+','+sVal);
  vals.textContent = 'T:'+tVal+' S:'+sVal;
}

setInterval(()=>{
  if(performance.now() - lastSendTime > 350){
    send('J'+tVal+','+sVal);
  }
}, 400);

function bindStick(boxId, knobId, axis){
  const box=document.getElementById(boxId), knob=document.getElementById(knobId);
  let touchId=null;
  const maxD = 58;

  function update(clientX, clientY){
    const r = box.getBoundingClientRect();
    const cx = r.left + r.width/2, cy = r.top + r.height/2;
    let rawX = clientX - cx, rawY = clientY - cy;
    let dx = rawX, dy = rawY;
    if(isPortrait()){
      dx = rawY;
      dy = -rawX;
    }
    if(axis==='y'){
      dy = Math.max(-maxD, Math.min(maxD, dy));
      knob.style.transform = `translate3d(0px, ${dy}px, 0)`;
      tVal = Math.round((-dy / maxD) * 100);
    } else {
      dx = Math.max(-maxD, Math.min(maxD, dx));
      knob.style.transform = `translate3d(${dx}px, 0px, 0)`;
      sVal = Math.round((dx / maxD) * 100);
    }
    syncJoy(false);
  }

  function reset(){
    touchId = null;
    knob.style.transform = 'translate3d(0px, 0px, 0)';
    if(axis==='y') tVal = 0;
    else           sVal = 0;
    syncJoy(true);
  }

  box.addEventListener('touchstart', e=>{
    e.preventDefault();
    if(touchId===null){
      const t=e.changedTouches[0];
      touchId=t.identifier;
      update(t.clientX, t.clientY);
    }
  });
  box.addEventListener('touchmove', e=>{
    e.preventDefault();
    for(let t of e.changedTouches) if(t.identifier===touchId) update(t.clientX, t.clientY);
  });
  box.addEventListener('touchend', e=>{
    for(let t of e.changedTouches) if(t.identifier===touchId) reset();
  });
  box.addEventListener('touchcancel', reset);
}

bindStick('stickT','knobT','y');
bindStick('stickS','knobS','x');

document.querySelectorAll('.act-btn').forEach(b=>{
  const press = e=>{ e.preventDefault(); b.classList.add('active'); send(b.dataset.cmd); };
  const rel   = e=>{ e.preventDefault(); b.classList.remove('active'); send(b.dataset.rel); };
  b.addEventListener('touchstart', press);
  b.addEventListener('touchend', rel);
  b.addEventListener('mousedown', press);
  b.addEventListener('mouseup', rel);
});

/* Надёжная прокрутка настроек с правильной осью при rotate(90deg) */
const cfgViewport = document.getElementById('cfgViewport');
const cfgContent  = document.getElementById('cfgContent');
const cfgTrack    = document.getElementById('cfgTrack');
const cfgThumb    = document.getElementById('cfgThumb');
let cfgOffset = 0;
let trackTouchId = null;
let contentTouchId = null;
let dragStartCoord = 0;
let dragStartOffset = 0;

function getMaxCfgOffset(){
  return Math.max(0, cfgContent.offsetHeight - cfgViewport.offsetHeight);
}

function applyCfgOffset(newOffset){
  const maxOff = getMaxCfgOffset();
  cfgOffset = Math.max(0, Math.min(maxOff, newOffset));
  cfgContent.style.transform = `translate3d(0px, ${-cfgOffset}px, 0)`;

  const travel = cfgTrack.offsetHeight - cfgThumb.offsetHeight;
  const y = (maxOff > 0 && travel > 0) ? (cfgOffset / maxOff) * travel : 0;
  cfgThumb.style.transform = `translate3d(0px, ${y}px, 0)`;
}

function stepCfgScroll(delta){
  applyCfgOffset(cfgOffset + delta);
}

/* В портретном режиме #app повёрнут на 90° по часовой стрелке:
   - локальная ось Y (сверху вниз по слайдеру) направлена по экранной оси X СПРАВА НАЛЕВО (r.right -> r.left).
   - при свайпе списка вверх-вниз (вдоль длинной стороны телефона) палец движется по экранной оси X. */
function moveTrackFromTouch(clientX, clientY){
  const r = cfgTrack.getBoundingClientRect();
  const thumbH = cfgThumb.offsetHeight;
  let pos, travel;

  if(isPortrait()){
    travel = r.width - thumbH;
    pos = (r.right - clientX) - thumbH / 2;
  } else {
    travel = r.height - thumbH;
    pos = (clientY - r.top) - thumbH / 2;
  }

  pos = Math.max(0, Math.min(travel, pos));
  const ratio = travel > 0 ? (pos / travel) : 0;
  applyCfgOffset(ratio * getMaxCfgOffset());
}

cfgTrack.addEventListener('touchstart', e=>{
  e.preventDefault();
  e.stopPropagation();
  if(trackTouchId === null){
    const t = e.changedTouches[0];
    trackTouchId = t.identifier;
    moveTrackFromTouch(t.clientX, t.clientY);
  }
}, {passive:false});

cfgTrack.addEventListener('touchmove', e=>{
  e.preventDefault();
  e.stopPropagation();
  for(let t of e.changedTouches){
    if(t.identifier === trackTouchId){
      moveTrackFromTouch(t.clientX, t.clientY);
    }
  }
}, {passive:false});

cfgTrack.addEventListener('touchend', e=>{
  for(let t of e.changedTouches){
    if(t.identifier === trackTouchId) trackTouchId = null;
  }
});
cfgTrack.addEventListener('touchcancel', ()=>{ trackTouchId = null; });

let mouseDownTrack = false;
cfgTrack.addEventListener('mousedown', e=>{
  e.preventDefault();
  mouseDownTrack = true;
  moveTrackFromTouch(e.clientX, e.clientY);
});
window.addEventListener('mousemove', e=>{
  if(mouseDownTrack) moveTrackFromTouch(e.clientX, e.clientY);
});
window.addEventListener('mouseup', ()=>{ mouseDownTrack = false; });

cfgViewport.addEventListener('touchstart', e=>{
  if(['INPUT','BUTTON'].includes(e.target.tagName)) return;
  if(contentTouchId === null){
    const t = e.changedTouches[0];
    contentTouchId = t.identifier;
    dragStartCoord = isPortrait() ? t.clientX : t.clientY;
    dragStartOffset = cfgOffset;
  }
}, {passive:false});

cfgViewport.addEventListener('touchmove', e=>{
  for(let t of e.changedTouches){
    if(t.identifier === contentTouchId){
      e.preventDefault();
      const curCoord = isPortrait() ? t.clientX : t.clientY;
      const delta = isPortrait() ? (curCoord - dragStartCoord) : (dragStartCoord - curCoord);
      applyCfgOffset(dragStartOffset + delta);
    }
  }
}, {passive:false});

cfgViewport.addEventListener('touchend', e=>{
  for(let t of e.changedTouches){
    if(t.identifier === contentTouchId) contentTouchId = null;
  }
});
cfgViewport.addEventListener('touchcancel', ()=>{ contentTouchId = null; });

function toggleCfg(){
  const c=document.getElementById('cfg');
  const btn=document.getElementById('btnCfg');
  const open = (c.style.display!=='block');
  c.style.display = open ? 'block' : 'none';
  if(btn) btn.classList.toggle('open', open);
  if(open){
    syncViewportSize();
    requestAnimationFrame(()=> applyCfgOffset(cfgOffset));
  }
}

syncViewportSize();
</script>
</body>
</html>
)rawliteral";

// =====================================================================
//                    Инициализация Wi-Fi + WebServer + WS
// =====================================================================

void WifiWebServer::begin(const char* ssid, const char* password) {
    WiFi.mode(WIFI_AP);
    WiFi.setSleep(false);
    WiFi.softAP(ssid, password, 1, 0, 1);
    delay(100);

    IPAddress apIP = WiFi.softAPIP();
    dns_.start(53, "*", apIP);

    http_.on("/", [this]() {
        http_.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
        http_.send_P(200, "text/html", INDEX_HTML);
    });

    http_.on("/generate_204", [this]() {
        http_.send(204, "text/plain", "");
    });
    http_.on("/gen_204", [this]() {
        http_.send(204, "text/plain", "");
    });
    http_.on("/hotspot-detect.html", [this]() {
        http_.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
        http_.send_P(200, "text/html", INDEX_HTML);
    });
    http_.on("/connecttest.txt", [this]() {
        http_.send(200, "text/plain", "Microsoft Connect Test");
    });

    http_.onNotFound([this]() {
        http_.sendHeader("Location", "http://192.168.4.1/", true);
        http_.send(302, "text/plain", "");
    });
    http_.begin();

    ws_.begin();
    ws_.onEvent([this](uint8_t num, WStype_t type, uint8_t* payload, size_t length) {
        this->onWsEvent(num, type, payload, length);
    });
}

void WifiWebServer::loop() {
    ws_.loop();
    if (clientCount_ == 0) {
        dns_.processNextRequest();
    }
    http_.handleClient();
}

void WifiWebServer::sendGearState(uint8_t stepIdx, uint8_t maxSteps, uint8_t stepDeg) {
    if (clientCount_ > 0) {
        ws_.sendTXT(0, "G" + String(stepIdx) + "," + String(maxSteps) + "," + String(stepDeg));
    }
}

void WifiWebServer::onWsEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length) {
    (void)num;
    switch (type) {
        case WStype_CONNECTED: {
            if (clientCount_ >= 1) {
                ws_.disconnect(num);
                break;
            }
            clientCount_++;
            state.lastUpdate = millis();
            break;
        }

        case WStype_DISCONNECTED:
            if (clientCount_ > 0) clientCount_--;
            if (clientCount_ == 0) {
                state.throttle = state.steer = state.aux1 = state.aux2 = state.spotTurn = 0;
                state.horn = false;
            }
            break;

        case WStype_TEXT: {
            String msg;
            msg.reserve(length);
            for (size_t i = 0; i < length; ++i) {
                msg += (char)payload[i];
            }
            handleLine(msg);
            break;
        }

        default:
            break;
    }
}

void WifiWebServer::handleLine(const String& line) {
    if (line.isEmpty()) return;
    state.lastUpdate = millis();

    char c = line[0];

    auto clamp100 = [](long x) -> int8_t {
        if (x >  100) x =  100;
        if (x < -100) x = -100;
        return (int8_t)x;
    };

    if (c == 'J') {
        int comma = line.indexOf(',');
        if (comma > 1) {
            long t = line.substring(1, comma).toInt();
            long s = line.substring(comma + 1).toInt();
            state.throttle = clamp100(t);
            state.steer    = clamp100(s);
        }
        return;
    }

    long v = (line.length() > 1) ? line.substring(1).toInt() : 0;

    switch (c) {
        case 'T': state.throttle = clamp100(v); break;
        case 'S': state.steer    = clamp100(v); break;
        case 'A': state.aux1     = clamp100(v); break;
        case 'B': state.aux2     = clamp100(v); break;
        case 'P': state.spotTurn = clamp100(v); break;
        case 'D': state.driveAlt = (v != 0);    break;
        case 'H': state.horn     = true;        break;

        case 'Z': // Центровка серв в 0 (1500 мкс): Z1 = Серво 1, Z2 = Серво 2, Z0 = оба
            state.steer = 0;
            if (v == 1)      state.centerServo1 = true;
            else if (v == 2) state.centerServo2 = true;
            else {
                state.centerServo1 = true;
                state.centerServo2 = true;
            }
            break;

        case 'M': // Включение / выключение режима КПП на Серво 2
            inv.geek2Gearbox = (v != 0);
            if (inv.geek2Gearbox) resetGearboxToNeutral();
            saveSettings();
            break;

        case 'K': // Шаг КПП (45 или 90 градусов)
            if (v == 45 || v == 90) {
                inv.gearboxStep = (uint8_t)v;
                resetGearboxToNeutral();
                saveSettings();
            }
            break;

        case 'G': // Переключение передачи: G1 (+1 вправо) или G-1 (-1 влево)
            if (v > 0)      state.gearDelta =  1;
            else if (v < 0) state.gearDelta = -1;
            break;

        case 'I': {
            if (line.length() >= 3) {
                char what = line[1];
                bool on   = (line[2] == '1');
                switch (what) {
                    case '1': state.invM1   = on; break;
                    case '2': state.invM2   = on; break;
                    case '3': state.invM3   = on; break;
                    case '4': state.invM4   = on; break;
                    case '5': state.invM5   = on; break;
                    case 'g': state.geek1   = on; break;
                    case 'G': state.geek2   = on; break;
                    case 's': state.swapped = on; break;
                }
            }
            break;
        }

        case 'Q':
            ws_.sendTXT(0, "x" + String(inv.servoAngle1));
            ws_.sendTXT(0, "X" + String(inv.servoAngle2));
            ws_.sendTXT(0, "M" + String(inv.geek2Gearbox ? 1 : 0) + "," + String(inv.gearboxStep));
            break;

        case 'x':
        case 'X': {
            long deg = v;
            if (deg < 10)  deg = 10;
            if (deg > 180) deg = 180;
            if (c == 'x') inv.servoAngle1 = (uint8_t)deg;
            else          inv.servoAngle2 = (uint8_t)deg;
            saveSettings();
            break;
        }

        case 'R':
            state.throttle = state.steer = state.aux1 = state.aux2 = state.spotTurn = 0;
            state.horn = false;
            break;
    }
}
