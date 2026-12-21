#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

const char* SSID = "WIFI_NAME";
const char* PASS = "WIFI_PASS";
const char* URL = "https://PING_URL";

void setup() {
  WiFi.begin(SSID, PASS);
  while (WiFi.status() != WL_CONNECTED) delay(500);
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClientSecure client;
    HTTPClient http;
  
    client.setInsecure();
    http.begin(client, URL);
    http.GET();
    http.end();
  }
  delay(10000);
}
