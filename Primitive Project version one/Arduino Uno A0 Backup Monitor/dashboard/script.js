"use strict";

const BAUD_RATE = 9600;
const MAX_SAMPLES = 90;

const elements = {
  connectButton: document.getElementById("connect-button"),
  status: document.getElementById("connection-status"),
  statusDot: document.getElementById("status-dot"),
  a0Voltage: document.getElementById("a0-voltage-value"),
  lastUpdate: document.getElementById("last-update"),
  lastSerialData: document.getElementById("last-serial-data"),
  error: document.getElementById("serial-error"),
  liveIndicator: document.getElementById("live-indicator"),
  chart: document.getElementById("a0-chart"),
  resetGraphButton: document.getElementById("reset-graph-button"),
  clearReadingsButton: document.getElementById("clear-readings-button")
};

const chartContext = elements.chart.getContext("2d");
const samples = [];
let port = null;
let reader = null;
let readTask = null;
let isDisconnecting = false;
let lineBuffer = "";

function setStatus(text, state) {
  elements.status.textContent = text;
  elements.statusDot.className = `status-dot${state ? ` ${state}` : ""}`;
  elements.liveIndicator.classList.toggle("active", state === "connected");
}

function showError(message) {
  elements.error.textContent = message;
  elements.error.hidden = !message;
}

function formatAxisTime(time) {
  return new Date(time).toLocaleTimeString([], {
    hour: "2-digit",
    minute: "2-digit",
    second: "2-digit"
  });
}

function drawGraph() {
  const bounds = elements.chart.getBoundingClientRect();
  if (!bounds.width || !bounds.height) return;

  const ratio = window.devicePixelRatio || 1;
  elements.chart.width = Math.round(bounds.width * ratio);
  elements.chart.height = Math.round(bounds.height * ratio);
  chartContext.setTransform(ratio, 0, 0, ratio, 0, 0);

  const width = bounds.width;
  const height = bounds.height;
  const pad = { top: 12, right: 12, bottom: 28, left: 48 };
  const plotWidth = width - pad.left - pad.right;
  const plotHeight = height - pad.top - pad.bottom;
  chartContext.clearRect(0, 0, width, height);

  const maxVoltage = Math.max(1, ...samples.map(sample => sample.voltage));
  const yMax = maxVoltage * 1.15;
  chartContext.font = '10px "DM Mono", Consolas, monospace';
  chartContext.textBaseline = "middle";
  chartContext.lineWidth = 1;
  chartContext.strokeStyle = "rgba(145, 164, 170, .15)";
  chartContext.fillStyle = "#81949a";

  for (let tick = 0; tick <= 4; tick += 1) {
    const y = pad.top + (plotHeight * tick) / 4;
    chartContext.beginPath();
    chartContext.moveTo(pad.left, y);
    chartContext.lineTo(width - pad.right, y);
    chartContext.stroke();
    chartContext.textAlign = "right";
    chartContext.fillText((yMax * (1 - tick / 4)).toFixed(2), pad.left - 8, y);
  }

  if (samples.length === 0) {
    chartContext.textAlign = "center";
    chartContext.fillStyle = "#91a4aa";
    chartContext.fillText("Waiting for A0 readings", width / 2, pad.top + plotHeight / 2);
    return;
  }

  const firstTime = samples[0].time;
  const timeRange = Math.max(1, samples[samples.length - 1].time - firstTime);
  chartContext.beginPath();
  samples.forEach((sample, index) => {
    const x = samples.length === 1
      ? pad.left + plotWidth
      : pad.left + ((sample.time - firstTime) / timeRange) * plotWidth;
    const y = pad.top + plotHeight - (sample.voltage / yMax) * plotHeight;
    if (index === 0) chartContext.moveTo(x, y);
    else chartContext.lineTo(x, y);
  });
  chartContext.strokeStyle = "#54d6bd";
  chartContext.lineWidth = 2;
  chartContext.stroke();

  const last = samples[samples.length - 1];
  const lastX = samples.length === 1 ? pad.left + plotWidth : width - pad.right;
  const lastY = pad.top + plotHeight - (last.voltage / yMax) * plotHeight;
  chartContext.beginPath();
  chartContext.arc(lastX, lastY, 3.5, 0, Math.PI * 2);
  chartContext.fillStyle = "#54d6bd";
  chartContext.fill();

  chartContext.textAlign = "left";
  chartContext.fillStyle = "#81949a";
  chartContext.fillText(formatAxisTime(firstTime), pad.left, height - 9);
  chartContext.textAlign = "right";
  chartContext.fillText(formatAxisTime(last.time), width - pad.right, height - 9);
}

