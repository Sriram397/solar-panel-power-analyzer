
void setup() {
  Serial.begin(115200);
}

void loop() {
  Serial.print("Hello World - Timestamp: ");
  Serial.print(millis() / 1000);
  Serial.println(" seconds");

  delay(1000);
}
