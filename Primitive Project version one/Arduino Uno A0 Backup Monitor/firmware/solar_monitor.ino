/*
  Arduino Uno R3: measure the voltage at A0 and stream it over USB serial.

  Set ADC_REFERENCE_VOLTAGE to the actual analog reference voltage. The Uno's
  default reference is AVcc (nominally 5 V). ADC_RESOLUTION is 1023 for its
  10-bit ADC. A0 itself must always stay between GND and the 5 V rail.
*/

const float ADC_REFERENCE_VOLTAGE = 5.0;
const int ADC_RESOLUTION = 1023;
const int INPUT_PIN = A0;
const unsigned long SAMPLE_INTERVAL_MS = 250;

void setup() {
  Serial.begin(9600);
  Serial.println(F("A0_VOLTAGE"));
}

void loop() {
  static unsigned long previousSampleTime = 0;
  const unsigned long now = millis();

  if (now - previousSampleTime < SAMPLE_INTERVAL_MS) {
    return;
  }
  previousSampleTime = now;

  if (ADC_REFERENCE_VOLTAGE <= 0.0 || ADC_RESOLUTION <= 0) {
    return;
  }

  const int adcCount = analogRead(INPUT_PIN);
  if (adcCount < 0 || adcCount > ADC_RESOLUTION) {
    return;
  }

  const float a0Voltage =
      adcCount * ADC_REFERENCE_VOLTAGE / ADC_RESOLUTION;
  Serial.println(a0Voltage, 3);
}
