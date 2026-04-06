#ifndef MPU_MANAGER_H
#define MPU_MANAGER_H

// Initialize the MPU-6050 over I2C (SDA=21, SCL=22).
// Configures the accelerometer range to ±2g and a 21 Hz low-pass filter,
// which are appropriate settings for vibration monitoring.
// Blocks on failure, printing the error to Serial.
// Must be called after ws_connect().
void mpu_init();

// Call this in loop(). Non-blocking — reads the accelerometer and sends
// a JSON vibration payload over WebSocket at the rate defined by
// MPU_SAMPLE_INTERVAL_MS in config.h.
//
// JSON payload structure:
//   { "type": "vibration", "t": <millis>, "x": <g>, "y": <g>, "z": <g> }
//
//   type  — always "vibration"; allows the server to route by sensor type
//   t     — millis() uptime in ms; use as the X axis on the time-series plot
//   x/y/z — raw accelerometer axes in g (±2g range); each maps to a
//            distinct color on the 2D vibration graph
void mpu_read_and_send();

#endif // MPU_MANAGER_H
