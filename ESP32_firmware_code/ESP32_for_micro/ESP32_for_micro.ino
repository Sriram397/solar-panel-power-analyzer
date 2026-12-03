#include <Wire.h>
#include <Adafruit_INA219.h>
#include <math.h>
#include <WiFi.h>
#include <WebServer.h>
#include "web_page.h"

const int I2C_SDA_PIN = 23;
const int I2C_SCL_PIN = 22;
const unsigned long SAMPLE_INTERVAL_MS = 500;
const char *WIFI_SSID = "ESP32-INA219";
const char *WIFI_PASSWORD = "ina219test";
const IPAddress LOCAL_IP(192, 168, 4, 1);
const IPAddress GATEWAY(192, 168, 4, 1);
const IPAddress SUBNET(255, 255, 255, 0);

Adafruit_INA219 ina219;
WebServer server(80);
String latestReading;
bool webServerReady = false;

void setup() {
  Serial.begin(115200);
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

  if (!ina219.begin()) {
    Serial.println("ERROR: INA219 not detected. Check VCC, GND, SDA, and SCL.");
    while (true) {
      delay(1000);
    }
  }

  // Confirm this calibration matches the shunt on the actual INA219 breakout.
  ina219.setCalibration_32V_2A();
  Serial.println("INA219 ready; output: bus voltage | current | power");

  WiFi.mode(WIFI_AP);
  if (!WiFi.softAPConfig(LOCAL_IP, GATEWAY, SUBNET) ||
      !WiFi.softAP(WIFI_SSID, WIFI_PASSWORD)) {
    Serial.println("ERROR: Wi-Fi access point failed; Serial measurements will continue.");
    return;
  }

  server.on("/", HTTP_GET, []() {
    server.send_P(200, "text/html", INDEX_HTML);
  });
  server.on("/data", HTTP_GET, []() {
    server.send(200, "text/plain; charset=utf-8",
                latestReading.length() ? latestReading : "Waiting for INA219 reading...");
  });
  server.begin();
  webServerReady = true;
}

void loop() {
  if (webServerReady) {
    server.handleClient();
  }

  static unsigned long previousSampleTime = 0;
  const unsigned long now = millis();

  if (now - previousSampleTime < SAMPLE_INTERVAL_MS) {
    return;
  }
  previousSampleTime = now;

  // Report measurement magnitudes; this intentionally discards polarity.
  const float busVoltageV = fabsf(ina219.getBusVoltage_V());
  const float currentMa = fabsf(ina219.getCurrent_mA());
  const float powerMw = busVoltageV * currentMa;

  latestReading = "Voltage: ";
  latestReading += String(busVoltageV, 3);
  latestReading += " V | Current: ";
  latestReading += String(currentMa, 3);
  latestReading += " mA | Power: ";
  latestReading += String(powerMw, 3);
  latestReading += " mW";

  Serial.print("Voltage: ");
  Serial.print(busVoltageV, 3);
  Serial.print(" V | Current: ");
  Serial.print(currentMa, 3);
  Serial.print(" mA | Power: ");
  Serial.print(powerMw, 3);
  Serial.println(" mW");
}
