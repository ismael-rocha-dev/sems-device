#include "mpu_manager.h"
#include "ws_manager.h"
#include "config.h"

#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <ArduinoJson.h>

static Adafruit_MPU6050 mpu;

void mpu_init() {
  Wire.begin(MPU_SDA_PIN, MPU_SCL_PIN);

  Serial.println("[MPU] Initializing MPU-6050...");

  while (!mpu.begin(MPU6050_I2CADDR_DEFAULT)) {
    Serial.println("[MPU] Sensor not found. Check wiring. Retrying in 2s...");
    delay(2000);
  }

  // ±2g range: highest sensitivity, best resolution for vibration detection
  mpu.setAccelerometerRange(MPU6050_RANGE_2_G);

  // 21 Hz low-pass filter: attenuates high-frequency noise while preserving
  // vibration content well above the 10 Hz sampling rate
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  Serial.println("[MPU] MPU-6050 initialized.");
}

void mpu_read_and_send() {
  static unsigned long last_send_ms = 0;

  if (millis() - last_send_ms < MPU_SAMPLE_INTERVAL_MS) {
    return;
  }
  last_send_ms = millis();

  sensors_event_t accel, gyro, temp;
  mpu.getEvent(&accel, &gyro, &temp);

  // Build the JSON payload.
  // Capacity: type(~12) + t(~10) + x/y/z(~3×8) = ~56 bytes.
  // 96 bytes gives comfortable headroom.
  StaticJsonDocument<96> doc;
  doc["type"] = "vibration";
  doc["t"]    = millis();
  doc["x"]    = roundf(accel.acceleration.x * 100.0f) / 100.0f;
  doc["y"]    = roundf(accel.acceleration.y * 100.0f) / 100.0f;
  doc["z"]    = roundf(accel.acceleration.z * 100.0f) / 100.0f;

  char buf[96];
  serializeJson(doc, buf, sizeof(buf));

  if (!ws_send_json(buf)) {
    Serial.println("[MPU] Failed to send vibration data.");
  }
}
