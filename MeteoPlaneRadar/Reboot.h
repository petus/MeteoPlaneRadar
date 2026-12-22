// =============================================================================
//  MeteoPlaneRadar
//  Restarts the firmware asks for itself, and telling them apart after boot.
//
//  On ESP32 core 4.x (ESP-IDF 6) ESP.restart() resets the chip through the RTC
//  watchdog, so the next boot reported "WATCHDOG" for a perfectly ordinary
//  "restart after a settings change". Before restarting we leave a note in RTC
//  memory that survives the reset (not a power cut); the boot log reads it.
//
//  Author:  Petr / chiptron.cz   (vyvoj / development: chiptron.cz)
// =============================================================================
#pragma once
#include <Arduino.h>

enum RebootWhy : uint8_t {
  RB_SETTINGS = 1,   // settings changed (location, radar source, screens...)
  RB_UPDATE,         // a new firmware was uploaded
  RB_FACTORY,        // factory reset
  RB_DISPLAY,        // the display did not recover
  RB_AP_IDLE,        // set-up access point idle for too long
};

// Leave the note and restart. Does not return.
void Reboot_Now(RebootWhy why);

// Call once at boot: the reason text when the last reset was one we asked for,
// otherwise nullptr. Clears the note.
const char* Reboot_LastText();
