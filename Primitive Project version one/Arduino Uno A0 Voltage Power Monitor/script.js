"use strict";

const BAUD_RATE = 9600;
const MAX_READINGS = 120;
const RESISTOR_COUNT = 3;
const RESISTOR_OHMS = 5100;
const readings = [];
const connectButton = document.getElementById("connect");
const voltageDisplay = document.getElementById("voltage");
const currentDisplay = document.getElementById("current");
const powerDisplay = document.getElementById("power");
const statusDisplay = document.getElementById("status");
const errorDisplay = document.getElementById("error");
const canvas = document.getElementById("chart");
const context = canvas.getContext("2d");

let port = null;
let reader = null;
let readTask = null;
let disconnecting = false;
let lineBuffer = "";

function setStatus(text, connected = false) {
  statusDisplay.textContent = text;
  statusDisplay.classList.toggle("connected", connected);
}

function drawGraph() {
  const bounds = canvas.getBoundingClientRect();
  if (!bounds.width || !bounds.height) return;

  const scale = window.devicePixelRatio || 1;
  canvas.width = Math.round(bounds.width * scale);
  canvas.height = Math.round(bounds.height * scale);
  context.setTransform(scale, 0, 0, scale, 0, 0);

  const width = bounds.width;
  const height = bounds.height;
  const pad = { top: 12, right: 12, bottom: 28, left: 52 };
  const graphWidth = width - pad.left - pad.right;
  const graphHeight = height - pad.top - pad.bottom;
  const maxPower = Math.max(1, ...readings.map(reading => reading.powerMilliwatts));
  const yMax = maxPower * 1.1;

  context.clearRect(0, 0, width, height);
  context.font = '11px Consolas, monospace';
  context.textBaseline = "middle";
  context.strokeStyle = "rgba(145, 164, 170, .2)";
  context.fillStyle = "#91a4aa";

  for (let tick = 0; tick <= 4; tick += 1) {
    const y = pad.top + (graphHeight * tick) / 4;
    context.beginPath();
    context.moveTo(pad.left, y);
    context.lineTo(width - pad.right, y);
    context.stroke();
    context.textAlign = "right";
    context.fillText((yMax * (1 - tick / 4)).toFixed(2), pad.left - 8, y);
  }

  if (readings.length === 0) {
    context.textAlign = "center";
    context.fillText("Waiting for A0 readings", width / 2, pad.top + graphHeight / 2);
    return;
  }

  const firstTime = readings[0].time;
  const timeRange = Math.max(1, readings[readings.length - 1].time - firstTime);
  context.beginPath();
  readings.forEach((reading, index) => {
    const x = readings.length === 1
      ? pad.left + graphWidth
      : pad.left + ((reading.time - firstTime) / timeRange) * graphWidth;
    const y = pad.top + graphHeight - (reading.powerMilliwatts / yMax) * graphHeight;
    if (index === 0) context.moveTo(x, y);
    else context.lineTo(x, y);
  });
  context.strokeStyle = "#54d6bd";
  context.lineWidth = 2;
  context.stroke();

  context.textAlign = "left";
  context.fillStyle = "#91a4aa";
  context.fillText(new Date(firstTime).toLocaleTimeString(), pad.left, height - 9);
  context.textAlign = "right";
  context.fillText(
    new Date(readings[readings.length - 1].time).toLocaleTimeString(),
    width - pad.right,
    height - 9
  );
}

function handleLine(text) {
  const line = text.trim();
  if (!line) return;

  const a0Voltage = Number(line);
  if (!Number.isFinite(a0Voltage) || a0Voltage < 0 || a0Voltage > 5) return;

  const voltage = a0Voltage * RESISTOR_COUNT;
  const currentAmps = a0Voltage / RESISTOR_OHMS;
  const powerWatts = voltage * currentAmps;
  const currentMilliamps = currentAmps * 1000;
  const powerMilliwatts = powerWatts * 1000;
  const time = Date.now();

  voltageDisplay.textContent = voltage.toFixed(3);
  currentDisplay.textContent = currentMilliamps.toFixed(3);
  powerDisplay.textContent = powerMilliwatts.toFixed(3);
  readings.push({ time, powerMilliwatts });
  if (readings.length > MAX_READINGS) readings.shift();
  drawGraph();
  errorDisplay.textContent = "";
}

function consumeText(text) {
  lineBuffer += text;
  const lines = lineBuffer.split(/\r?\n/);
  lineBuffer = lines.pop() || "";
  lines.forEach(handleLine);

  if (lineBuffer.length > 128) {
    lineBuffer = "";
    errorDisplay.textContent = "Ignored an overlong serial line.";
  }
}

async function readPort(activePort, activeReader) {
  const decoder = new TextDecoder();
  try {
    while (true) {
      const { value, done } = await activeReader.read();
      if (done) break;
      if (value) consumeText(decoder.decode(value, { stream: true }));
    }
  } catch (error) {
    if (!disconnecting) errorDisplay.textContent = `Serial read error: ${error.message || error}`;
  } finally {
    activeReader.releaseLock();
    if (activePort === port) {
      try {
        await activePort.close();
      } catch (error) {
        if (!disconnecting) errorDisplay.textContent = `Could not close the port: ${error.message || error}`;
      }
      port = null;
      reader = null;
      readTask = null;
      disconnecting = false;
      lineBuffer = "";
      connectButton.textContent = "Connect Arduino";
      connectButton.disabled = false;
      setStatus("Disconnected");
    }
  }
}

async function connect() {
  if (!("serial" in navigator)) {
    errorDisplay.textContent = "Web Serial needs Chrome or Edge on localhost or HTTPS.";
    return;
  }

  connectButton.disabled = true;
  errorDisplay.textContent = "";
  setStatus("Choose port…");
  try {
    const selectedPort = await navigator.serial.requestPort();
    await selectedPort.open({ baudRate: BAUD_RATE });
    port = selectedPort;
    reader = selectedPort.readable.getReader();
    connectButton.textContent = "Disconnect";
    connectButton.disabled = false;
    setStatus("Connected", true);
    readTask = readPort(selectedPort, reader);
  } catch (error) {
    errorDisplay.textContent = `Could not connect: ${error.message || error}`;
    connectButton.textContent = "Connect Arduino";
    connectButton.disabled = false;
    setStatus("Disconnected");
  }
}

async function disconnect() {
  if (!reader || !readTask) return;
  disconnecting = true;
  connectButton.disabled = true;
  setStatus("Disconnecting…");
  try {
    await reader.cancel();
    await readTask;
  } catch (error) {
    errorDisplay.textContent = `Could not stop reading: ${error.message || error}`;
  }
}

connectButton.addEventListener("click", () => {
  if (port) disconnect();
  else connect();
});

document.getElementById("clear").addEventListener("click", () => {
  readings.length = 0;
  voltageDisplay.textContent = "--.---";
  currentDisplay.textContent = "--.---";
  powerDisplay.textContent = "--.---";
  drawGraph();
});

if ("serial" in navigator) {
  navigator.serial.addEventListener("disconnect", event => {
    if (event.target === port && reader) {
      errorDisplay.textContent = "Arduino disconnected.";
      reader.cancel().catch(error => {
        errorDisplay.textContent = `Reader shutdown error: ${error.message || error}`;
      });
    }
  });
}

if ("ResizeObserver" in window) {
  new ResizeObserver(drawGraph).observe(canvas);
} else {
  window.addEventListener("resize", drawGraph);
}

drawGraph();
