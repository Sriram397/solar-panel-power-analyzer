#include <Wire.h>
#include <Adafruit_INA219.h>
#include <math.h>

const int I2C_SDA_PIN = 23;
const int I2C_SCL_PIN = 22;
const unsigned long SAMPLE_INTERVAL_MS = 500;

Adafruit_INA219 ina219;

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
}

void loop() {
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

  Serial.print("Voltage: ");
  Serial.print(busVoltageV, 3);
  Serial.print(" V | Current: ");
  Serial.print(currentMa, 3);
  Serial.print(" mA | Power: ");
  Serial.print(powerMw, 3);
  Serial.println(" mW");
}
