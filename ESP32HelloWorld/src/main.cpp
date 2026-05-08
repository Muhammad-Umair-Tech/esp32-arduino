#include <Arduino.h>

void setup() {
  // put your setup code here, to run once:
  Serial.begin(921600);
  Serial.println("Hello from Setup.");
}

void loop() {
  // put your main code here, to run repeatedly:
  delay(1000);
  Serial.println("Hello from Loop.");
}
