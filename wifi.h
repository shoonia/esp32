#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

const char* SSID = "WIFI_NAME";
const char* PASS = "WIFI_PASS";

const char* URL = "https://PING_URL";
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

  do {
    delay(1000);
  } while (WiFi.status() != WL_CONNECTED);
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClientSecure client;
    HTTPClient http;

    client.setInsecure();
    http.setTimeout(5000);

    if (http.begin(client, URL)) {
      http.addHeader("x-api-key", API_KEY);
      http.GET();
      http.end();
      blinkLed();
    }
  }
  delay(9500);
}
