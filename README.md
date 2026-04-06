# ESP32 Equipment Monitoring

This project implements code for monitoring electrical equipment variables using an ESP32. It measures parameters such as vibration, temperature, current, and voltage in real time, and sends the data to a webserver via websockets. While the initial focus is on these variables, the system is designed to support monitoring of different variables as needed in the future.

## Getting Started

1. **Install ESP32 Boards Support:**
   - Open Arduino IDE.
   - Go to `File > Preferences`.
   - In "Additional Boards Manager URLs" add:
     `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
   - Go to `Tools > Board > Boards Manager` and install the "esp32" package by Espressif Systems.

2. **Open This Project:**
   - Open this folder (or just `main.ino`) as a sketch in the Arduino IDE.
   - Ensure the sketch file is named `main.ino`.

3. **Select Your Board:**
   - Go to `Tools > Board` and pick your ESP32 model.

4. **Upload & Run:**
   - Click `Verify` to build, then `Upload` to flash your board.

## Contents
- `main.ino`: Minimal required setup and loop functions for Arduino projects.

---
This starter is meant to provide a base for new ESP32 Arduino projects. Add your own functionality inside setup() and loop()!
