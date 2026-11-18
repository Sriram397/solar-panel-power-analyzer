# Simple A0 Voltage, Current and Power Monitor

The Arduino reads A0 and sends its voltage as one number per line. The browser uses that A0 reading to calculate and display voltage, current, and power, then plots calculated power over time.

## Assumed resistor circuit

These calculations assume **three equal 5.1 kΩ resistors connected in series across the source**, with A0 measuring the voltage drop across exactly one of those resistors:

```text
Source + ---- 5.1 kΩ ----+---- 5.1 kΩ ----+---- 5.1 kΩ ---- Source -
                         |                 |
                        A0                 (A0 measures across one resistor)

Arduino GND ------------------------------- Source -
```

Connect A0 across the first resistor: A0 to its high-side node and Arduino GND/source negative to its low-side node. The exact circuit must match this assumption for the displayed source voltage/current/power formulas to be valid.

The page calculates:

- `Source voltage = A0 voltage × 3`
- `Series current = A0 voltage ÷ 5100 Ω` (same current through each series resistor)
- `Power = source voltage × series current`

For example, if A0 reads 1.000 V, the page displays 3.000 V, about 0.196 mA, and about 0.588 mW. The graph shows power in mW over time.

**Important:** this current is only the current through the three-resistor series string. It is not the current through a separate panel/load circuit. Do not treat this as a solar panel current measurement unless the actual circuit routes all measured current through these resistors and the resistor ratings safely support it.

## Safety

Arduino Uno A0 must stay between GND and the board's 5 V analog reference. With the assumed equal three-resistor divider, A0 is one third of the source voltage, but verify the actual wiring and maximum source voltage before connecting. Do not apply more than 5 V to A0 or a voltage below GND. Check the resistor voltage and power ratings and wiring for the source's worst-case voltage/current. The sketch measures A0 only; calculations are in the browser.

## Upload and use

1. Open `a0_voltage_monitor/a0_voltage_monitor.ino` in Arduino IDE.
2. Select **Arduino Uno** under **Tools → Board** and select its USB port under **Tools → Port**.
3. Check `ADC_REFERENCE_VOLTAGE` in the sketch. `5.0` is nominal; use the actual board analog reference for better accuracy.
4. Upload. The sketch sends a numeric A0 voltage about four times per second at 9600 baud.
5. To view a plot in Arduino IDE, open **Tools → Serial Plotter** and use 9600 baud.
6. To use the HTML page, close Serial Plotter/Monitor first. Open `index.html` through VS Code Live Server, visit its localhost URL in Chrome or Edge, click **Connect Arduino**, and choose the Uno's port.
7. The page shows voltage, current, and power and keeps the latest 120 power readings. Click **Clear graph** to clear the graph and values.

The Arduino IDE and browser generally cannot read the same serial port simultaneously. Disconnect the website and close its page before reopening Serial Plotter.
