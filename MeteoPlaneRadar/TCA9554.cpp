// =============================================================================
//  MeteoPlaneRadar
//  TCA9554 I/O expander (LCD reset / CS / power control).
//
//  Project: MeteoPlaneRadar - live aircraft radar on a round touchscreen
//  Author:  Petr / chiptron.cz   (vyvoj / development: chiptron.cz)
//  Web:     https://chiptron.cz
//  Boards:  Waveshare ESP32-S3-Touch-LCD-2.1 and -2.8C (identical here:
//           same chip, same address, same EXIO assignment on both)
// =============================================================================
#include "TCA9554.h"
#include "SerialOut.h"

// Shadow copy of the output register (we flip individual bits).
static uint8_t s_output = 0xFF;

static bool writeReg(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(TCA9554_ADDR);
  Wire.write(reg);
  Wire.write(val);
  return Wire.endTransmission() == 0;
}

// ok = false means the expander did not answer; the value is then meaningless
// (a failed read used to come back as 0xFF, which looks like a valid register).
static uint8_t readReg(uint8_t reg, bool* ok = nullptr) {
  if (ok) *ok = false;
  Wire.beginTransmission(TCA9554_ADDR);
  Wire.write(reg);
  if (Wire.endTransmission() != 0) return 0xFF;
  if (Wire.requestFrom((int)TCA9554_ADDR, 1) != 1) return 0xFF;
  if (!Wire.available()) return 0xFF;
  if (ok) *ok = true;
  return Wire.read();
}

void TCA9554_Init() {
  // 0 = output for every pin
  writeReg(TCA9554_CONFIG_REG, 0x00);
  // Everything high except EXIO8 - that is the buzzer, and high would beep.
  s_output = 0x7F;
  writeReg(TCA9554_OUTPUT_REG, s_output);
}

bool TCA9554_SetPin(uint8_t pin, bool high) {
  // pin 1-8 -> bit 0-7
  uint8_t bit = pin - 1;
  // The buzzer task (Buzzer.cpp) flips EXIO8 from another task, so the shadow
  // register is changed under a lock; Wire has a lock of its own.
  static portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;
  portENTER_CRITICAL(&mux);
  if (high) s_output |= (1 << bit);
  else      s_output &= ~(1 << bit);
  const uint8_t val = s_output;
  portEXIT_CRITICAL(&mux);
  // Two tries: this register carries the display's reset and chip-select
  // lines, so a dropped write is not something to shrug off.
  if (writeReg(TCA9554_OUTPUT_REG, val)) return true;
  delay(2);
  if (writeReg(TCA9554_OUTPUT_REG, val)) return true;
  SerialOut.println("TCA9554: zapis selhal");
  return false;
}

bool TCA9554_Verify() {
  bool ok = false;
  uint8_t now = readReg(TCA9554_OUTPUT_REG, &ok);
  if (!ok) {
    SerialOut.println("TCA9554: expander neodpovida");
    return false;
  }
  if (now == s_output) return true;
  // The register drifted from what we last wrote. Either a write got corrupted
  // or the chip reset itself. Whatever the cause, some of those bits are the
  // display's power and reset - put them back.
  SerialOut.printf("TCA9554: registr se rozesel (cteno 0x%02X, ocekavano 0x%02X), opravuji\n",
                now, s_output);
  writeReg(TCA9554_CONFIG_REG, 0x00);      // all pins outputs again
  writeReg(TCA9554_OUTPUT_REG, s_output);
  return false;
}
