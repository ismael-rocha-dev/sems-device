#include "ws_manager.h"
#include "config.h"
#include <ArduinoWebsockets.h>

using namespace websockets;

static WebsocketsClient ws_client;
static bool ws_connected = false;

static const unsigned long WS_RECONNECT_DELAY_MS = 5000;

static void on_message(WebsocketsMessage message) {
  Serial.println("[WS] Message received: " + message.data());
}

static void on_event(WebsocketsEvent event, String data) {
  switch (event) {
    case WebsocketsEvent::ConnectionOpened:
      ws_connected = true;
      Serial.println("[WS] Connection opened.");
      break;
    case WebsocketsEvent::ConnectionClosed:
      ws_connected = false;
      Serial.println("[WS] Connection closed.");
      break;
    case WebsocketsEvent::GotPing:
      Serial.println("[WS] Got ping.");
      break;
    case WebsocketsEvent::GotPong:
      Serial.println("[WS] Got pong.");
      break;
  }
}

void ws_connect() {
  ws_client.onMessage(on_message);
  ws_client.onEvent(on_event);

  String url = String("ws://") + WS_SERVER_IP + ":" + WS_SERVER_PORT + WS_SERVER_PATH;
  Serial.println("[WS] Connecting to: " + url);

  while (!ws_client.connect(WS_SERVER_IP, WS_SERVER_PORT, WS_SERVER_PATH)) {
    Serial.println("[WS] Connection failed. Retrying in " +
                   String(WS_RECONNECT_DELAY_MS / 1000) + "s...");
    delay(WS_RECONNECT_DELAY_MS);
  }

  Serial.println("[WS] Connected!");
}

void ws_check_connection() {
  if (ws_client.available()) {
    ws_client.poll();
  } else {
    if (ws_connected) {
      Serial.println("[WS] Connection lost. Reconnecting...");
    }
    delay(WS_RECONNECT_DELAY_MS);
    ws_connect();
  }
}

bool ws_send_json(const char* json) {
  if (!ws_client.available()) {
    Serial.println("[WS] Cannot send — not connected.");
    return false;
  }

  bool ok = ws_client.send(json);
  if (!ok) {
    Serial.println("[WS] Send failed.");
  }
  return ok;
}
