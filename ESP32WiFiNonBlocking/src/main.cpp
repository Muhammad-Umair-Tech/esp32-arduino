#include <Arduino.h>
#include <WiFi.h>

#define WIFI_SSID "Ptcl Flash Fiber 4G"
#define WIFI_PASSWORD "G8kf7C56"

void setup() {
  Serial.begin(921600);
  pinMode(LED_BUILTIN, OUTPUT);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.println("Starting...");
}

bool isConnected = false;

void loop() {
  // If connected, run this block only once. Print "Connected." and turn the LED to on only once
  if (WiFi.status() == WL_CONNECTED && !isConnected) {
    Serial.println("Connected.");
    digitalWrite(LED_BUILTIN, HIGH);
    isConnected = true;
  }

  // If not connected, keep blinking the LED
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println(".");
    // digitalRead() reads the voltage of the LED. We use its opposite to blink the LED in one line
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
    delay(1000);
    isConnected = false;
  }
}
