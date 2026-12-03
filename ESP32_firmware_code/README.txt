ESP32 + INA219 WEB READOUT

For fresh-laptop dependencies, installation steps, and optional terminal
commands, see SETUP.txt.

The ESP32 hosts this page itself. No Python bridge, separate local server, or
serial-port selection is required. The Serial Monitor output format remains:

Voltage: <value> V | Current: <value> mA | Power: <value> mW

START
=====

1. Install the Adafruit INA219 library in Arduino IDE.
2. Open ESP32_for_micro/ESP32_for_micro.ino. Keep web_page.h beside the sketch.
3. Select your ESP32 DevKit board and its USB port, then upload the sketch.
4. On your phone or computer, connect to the ESP32 Wi-Fi network:
   Network: ESP32-INA219
   Password: ina219test
5. In that device's browser, open:
   http://192.168.4.1

The page updates every 500 ms with the latest INA219 reading. Keep Serial
Monitor at 115200 baud to see readings over USB. The sketch continues printing
the measurement line to Serial Monitor every 500 ms regardless of whether a
browser is connected. The browser connects directly to the ESP32's Wi-Fi
access point; internet access is not required while connected to it.

The sketch's HTTP server uses port 80. The URL is HTTP, not HTTPS; HTTPS is not
needed for this local ESP32 access-point page.

For the browser, the user needs the Wi-Fi network name, its password, and the
URL above (http://192.168.4.1). The access-point IP is explicitly set by the
sketch and stays the same when the device is moved to another location.

Gauge ranges were selected from the 3,849 readings in the root-level
"serial monitor sample output.txt": observed voltage 0.012-0.940 V, current
0-2.3 mA, and power 0-2.162 mW. The display scales start at zero and end at
1.00 V, 2.00 mA, and 1.70 mW, respectively. These are display scales, not
sensor or hardware limits. The sample current peak (2.3 mA) and power peak
(2.162 mW) exceed their dial ranges. If a reading exceeds its dial range, the
arc caps and the page flags it while continuing to show the actual numeric
value. Serial output is unchanged.

Upload the sketch again after editing the dashboard or its embedded copy in
ESP32_for_micro/web_page.h. The ESP32 serves the embedded page, so changes to
index.html alone do not update the page running on the board.