function handleSerialLine(rawLine) {
  const line = rawLine.trim();
  if (!line) return;

  elements.lastSerialData.textContent = line;
  const voltage = Number(line);
  if (!Number.isFinite(voltage) || voltage < 0) return;

  const now = Date.now();
  elements.a0Voltage.textContent = voltage.toFixed(3);
  elements.lastUpdate.textContent = new Date(now).toLocaleTimeString();
  samples.push({ time: now, voltage });
  if (samples.length > MAX_SAMPLES) {
    samples.splice(0, samples.length - MAX_SAMPLES);
  }
  drawGraph();
  showError("");
}

function consumeChunk(chunk) {
  lineBuffer += chunk;
  const lines = lineBuffer.split(/\r?\n/);
  lineBuffer = lines.pop() || "";

  for (const line of lines) {
    handleSerialLine(line);
  }

  if (lineBuffer.length > 512) {
    lineBuffer = "";
    showError("Ignored an overlong, incomplete serial line.");
  }
}

async function readSerial(portBeingRead, readerBeingUsed) {
  const decoder = new TextDecoder();
  try {
    while (true) {
      const { value, done } = await readerBeingUsed.read();
      if (done) break;
      if (value) consumeChunk(decoder.decode(value, { stream: true }));
    }
    const trailingText = decoder.decode();
    if (trailingText) consumeChunk(trailingText);
  } catch (error) {
    if (!isDisconnecting) {
      showError(`Serial communication error: ${error.message || error}`);
    }
  } finally {
    readerBeingUsed.releaseLock();
    if (portBeingRead === port) {
      try {
        await portBeingRead.close();
      } catch (error) {
        if (!isDisconnecting) showError(`Could not close the serial port: ${error.message || error}`);
      }
      port = null;
      reader = null;
      readTask = null;
      lineBuffer = "";
      isDisconnecting = false;
      elements.connectButton.disabled = false;
      elements.connectButton.textContent = "Connect Arduino";
      setStatus("Disconnected", "");
    }
  }
}

async function connectArduino() {
  if (!("serial" in navigator)) {
    showError("Web Serial is unavailable. Use recent Chrome or Edge on localhost or HTTPS.");
    return;
  }

  elements.connectButton.disabled = true;
  showError("");
  setStatus("Selecting port…", "connecting");

  try {
    const selectedPort = await navigator.serial.requestPort();
    await selectedPort.open({ baudRate: BAUD_RATE });
    port = selectedPort;
    reader = selectedPort.readable.getReader();
    elements.connectButton.textContent = "Disconnect";
    elements.connectButton.disabled = false;
    setStatus("Connected", "connected");
    readTask = readSerial(selectedPort, reader);
  } catch (error) {
    if (port) {
      try {
        await port.close();
      } catch (closeError) {
        showError(`Serial connection failed: ${error.message || error}. Port cleanup failed: ${closeError.message || closeError}`);
      }
      port = null;
      reader = null;
    }
    if (!elements.error.textContent) {
      showError(`Serial connection failed: ${error.message || error}`);
    }
    elements.connectButton.textContent = "Connect Arduino";
    elements.connectButton.disabled = false;
    setStatus("Disconnected", "");
  }
}

async function disconnectArduino() {
  if (!reader || !readTask) return;
  isDisconnecting = true;
  elements.connectButton.disabled = true;
  setStatus("Disconnecting…", "connecting");
  try {
    await reader.cancel();
    await readTask;
  } catch (error) {
    showError(`Could not stop the serial reader: ${error.message || error}`);
  }
}

elements.connectButton.addEventListener("click", () => {
  if (port) disconnectArduino();
  else connectArduino();
});

elements.resetGraphButton.addEventListener("click", () => {
  samples.length = 0;
  drawGraph();
});

elements.clearReadingsButton.addEventListener("click", () => {
  elements.a0Voltage.textContent = "--.---";
  elements.lastUpdate.textContent = "—";
  elements.lastSerialData.textContent = "—";
  elements.error.hidden = true;
  elements.error.textContent = "";
  samples.length = 0;
  drawGraph();
});

if ("serial" in navigator) {
  navigator.serial.addEventListener("disconnect", event => {
    if (event.target === port && reader) {
      showError("The Arduino was disconnected.");
      reader.cancel().catch(error => showError(`Reader shutdown failed: ${error.message || error}`));
    }
  });
}

if ("ResizeObserver" in window) {
  new ResizeObserver(drawGraph).observe(elements.chart);
} else {
  window.addEventListener("resize", drawGraph);
}
drawGraph();
