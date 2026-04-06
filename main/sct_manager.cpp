#include "sct_manager.h"
#include "ws_manager.h"
#include "config.h"

#include <Arduino.h>
#include <ArduinoJson.h>

// Number of samples used during the one-time startup bias calibration.
static const int CALIB_SAMPLES = 300;

// DC offset tracked by an IIR low-pass filter (in raw ADC counts).
// Seeded at startup and then updated continuously on every sample.
static double s_offset = 2048.0;   // sensible default (≈ 1.65 V)

// ─── Initialisation ──────────────────────────────────────────────────────────

void sct_init() {
  // Full-scale 0–3.3 V range on GPIO 34 (ADC1_CH6).
  analogSetPinAttenuation(SCT_ADC_PIN, ADC_11db);

  Serial.println("[SCT] Calibrating DC bias...");

  // Seed the IIR offset filter with a good initial value by averaging many
  // samples at startup (no load expected).  This lets the filter converge
  // almost instantly once real measurements begin.
  long sum = 0;
  for (int i = 0; i < CALIB_SAMPLES; i++) {
    sum += analogRead(SCT_ADC_PIN);
    delayMicroseconds(200);   // ~5 kHz, spreads samples over 60 ms
  }
  s_offset = (double)sum / CALIB_SAMPLES;

  Serial.printf("[SCT] Bias = %.1f counts (%.3f V)\n",
                s_offset,
                s_offset * (SCT_VREF / SCT_ADC_COUNTS));
}

// ─── Read & Send ─────────────────────────────────────────────────────────────
//
// Single-pass measurement over SCT_SAMPLE_WINDOW_MS (~100 ms ≈ 6 cycles @ 60 Hz).
//
// The DC bias is tracked *inline* using an IIR low-pass filter on every sample:
//     offset += (sample − offset) / 1024
//
// This eliminates the previous two-phase state machine that wasted a full
// 100 ms window just to recalibrate the bias, effectively doubling the
// measurement throughput (from ~5 to ~10 readings per second).

void sct_read_and_send() {
  const uint32_t window_start = millis();

  double   sum_sq = 0.0;
  uint32_t count  = 0;
  float    i_inst = 0.0f;

  while (millis() - window_start < SCT_SAMPLE_WINDOW_MS) {
    int raw = analogRead(SCT_ADC_PIN);

    // IIR low-pass filter continuously tracks the DC offset.
    // Alpha ≈ 1/1024 gives a very slow-moving average that follows thermal
    // drift and component ageing without reacting to the 60 Hz AC signal.
    s_offset += ((double)raw - s_offset) / 1024.0;

    // Subtract the offset to obtain the AC component, then convert from
    // raw ADC counts to volts across the burden resistor.
    float v_ac = ((double)raw - s_offset) * (SCT_VREF / SCT_ADC_COUNTS);

    sum_sq += (double)v_ac * v_ac;
    count++;
    i_inst = v_ac * SCT_ICAL;
  }

  // Compute RMS current.
  float irms = 0.0f;
  if (count > 0) {
    irms = sqrtf((float)(sum_sq / count)) * SCT_ICAL;
  }

  // Serialize and send.
  StaticJsonDocument<96> doc;
  doc["type"]         = "current";
  doc["time"]         = millis();
  doc["current_rms"]  = roundf(irms   * 1000.0f) / 1000.0f;
  doc["current_inst"] = roundf(i_inst * 1000.0f) / 1000.0f;

  char buf[96];
  serializeJson(doc, buf, sizeof(buf));
  ws_send_json(buf);

  Serial.printf("[SCT] RMS=%.3f A  I_inst=%.3f A  samples=%u  bias=%.1f\n",
                irms, i_inst, count, (float)s_offset);
}
