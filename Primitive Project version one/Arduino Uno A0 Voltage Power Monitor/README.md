# Arduino Uno A0 Voltage, Current and Power Monitor

This project currently uses an **Arduino Uno**, not an ESP32. The Uno reads A0
and sends its voltage as one number per line. The browser uses that A0 reading
to calculate and display voltage, resistor-string current, and estimated power,
then plots calculated power over time. The Uno firmware itself measures only
A0 voltage; the calculations happen in the browser.

## Resistor circuit assumed by the page

These calculations assume **three equal 5.1 kΩ resistors connected in series
across the source**, with A0 measuring across the bottom resistor:

```text
Source + ---- 5.1 kΩ ---- 5.1 kΩ ----+---- 5.1 kΩ ----+---- Source -
                                     |                |
                                    A0           Arduino GND
```

Arduino GND and source negative connect to the same low-side node. A0 connects
to the junction between the second and third resistors. This makes A0 one third
of the source voltage when all three resistor values are equal.

The page calculates:

- `Source voltage = A0 voltage × 3`
- `Series current = A0 voltage ÷ 5100 Ω` (same current through each series resistor)
- `Power = source voltage × series current`

For example, if A0 reads 1.000 V, the page displays 3.000 V, about 0.196 mA, and about 0.588 mW. The graph shows power in mW over time.

**Important:** this current is only the current through the three-resistor
series string. It is not the current through a separate panel/load circuit.
Do not treat this as a solar panel or variable-load current measurement. A
voltage divider does not measure current through a separate load.

## Safety

Arduino Uno A0 must stay within the board's permitted input range (normally
between GND and 5 V). With the assumed equal three-resistor string, A0 is one
third of the source voltage, but verify the actual wiring and the source's
worst-case voltage before connecting. Do not apply a voltage below GND or above
the permitted input range. Check resistor voltage and power ratings and wiring.
The sketch measures A0 only; calculations are in the browser.

## Upload and use

1. Open `Uno_A0_Voltage_Power_Monitor/Uno_A0_Voltage_Power_Monitor.ino` in Arduino IDE.
2. Select **Arduino Uno** under **Tools → Board** and select its USB port under **Tools → Port**.
3. Check `ADC_REFERENCE_VOLTAGE` in the sketch. `5.0` is nominal; use the actual board analog reference for better accuracy.
4. Upload. The sketch sends a numeric A0 voltage about four times per second at 9600 baud.
5. To view a plot in Arduino IDE, open **Tools → Serial Plotter** and use 9600 baud.
6. To use the HTML page, close Serial Plotter/Monitor first. Open `index.html` through VS Code Live Server, visit its localhost URL in Chrome or Edge, click **Connect Arduino**, and choose the Uno's port.
7. The page shows voltage, current, and power and keeps the latest 120 power readings. Click **Clear graph** to clear the graph and values.

The Arduino IDE and browser generally cannot read the same serial port simultaneously. Disconnect the website and close its page before reopening Serial Plotter.
