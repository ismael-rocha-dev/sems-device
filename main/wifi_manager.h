#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

// Attempt to connect to WiFi using credentials from config.h.
// Blocks until connected, printing progress to Serial.
void wifi_connect();

// Call this in loop(). Checks connection status and reconnects if dropped.
void wifi_check_connection();

#endif // WIFI_MANAGER_H
