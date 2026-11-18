# Simple A0 Voltage Monitor

Reads the Arduino Uno's A0 analog input and shows its voltage as a live graph in a basic local HTML page. The sketch also prints one numeric reading per line, so Arduino IDE's **Serial Plotter** can graph it.

## Wiring and safety

| Connection | Goes to |
|---|---|
| Signal being measured | A0, only if it stays between 0 V and 5 V |
| Signal ground / negative | Arduino GND |
| Arduino USB | Computer |

Never apply more than the Arduino's 5 V reference to A0 or a voltage below GND. If measuring a source that may be higher than 5 V, use a properly calculated and rated voltage divider between source positive and A0, with source negative connected to Arduino GND. Check the source's maximum voltage, resistor voltage and power ratings, and wiring before connecting. The website and sketch display the voltage **at A0**; they do not scale it back to the source voltage.

## Upload and plot in Arduino IDE

1. Open `a0_voltage_monitor.ino` in Arduino IDE.
2. Select **Arduino Uno** under **Tools → Board** and select its USB port under **Tools → Port**.
3. Check `ADC_REFERENCE_VOLTAGE` near the top of the sketch. `5.0` is a nominal Uno AVcc value; adjust it to the actual reference for better accuracy.
4. Upload the sketch.
5. To graph in the IDE, open **Tools → Serial Plotter** and set its baud rate to **9600**. The sketch prints only numeric lines, which the Plotter can graph directly.

## View it on the website

The browser and Arduino IDE cannot normally use the same serial port simultaneously. Close Serial Plotter/Monitor before connecting the website.

1. Open this folder in VS Code and run `index.html` with the Live Server extension.
2. Open the page in Chrome or Edge at `localhost`.
3. Click **Connect Arduino** and select the Uno's port.
4. The page shows the current A0 voltage and graphs the latest 120 readings.

To switch back to Serial Plotter, disconnect on the page and close it before reopening the IDE Plotter.
