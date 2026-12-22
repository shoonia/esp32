#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

const char* SSID = "WIFI_NAME";
const char* PASS = "WIFI_PASS";

const char* URL = "https://PING_URL";
const char* API_KEY = "API_KEY";

void setup() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, PASS);
  while (WiFi.status() != WL_CONNECTED) delay(1000);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.reconnect();
    delay(2000);
    return;
  }

  WiFiClientSecure client;
  HTTPClient http;

  client.setInsecure();
  http.setTimeout(5000);

  if (http.begin(client, URL)) {
    http.addHeader("x-api-key", API_KEY);
    http.GET();
    http.end();
  }

  delay(10000);
}
