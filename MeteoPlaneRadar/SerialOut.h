// =============================================================================
//  MeteoPlaneRadar
//  SerialOut - the serial log on BOTH ports at once.
//
//  The Waveshare 2.1" / 2.8C (like the 7") have two USB-C sockets: "USB" (the ESP32-S3's own USB, the
//  Arduino "Serial" with USB CDC on boot) and "UART" (UART0 through a USB-UART
//  bridge, "Serial0"). Everything the firmware logs goes to both, so it does
//  not matter which cable is plugged in.
//
//  Project: MeteoPlaneRadar - live aircraft radar
//  Author:  Petr / chiptron.cz   (vyvoj / development: chiptron.cz)
//  Web:     https://chiptron.cz
// =============================================================================
#pragma once
#include <Arduino.h>

class SerialTee : public Print {
 public:
  void begin(unsigned long baud);
  size_t write(uint8_t c) override;
  size_t write(const uint8_t* buf, size_t n) override;
  void flush() override;
};

extern SerialTee SerialOut;
