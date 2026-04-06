#include "wifi_manager.h"
#include "ws_manager.h"
#include "mpu_manager.h"
#include "sct_manager.h"

void setup() {
  Serial.begin(115200);
  wifi_connect();
  ws_connect();
  // mpu_init();
  sct_init();
}

void loop() {
  wifi_check_connection();
  ws_check_connection();
  // mpu_read_and_send();
  sct_read_and_send();
}
