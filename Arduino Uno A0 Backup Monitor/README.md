# Arduino Uno A0 Backup Monitor

A minimal Arduino Uno R3 monitor that reads **only A0** and plots the measured A0 voltage in a local browser dashboard. The Arduino sends one numeric voltage per line over USB serial; the dashboard uses Web Serial directly. No current/power calculation, A1 reading, simulated data, backend, or Arduino IDE Serial Monitor connection is used.

> **Safety:** Arduino Uno analog inputs must remain between 0 V and the board's 5 V rail. Never connect a solar panel directly to A0 if its voltage can exceed that range. Use a correctly designed divider for higher voltages, and check the panel's maximum open-circuit voltage (including environmental variation), resistor voltage/power ratings, available short-circuit current, and wiring ratings. The example divider values are not automatically safe for an unknown panel. Do not connect hardware until its ratings and wiring are verified.

## Files

- `firmware/solar_monitor.ino` — reads A0 at about 4 samples per second and sends voltage at 9600 baud.
- `dashboard/index.html`, `dashboard/style.css`, `dashboard/script.js` — browser dashboard and live A0 graph.

## Hardware and connections

| From | To | Purpose / condition |
|---|---|---|
| Arduino A0 | Measurement point | Reads the voltage at A0 relative to Arduino GND |
| Arduino GND | Measurement source negative / circuit ground | Common reference for the measurement |
| Measurement source positive | A0 directly only if guaranteed within 0–5 V; otherwise to the top of a voltage divider | Protects A0 from excessive voltage |
| Divider midpoint | Arduino A0 | Scaled measurement voltage |
| Divider lower resistor | Arduino GND / source negative | Completes the divider and shares ground |
| Arduino USB | Computer | Firmware upload and serial data |

For a higher-voltage source, connect it as:

```text
Source + ---- R_TOP ----+---- Arduino A0
                        |
                      R_BOTTOM
                        |
Source - ---------------+---- Arduino GND
```

The Arduino ground must connect to the measurement source negative for this single-ended measurement. Do not connect A0 directly to a panel unless the panel voltage is known to remain safely within the input range.

### Divider example

An illustrative divider uses `R_TOP = 40 kΩ` and `R_BOTTOM = 10 kΩ`:

`A0 voltage = source voltage × R_BOTTOM / (R_TOP + R_BOTTOM)`

This is a ratio of 5:1; for example, 20 V at the source gives 4 V at A0 ideally. The example only describes the calculation; it is **not a recommendation for an unknown panel**. Confirm worst-case source voltage, resistor tolerances and ratings, and keep A0 below the safe maximum with margin. The firmware and graph report the voltage **at A0**; they do not scale it back to the original source voltage.

## ADC calibration

At the top of `firmware/solar_monitor.ino`:

```cpp
const float ADC_REFERENCE_VOLTAGE = 5.0;
const int ADC_RESOLUTION = 1023;
```

`ADC_REFERENCE_VOLTAGE` should match the actual Uno analog reference (default AVcc, nominally 5 V). Measure the board's 5 V rail for better calibration. The Uno has a 10-bit ADC, with count values from 0 to 1023. The conversion is:

`A0 voltage = ADC count × ADC reference voltage / 1023`

ADC quantization is about 4.9 mV per count at 5 V. Reference variation, ADC noise, wiring, resistor tolerance (when using a divider), and source fluctuations affect accuracy. This is a basic measurement, not precision instrumentation; compare with a trusted multimeter.

## Upload the firmware

1. Connect the Arduino Uno R3 to the computer by USB and open `firmware/solar_monitor.ino` in Arduino IDE.
2. Select **Arduino Uno** under **Tools → Board**, and select the Uno's USB port under **Tools → Port**.
3. Check that the input wiring is safe and the calibration constants match the hardware.
4. Click **Upload**. The sketch emits the `A0_VOLTAGE` header once and then one numeric A0-voltage reading per line at 9600 baud.
5. If you open Serial Monitor to check output, close it before the browser connects; normally only one application can open the port at a time.

## Run and connect the dashboard

1. Open the project in VS Code and enable/install the **Live Server** extension.
2. Right-click `dashboard/index.html` and choose **Open with Live Server**. Serve from `localhost`; opening the file directly may not enable Web Serial.
3. Use a recent Google Chrome or Microsoft Edge browser. Web Serial requires browser support and a secure context such as localhost or HTTPS.
4. Close Arduino IDE Serial Monitor and any other serial application.
5. Click **Connect Arduino**, select the Uno's port, and approve access. The dashboard uses 9600 baud.
6. Observe the A0 voltage card and graph. The graph retains the newest 90 valid readings; malformed/header lines are ignored, and incomplete lines are buffered until their newline arrives.
7. Click **Disconnect** to release the port. **Reset graph** clears graph history. **Clear readings** clears the current value, timestamp, last line, and graph.

## Troubleshooting

- **No port chooser:** Use a supported Chrome/Edge browser on `localhost` or HTTPS and check the browser's serial permissions.
- **Port is busy or connection fails:** Close Arduino Serial Monitor/Plotter and other serial applications; reconnect the USB data cable and retry.
- **Connected but no values:** Confirm the sketch uploaded, selected the right port, and check that serial runs at 9600 baud. Ensure the source ground and Arduino GND are common.
- **Reading is implausible:** Measure A0 relative to GND with a multimeter. Check divider wiring/ratio and `ADC_REFERENCE_VOLTAGE`.
- **A0 may exceed its rating:** Disconnect the source immediately and verify the divider and source maximum before reconnecting.

No hardware is presumed connected or tested.
