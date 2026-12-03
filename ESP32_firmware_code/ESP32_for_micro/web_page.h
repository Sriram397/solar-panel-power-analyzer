#ifndef ESP32_FOR_MICRO_WEB_PAGE_H
#define ESP32_FOR_MICRO_WEB_PAGE_H

#include <pgmspace.h>

const char INDEX_HTML[] PROGMEM = R"HTML(
<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <meta name="theme-color" content="#090f17">
  <title>Suntrace | Solar Power Monitor</title>
  <style>
    :root {
      color-scheme: dark;
      font-family: Inter, ui-sans-serif, system-ui, -apple-system, BlinkMacSystemFont, "Segoe UI", sans-serif;
      background: #090f17;
      color: #eef4f7;
      font-synthesis: none;
      text-rendering: optimizeLegibility;
      --muted: #8d9ba9;
      --line: rgba(165, 190, 204, .12);
      --panel: rgba(20, 30, 40, .88);
      --green: #9be27d;
      --cyan: #66d8e6;
      --amber: #ffcb75;
    }

    * { box-sizing: border-box; }

    body {
      min-width: 320px;
      min-height: 100vh;
      margin: 0;
      background:
        radial-gradient(ellipse at 50% -18%, rgba(42, 100, 91, .27), transparent 48%),
        radial-gradient(ellipse at 100% 80%, rgba(31, 77, 99, .15), transparent 42%),
        #090f17;
    }

    .shell { width: min(1180px, calc(100% - 48px)); margin: 0 auto; padding: 32px 0 24px; }

    .topbar {
      display: flex;
      align-items: center;
      justify-content: space-between;
      gap: 20px;
      padding: 0 4px 28px;
      border-bottom: 1px solid var(--line);
    }

    .brand { display: flex; align-items: center; gap: 13px; }
    .brand-mark {
      display: grid;
      width: 42px;
      height: 42px;
      place-items: center;
      border: 1px solid rgba(155, 226, 125, .35);
      border-radius: 14px;
      color: var(--green);
      background: radial-gradient(circle, rgba(155, 226, 125, .17), rgba(155, 226, 125, .025) 70%);
      box-shadow: 0 0 26px rgba(155, 226, 125, .09);
    }
    .brand-mark svg { width: 23px; height: 23px; }
    .brand-name { margin: 0; font-size: 15px; font-weight: 750; letter-spacing: .16em; }
    .brand-subtitle { margin: 5px 0 0; color: var(--muted); font-size: 11px; letter-spacing: .12em; text-transform: uppercase; }

    .connection {
      display: inline-flex;
      align-items: center;
      gap: 9px;
      padding: 9px 13px;
      border: 1px solid var(--line);
      border-radius: 999px;
      color: #c4d2d8;
      background: rgba(21, 33, 42, .72);
      font-size: 11px;
      font-weight: 700;
      letter-spacing: .13em;
      text-transform: uppercase;
    }
    .connection-dot { width: 8px; height: 8px; border-radius: 50%; background: #63727e; }
    .connection[data-state="live"] .connection-dot { background: var(--green); box-shadow: 0 0 12px rgba(155, 226, 125, .8); }
    .connection[data-state="error"] .connection-dot { background: #ff7e79; box-shadow: 0 0 12px rgba(255, 126, 121, .65); }

    .intro { padding: 36px 4px 25px; }
    .eyebrow { margin: 0 0 9px; color: var(--green); font-size: 10px; font-weight: 750; letter-spacing: .19em; text-transform: uppercase; }
    h1 { margin: 0; font-size: clamp(26px, 4vw, 39px); font-weight: 620; letter-spacing: -.045em; }
    .intro-copy { margin: 9px 0 0; color: var(--muted); font-size: 14px; line-height: 1.6; }

    .metrics { display: grid; grid-template-columns: repeat(3, minmax(0, 1fr)); gap: 18px; }
    .metric-card {
      --accent: var(--green);
      position: relative;
      min-width: 0;
      overflow: hidden;
      padding: 21px 22px 18px;
      border: 1px solid var(--line);
      border-radius: 20px;
      background:
        radial-gradient(ellipse at 50% 40%, color-mix(in srgb, var(--accent) 8%, transparent), transparent 55%),
        linear-gradient(145deg, rgba(25, 37, 47, .96), rgba(15, 23, 32, .96));
      box-shadow: 0 18px 48px rgba(0, 0, 0, .17), inset 0 1px rgba(255, 255, 255, .035);
      transition: border-color .2s ease, transform .2s ease;
    }
    .metric-card:hover { transform: translateY(-3px); border-color: color-mix(in srgb, var(--accent) 36%, var(--line)); }
    .metric-card.current { --accent: var(--cyan); }
    .metric-card.power { --accent: var(--amber); }

    .card-heading { display: flex; align-items: center; justify-content: space-between; gap: 10px; }
    .metric-label { display: flex; align-items: center; gap: 9px; margin: 0; color: #dce5e9; font-size: 12px; font-weight: 700; letter-spacing: .13em; text-transform: uppercase; }
    .metric-icon { display: grid; width: 27px; height: 27px; place-items: center; border: 1px solid color-mix(in srgb, var(--accent) 30%, transparent); border-radius: 9px; color: var(--accent); background: color-mix(in srgb, var(--accent) 8%, transparent); font-size: 13px; }
    .card-index { color: #667684; font: 10px ui-monospace, SFMono-Regular, Consolas, monospace; letter-spacing: .08em; }

    .radial {
      position: relative;
      display: grid;
      width: min(100%, 238px);
      aspect-ratio: 1;
      margin: 17px auto 10px;
      place-items: center;
      border-radius: 50%;
      background:
        radial-gradient(circle at center, rgba(18, 27, 35, .97) 0 56%, transparent 57%),
        radial-gradient(circle, color-mix(in srgb, var(--accent) 9%, transparent), transparent 69%);
    }
    .radial::before, .radial::after {
      position: absolute;
      content: "";
      border: 1px solid color-mix(in srgb, var(--accent) 18%, transparent);
      border-radius: 50%;
      pointer-events: none;
    }
    .radial::before { inset: 9%; }
    .radial::after { inset: 16%; border-style: dashed; opacity: .46; }
    .radial svg { position: absolute; inset: 0; width: 100%; height: 100%; overflow: visible; }
    .radial .gauge-track { fill: none; stroke: rgba(164, 184, 194, .13); stroke-width: 2.2; stroke-linecap: round; stroke-dasharray: 75 100; }
    .radial .orbit { fill: none; stroke: color-mix(in srgb, var(--accent) 78%, transparent); stroke-width: 2.8; stroke-linecap: round; stroke-dasharray: 0 100; filter: drop-shadow(0 0 5px color-mix(in srgb, var(--accent) 55%, transparent)); transition: stroke-dasharray .45s ease; }
    .radial .track { fill: none; stroke: rgba(164, 184, 194, .10); stroke-width: 1; }
    .readout { position: relative; z-index: 1; display: flex; align-items: baseline; justify-content: center; gap: 7px; }
    .value { color: #f3f7f8; font-size: clamp(32px, 4vw, 46px); font-weight: 650; letter-spacing: -.06em; font-variant-numeric: tabular-nums; text-shadow: 0 0 25px color-mix(in srgb, var(--accent) 22%, transparent); }
    .unit { color: var(--accent); font-size: 14px; font-weight: 700; }
    .radial-caption { position: absolute; z-index: 1; top: 68%; color: #8797a2; font-size: 9px; font-weight: 700; letter-spacing: .17em; text-transform: uppercase; }
    .power-dial .radial-caption { top: 67%; }
    .power-dial .gauge-track { stroke-width: 7; }
    .power-dial .dial-progress { stroke: url(#power-gradient); stroke-width: 7; filter: drop-shadow(0 0 5px rgba(255, 193, 95, .4)); }
    .dial-limits { position: absolute; right: 20%; bottom: 7%; left: 20%; z-index: 1; display: flex; justify-content: space-between; color: #a4b0b8; font: 9px ui-monospace, SFMono-Regular, Consolas, monospace; }
    .dial-range-status { display: block; margin-top: 5px; color: #7f8d98; font-size: 10px; }
    .dial-range-status.over { color: #ff9a76; }

    .card-footer { display: flex; align-items: center; justify-content: space-between; gap: 10px; padding-top: 15px; border-top: 1px solid var(--line); }
    .reading-type { color: #b6c3ca; font-size: 11px; }
    .formula { color: var(--accent); font: 11px ui-monospace, SFMono-Regular, Consolas, monospace; white-space: nowrap; }

    .formula-bar {
      display: flex;
      align-items: center;
      justify-content: space-between;
      gap: 18px;
      margin-top: 18px;
      padding: 15px 19px;
      border: 1px solid var(--line);
      border-radius: 15px;
      background: rgba(17, 26, 35, .7);
    }
    .formula-title { margin: 0; color: var(--muted); font-size: 10px; font-weight: 700; letter-spacing: .13em; text-transform: uppercase; }
    .formula-equation { margin: 0; color: #dfe9eb; font: 14px ui-monospace, SFMono-Regular, Consolas, monospace; }
    .formula-equation strong { color: var(--amber); font-weight: 700; }

    .bottomline { display: flex; justify-content: space-between; gap: 12px; margin: 17px 4px 0; color: #64737f; font-size: 10px; letter-spacing: .07em; }
    #updated { color: #8797a2; text-align: right; }

    @media (max-width: 820px) {
      .metrics { grid-template-columns: 1fr; }
      .metric-card { display: grid; grid-template-columns: minmax(120px, .75fr) minmax(160px, 1fr); grid-template-rows: auto 1fr; align-items: center; column-gap: 12px; }
      .card-heading { grid-column: 1 / -1; }
      .radial { grid-column: 1; grid-row: 2; width: min(100%, 205px); margin: 12px auto 0; }
      .card-footer { grid-column: 2; grid-row: 2; display: grid; align-content: center; justify-content: start; border-top: 0; padding: 0 0 0 14px; border-left: 1px solid var(--line); }
      .formula-bar { align-items: flex-start; flex-direction: column; }
    }
    @media (max-width: 480px) {
      .shell { width: min(100% - 28px, 420px); padding-top: 20px; }
      .topbar { padding-bottom: 19px; }
      .brand-subtitle { font-size: 9px; }
      .connection { padding: 8px 10px; font-size: 9px; }
      .intro { padding-top: 28px; }
      .metric-card { grid-template-columns: minmax(105px, .7fr) minmax(130px, 1fr); padding: 17px 14px; }
      .radial { width: min(100%, 175px); }
      .value { font-size: clamp(27px, 8vw, 38px); }
      .unit { font-size: 12px; }
      .metric-label { font-size: 10px; }
      .formula { font-size: 10px; }
      .bottomline { flex-direction: column; }
      #updated { text-align: left; }
    }
    @media (prefers-reduced-motion: reduce) {
      *, *::before, *::after { scroll-behavior: auto !important; transition-duration: .01ms !important; }
    }
  </style>
</head>
<body>
  <main class="shell">
    <header class="topbar">
      <div class="brand">
        <div class="brand-mark" aria-hidden="true">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round">
            <circle cx="12" cy="12" r="3.5"></circle>
            <path d="M12 2v3M12 19v3M4.93 4.93l2.12 2.12m9.9 9.9 2.12 2.12M2 12h3m14 0h3M4.93 19.07l2.12-2.12m9.9-9.9 2.12-2.12"></path>
          </svg>
        </div>
        <div>
          <p class="brand-name">SUNTRACE</p>
          <p class="brand-subtitle">Solar measurement system</p>
        </div>
      </div>
      <div id="connection" class="connection" data-state="waiting" role="status" aria-live="polite">
        <span class="connection-dot" aria-hidden="true"></span>
        <span id="connection-text">Connecting</span>
      </div>
    </header>

    <section class="intro">
      <p class="eyebrow">Live instrumentation / INA219</p>
      <h1>Power output monitor</h1>
      <p class="intro-copy">A live view of the electrical readings from your solar measurement circuit.</p>
    </section>

    <section class="metrics" aria-label="Live electrical measurements">
      <article class="metric-card voltage">
        <div class="card-heading">
          <h2 class="metric-label"><span class="metric-icon" aria-hidden="true">V</span> Voltage</h2>
          <span class="card-index">01 / BUS</span>
        </div>
        <div class="radial">
          <svg viewBox="0 0 200 200" aria-hidden="true"><circle class="gauge-track" cx="100" cy="100" r="78" pathLength="100" transform="rotate(135 100 100)"></circle><circle id="voltage-arc" class="orbit" cx="100" cy="100" r="78" pathLength="100" transform="rotate(135 100 100)"></circle></svg>
          <div class="readout"><span class="value" id="voltage">--.---</span><span class="unit">V</span></div>
          <span class="radial-caption">Bus voltage</span>
          <div class="dial-limits"><span>0</span><span id="voltage-max-label">1.00 V</span></div>
        </div>
        <div class="card-footer">
          <div>
            <span class="reading-type">INA219 bus measurement</span>
            <span class="dial-range-status" id="voltage-range-status">Dial scale · 0–1.00 V</span>
          </div>
          <code class="formula">V = V<sub>bus</sub></code>
        </div>
      </article>

      <article class="metric-card current">
        <div class="card-heading">
          <h2 class="metric-label"><span class="metric-icon" aria-hidden="true">I</span> Current</h2>
          <span class="card-index">02 / SHUNT</span>
        </div>
        <div class="radial">
          <svg viewBox="0 0 200 200" aria-hidden="true"><circle class="gauge-track" cx="100" cy="100" r="78" pathLength="100" transform="rotate(135 100 100)"></circle><circle id="current-arc" class="orbit" cx="100" cy="100" r="78" pathLength="100" transform="rotate(135 100 100)"></circle></svg>
          <div class="readout"><span class="value" id="current">--.---</span><span class="unit">mA</span></div>
          <span class="radial-caption">Measured current</span>
          <div class="dial-limits"><span>0</span><span id="current-max-label">2.00 mA</span></div>
        </div>
        <div class="card-footer">
          <div>
            <span class="reading-type">INA219 shunt measurement</span>
            <span class="dial-range-status" id="current-range-status">Dial scale · 0–2.00 mA</span>
          </div>
          <code class="formula">I = I<sub>shunt</sub></code>
        </div>
      </article>

      <article class="metric-card power">
        <div class="card-heading">
          <h2 class="metric-label"><span class="metric-icon" aria-hidden="true">P</span> Power</h2>
          <span class="card-index">03 / OUTPUT</span>
        </div>
        <div class="radial power-dial">
          <svg viewBox="0 0 200 200" aria-hidden="true">
            <defs>
              <linearGradient id="power-gradient" x1="45" y1="155" x2="155" y2="155" gradientUnits="userSpaceOnUse">
                <stop offset="0%" stop-color="#ff5c62"></stop>
                <stop offset="52%" stop-color="#ffc45f"></stop>
                <stop offset="100%" stop-color="#8ee38a"></stop>
              </linearGradient>
            </defs>
            <circle class="gauge-track" cx="100" cy="100" r="78" pathLength="100" transform="rotate(135 100 100)"></circle>
            <circle id="power-arc" class="orbit dial-progress" cx="100" cy="100" r="78" pathLength="100" transform="rotate(135 100 100)"></circle>
          </svg>
          <div class="readout"><span class="value" id="power">--.---</span><span class="unit">mW</span></div>
          <span class="radial-caption">Calculated power</span>
          <div class="dial-limits"><span>0</span><span id="power-max-label">1.70 mW</span></div>
        </div>
        <div class="card-footer">
          <div>
            <span class="reading-type">Voltage multiplied by current</span>
            <span class="dial-range-status" id="power-range-status">Dial scale · 0–1.70 mW</span>
          </div>
          <code class="formula">P = V × I</code>
        </div>
      </article>
    </section>

    <section class="formula-bar" aria-label="Power calculation">
      <p class="formula-title">Measurement relationship</p>
      <p class="formula-equation">Power <strong>P = V × I</strong></p>
    </section>

    <footer class="bottomline">
      <span>ESP32 DEVKIT · INA219 · LIVE READOUT</span>
      <span id="updated">Waiting for first measurement</span>
    </footer>
  </main>

  <script>
    const connection = document.getElementById("connection");
    const connectionText = document.getElementById("connection-text");
    const updated = document.getElementById("updated");
    const fields = {
      voltage: document.getElementById("voltage"),
      current: document.getElementById("current"),
      power: document.getElementById("power")
    };
    const gauges = {
      voltage: {
        arc: document.getElementById("voltage-arc"),
        maxLabel: document.getElementById("voltage-max-label"),
        rangeStatus: document.getElementById("voltage-range-status"),
        max: 1.0,
        unit: "V",
        scaleLabel: "1.00 V"
      },
      current: {
        arc: document.getElementById("current-arc"),
        maxLabel: document.getElementById("current-max-label"),
        rangeStatus: document.getElementById("current-range-status"),
        max: 2.0,
        unit: "mA",
        scaleLabel: "2.00 mA"
      },
      power: {
        arc: document.getElementById("power-arc"),
        maxLabel: document.getElementById("power-max-label"),
        rangeStatus: document.getElementById("power-range-status"),
        max: 1.7,
        unit: "mW",
        scaleLabel: "1.70 mW"
      }
    };
    const readingPattern = /Voltage:\s*(-?\d+(?:\.\d+)?)\s*V\s*\|\s*Current:\s*(-?\d+(?:\.\d+)?)\s*mA\s*\|\s*Power:\s*(-?\d+(?:\.\d+)?)\s*mW/;

    for (const gauge of Object.values(gauges)) {
      gauge.maxLabel.textContent = gauge.scaleLabel;
    }

    function updateGauge(gauge, value) {
      const dialFill = Math.min(Math.max(value / gauge.max, 0), 1) * 75;
      gauge.arc.style.strokeDasharray = `${dialFill} 100`;
      const overDialRange = value > gauge.max;
      gauge.rangeStatus.textContent = overDialRange
        ? `Above dial range · capped at ${gauge.scaleLabel}`
        : `Dial scale · 0–${gauge.scaleLabel}`;
      gauge.rangeStatus.classList.toggle("over", overDialRange);
    }

    async function updateReadings() {
      try {
        const response = await fetch("/data", { cache: "no-store" });
        if (!response.ok) throw new Error(`HTTP ${response.status}`);
        const line = await response.text();
        const match = line.match(readingPattern);
        if (!match) throw new Error("Waiting for a valid INA219 reading");

        const voltageV = Number(match[1]);
        const currentMa = Number(match[2]);
        const powerMw = Number(match[3]);
        fields.voltage.textContent = voltageV.toFixed(3);
        fields.current.textContent = currentMa.toFixed(3);
        fields.power.textContent = powerMw.toFixed(3);
        updateGauge(gauges.voltage, voltageV);
        updateGauge(gauges.current, currentMa);
        updateGauge(gauges.power, powerMw);
        connection.dataset.state = "live";
        connectionText.textContent = "Live";
        updated.textContent = `Last update · ${new Date().toLocaleTimeString()}`;
      } catch (error) {
        connection.dataset.state = "error";
        connectionText.textContent = "Waiting for data";
        updated.textContent = error.message;
      }
    }

    updateReadings();
    setInterval(updateReadings, 500);
  </script>
</body>
</html>
)HTML";

#endif
