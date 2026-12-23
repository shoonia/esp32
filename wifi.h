#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

const char* SSID = "WIFI_NAME";
const char* PASS = "WIFI_PASS";

const char* PING_URL = "https://PING_URL";
const char* API_KEY = "API_KEY";

constexpr int LED_PIN = 8;

void blinkLed() {
  digitalWrite(LED_PIN, LOW);
  delay(500);
  digitalWrite(LED_PIN, HIGH);
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);

  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, PASS);
  WiFi.setAutoReconnect(true);
  WiFi.setSleep(false);
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);

  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, PASS);
  WiFi.setAutoReconnect(true);
  WiFi.setSleep(false);
}

void loop() {
  if (WiFi.isConnected()) {
    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient http;
    http.setTimeout(5000);

    if (http.begin(client, PING_URL)) {
      http.addHeader("x-api-key", API_KEY);
      int code = http.GET();
      http.end();

      if (code == 204) {
        blinkLed();
      }
    }
    delay(9500);
  } else {
    delay(1000);
  }
}
