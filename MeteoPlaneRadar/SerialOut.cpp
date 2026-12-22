// =============================================================================
//  MeteoPlaneRadar
//  SerialOut - see SerialOut.h.
//
//  Project: MeteoPlaneRadar - live aircraft radar
//  Author:  Petr / chiptron.cz   (vyvoj / development: chiptron.cz)
//  Web:     https://chiptron.cz
// =============================================================================
#include "SerialOut.h"

SerialTee SerialOut;

// With "USB CDC On Boot" enabled, Serial is the native USB port and Serial0 is
// UART0. With it disabled both names are the same UART - then write only once.
#if ARDUINO_USB_CDC_ON_BOOT
#define SO_BOTH 1
#else
#define SO_BOTH 0
#endif

void SerialTee::begin(unsigned long baud) {
  Serial.begin(baud);
#if SO_BOTH
  Serial0.begin(baud);
  // A USB port with no computer listening must not hold the firmware up.
  Serial.setTxTimeoutMs(0);
#endif
}

size_t SerialTee::write(uint8_t c) {
#if SO_BOTH
  Serial0.write(c);
#endif
  return Serial.write(c);
}

size_t SerialTee::write(const uint8_t* buf, size_t n) {
#if SO_BOTH
  Serial0.write(buf, n);
#endif
  return Serial.write(buf, n);
}

void SerialTee::flush() {
  Serial.flush();
#if SO_BOTH
  Serial0.flush();
#endif
}
