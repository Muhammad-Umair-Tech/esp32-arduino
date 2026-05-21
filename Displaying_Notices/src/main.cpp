#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <WiFiManager.h>
#include <WebServer.h>
#include <HTTPClient.h>
#include <LiquidCrystal_I2C.h>
#include <Preferences.h>  // for saving to ESP32 memory

LiquidCrystal_I2C lcd(0x27, 20, 4);
WebServer server(80);
Preferences preferences;

String currentNotice = "E-Notice Board Ready";
String djangoIP = "";  // default — changes via portal
String fetchURL = "";

void scrollText(int row, String message, int delayTime) {
  String padded = message + "                    ";
  for (int i = 0; i <= (int)padded.length() - 20; i++) {
    lcd.setCursor(0, row);
    lcd.print(padded.substring(i, i + 20));
    delay(delayTime);
  }
}

void displayNoticeMultiRow(String notice) {
  lcd.clear();

  // Pad so we always have enough to fill 4 rows while scrolling
  String padded = "                    " + notice + "                    ";
  int len = padded.length();

  // Scroll the text across all 4 rows simultaneously
  // Each row shows a 20-char window, offset by one row-width (20 chars)
  for (int i = 0; i <= len - 20; i++) {
    for (int row = 0; row < 4; row++) {
      int start = i + (row * 20);  // each row is offset by 20 chars
      if (start + 20 <= len) {
        lcd.setCursor(0, row);
        lcd.print(padded.substring(start, start + 20));
      } else {
        lcd.setCursor(0, row);
        lcd.print("                    ");  // blank out row if no more text
      }
    }
    delay(300);
  }
}

void displayNotice(String notice) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("  ** New Notice **  ");  // header on row 0
  delay(1000);
  lcd.clear();
  displayNoticeMultiRow(notice);     // scroll across all 4 rows
}


void handleRoot() {
  server.send(200, "text/plain", "ESP32 Notice Board Running!");
}

void checkResetButton() {
  if (digitalRead(0) == LOW) {
    delay(3000);
    if (digitalRead(0) == LOW) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Resetting WiFi..");
      WiFiManager wm;
      wm.resetSettings();
      preferences.clear();  // clear saved Django IP too
      delay(1000);
      ESP.restart();
    }
  }
}

void fetchNotices() {
  HTTPClient http;
  http.begin(fetchURL);
  int code = http.GET();
  if (code == 200) {
    String payload = http.getString();
    Serial.println(payload);
    displayNotice(payload);
  } else {
    Serial.println("HTTP Error: " + String(code));
  }
  http.end();
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  pinMode(0, INPUT_PULLUP);

  Wire.begin(21, 22);
  lcd.init();
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("E-Notice Board");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(1000);

  // Load saved Django IP from memory
  preferences.begin("noticeboard", false);
  djangoIP = preferences.getString("djangoIP", "192.168.100.13");
  Serial.println("Saved Django IP: " + djangoIP);

  WiFiManager wm;

  // ── Custom parameter — Django Server IP field ─────────────
  // This adds a text box in the WiFiManager portal!
  WiFiManagerParameter djangoIPParam(
    "djangoip",           // ID
    "Django Server IP",   // Label shown on portal
    djangoIP.c_str(),     // Default value
    40                    // Max length
  );
  wm.addParameter(&djangoIPParam);

  // No static IP — let router assign automatically
  // This means no need to change IP ranges manually!

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Connect to:");
  lcd.setCursor(0, 1);
  lcd.print("NoticeBoard-Setup");

  bool connected = wm.autoConnect("NoticeBoard-Setup");

  if (connected) {
    // Save the Django IP entered in portal
    djangoIP = djangoIPParam.getValue();
    preferences.putString("djangoIP", djangoIP);
    Serial.println("Django IP saved: " + djangoIP);

    // Build fetch URL automatically from entered IP
    fetchURL = "http://" + djangoIP + ":8000/esp/notices";
    Serial.println("Fetch URL: " + fetchURL);

    Serial.println("Connected! IP: " + WiFi.localIP().toString());

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("WiFi Connected!");
    lcd.setCursor(0, 1);
    lcd.print(WiFi.localIP().toString());
    delay(2000);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("ESP32 IP:");
    lcd.setCursor(0, 1);
    lcd.print(WiFi.localIP().toString());
    delay(3000);

    // Fetch notices
    fetchNotices();

    server.on("/", handleRoot);
    server.begin();
    Serial.println("ESP32 server started!");

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("E-Notice Board");
    lcd.setCursor(0, 1);
    lcd.print("Ready!");

  } else {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("WiFi Failed!");
    lcd.setCursor(0, 1);
    lcd.print("Restarting...");
    delay(3000);
    ESP.restart();
  }
}

unsigned long lastFetch = 0;

void loop() {
  server.handleClient();
  checkResetButton();

  if (millis() - lastFetch > 5000) {
    fetchNotices();
    lastFetch = millis();
  }
}