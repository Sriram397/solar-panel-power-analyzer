#ifndef ESP32_FOR_MICRO_WEB_PAGE_H
#define ESP32_FOR_MICRO_WEB_PAGE_H

#include <pgmspace.h>

const char INDEX_HTML[] PROGMEM = R"HTML(
<!doctype html>
<html lang="en">
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>ESP32 Power Readings</title>
<pre id="data">Waiting for INA219 reading...</pre>
<script>
const output = document.getElementById("data");
async function update() {
  try {
    const response = await fetch("/data", { cache: "no-store" });
    output.textContent = await response.text();
  } catch (error) {
    output.textContent = `Connection error: ${error.message}`;
  }
}
update();
setInterval(update, 500);
</script>
</html>
)HTML";

#endif
