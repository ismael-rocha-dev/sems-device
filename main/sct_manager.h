#ifndef SCT_MANAGER_H
#define SCT_MANAGER_H

// Initialises the ADC pin and auto-calibrates the DC bias offset.
void sct_init();

// Non-blocking. Computes current RMS over a 100 ms window and sends
// the result (plus the last instantaneous voltage sample) via WebSocket.
// Call this every loop iteration.
void sct_read_and_send();

#endif
