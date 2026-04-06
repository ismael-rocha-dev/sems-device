#ifndef WS_MANAGER_H
#define WS_MANAGER_H

// Establish a WebSocket connection to the NestJS server.
// Blocks until the connection succeeds, printing progress to Serial.
// Must be called after wifi_connect().
void ws_connect();

// Call this in loop(). Polls the WebSocket client and reconnects
// automatically if the connection has been lost.
void ws_check_connection();

// Send a JSON string to the server.
// Returns true if the message was sent successfully, false otherwise.
bool ws_send_json(const char* json);

#endif // WS_MANAGER_H
