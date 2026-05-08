#include <Arduino.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>

#define WIFI_SSID ""
#define WIFI_PASSWORD ""

AsyncWebServer server(80); // Creating a web server
String currentMessage = "No notices yet";

// ESP static IP details
IPAddress local_IP(192, 168, 1, 184); 
IPAddress gateway(192, 168, 1, 1);
IPAddress subnet(255, 255, 255, 0);

void setup() {
  Serial.begin(921600);

  if (!WiFi.config(local_IP, gateway, subnet)) {
    Serial.println("STA Failed to configure");
  }

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  // Wait for connection
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected. IP: " + WiFi.localIP().toString());

  // Setting up a URL endpoint on which the ESP listens for text
  server.on("/get-notice", HTTP_GET, [](AsyncWebServerRequest *request) {
    if (request->hasParam("message")) {
      currentMessage = request->getParam("message")->value();
      Serial.println("New Notice: " + currentMessage);
      request->send(200, "text/plain", "OK");
    } else {
      request->send(400, "text/plain", "Missing message parameter.");
    }
  });

  server.begin();
}

void loop() {
 
}