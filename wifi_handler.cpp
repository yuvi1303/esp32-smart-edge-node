#include <WiFi.h>
#include <HTTPClient.h>
#include "wifi_handler.h"
#include "eeprom_handler.h"

const char* WIFI_SSID     = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";
const char* HTTP_ENDPOINT = "https://httpbin.org/post";

bool wifiConnected = false;
extern uint16_t writeCount;

void wifiConnect() {
  Serial.println("\n[WiFi] Connecting to " + String(WIFI_SSID) + "...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  if (WiFi.status() == WL_CONNECTED) {
    wifiConnected = true;
    Serial.println();
    Serial.println("[WiFi] Connected!");
    Serial.print("[WiFi] IP Address: ");
    Serial.println(WiFi.localIP());
    Serial.print("[WiFi] RSSI: ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");
  } else {
    Serial.println("\n[WiFi] Connection failed.");
  }
}

void httpPost(float t, float h) {
  if (!wifiConnected) return;
  HTTPClient http;
  http.begin(HTTP_ENDPOINT);
  http.addHeader("Content-Type", "application/json");
  String payload = "{\"node_id\":\"esp32-edge-01\",";
  payload += "\"temp_C\":" + String(t, 1) + ",";
  payload += "\"hum_pct\":" + String(h, 1) + ",";
  payload += "\"write_index\":" + String(writeCount) + ",";
  payload += "\"uptime_ms\":" + String(millis()) + "}";
  Serial.println("\n[HTTP] POST -> " + String(HTTP_ENDPOINT));
  Serial.println("[HTTP] Payload: " + payload);
  int code = http.POST(payload);
  Serial.print("[HTTP] Response code: "); Serial.println(code);
  Serial.println(code > 0 ? "[HTTP] Transmission OK" : "[HTTP] Transmission failed");
  http.end();
}
