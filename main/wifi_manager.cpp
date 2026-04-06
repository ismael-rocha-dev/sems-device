#include "wifi_manager.h"
#include "config.h"
#include <WiFi.h>

static const unsigned long RECONNECT_DELAY_MS = 5000;

void wifi_connect() {
  Serial.println("[WiFi] Connecting to: " + String(WIFI_SSID));
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("[WiFi] Connected!");
  Serial.print("[WiFi] IP address: ");
  Serial.println(WiFi.localIP());
}

void wifi_check_connection() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("[WiFi] Connection lost. Reconnecting...");
    WiFi.disconnect();
    delay(RECONNECT_DELAY_MS);
    wifi_connect();
  }
}
