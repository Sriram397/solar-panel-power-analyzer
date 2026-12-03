// Reads A0 and prints its voltage as one number per line.
// Keep A0 between Arduino GND and the 5V reference; use a divider if needed.
const float ADC_REFERENCE_VOLTAGE = 5.0;
const int ADC_MAX_COUNT = 1023;
const unsigned long SAMPLE_INTERVAL_MS = 250;

void setup() {
  Serial.begin(9600);
}

void loop() {
  static unsigned long previousSample = 0;
  const unsigned long now = millis();

  if (now - previousSample < SAMPLE_INTERVAL_MS) {
    return;
  }
  previousSample = now;

  const int adcCount = analogRead(A0);
  const float voltage = adcCount * ADC_REFERENCE_VOLTAGE / ADC_MAX_COUNT;
  Serial.println(voltage, 3);
}
