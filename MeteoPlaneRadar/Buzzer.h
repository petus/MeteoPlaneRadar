// =============================================================================
//  MeteoPlaneRadar
//  The onboard buzzer (Waveshare 2.1" and 2.8C: EXIO8 on the TCA9554).
//
//  It is an active buzzer - EXIO8 high = sound, low = quiet - so it can only
//  beep: a short pattern per kind of event, so one can tell them apart without
//  looking. Off by default; every kind is switched on separately on the web,
//  and nothing sounds during the night.
//
//  The patterns are played by a small task of their own, so a beep is always
//  as long as it should be, even while loop() sits in a download for seconds.
//
//  Project: MeteoPlaneRadar - live aircraft radar on a round touchscreen
//  Author:  Petr / chiptron.cz   (vyvoj / development: chiptron.cz)
//  Web:     https://chiptron.cz
// =============================================================================
#pragma once
#include <Arduino.h>

enum BeepKind : uint8_t {
  BZ_TEST = 0,
  BZ_PLANE,        // aircraft nearby / in the window view   - one short
  BZ_MIL,          // military aircraft                      - two short
  BZ_SQUAWK,       // emergency squawk 7500/7600/7700        - three long
  BZ_STORM,        // storm coming                           - two medium
  BZ_PRINT_OK,     // print finished                         - one long
  BZ_PRINT_FAIL,   // print failed or paused                 - three long
};

void Buzzer_Begin();                 // after TCA9554_Init()
// Beep for this kind of event - if the buzzer and this kind are on and it is
// not night. BZ_TEST always sounds (the web test button).
void Buzzer_Alert(BeepKind k);
// Called from loop(): watches what has no event of its own - a storm starting
// and an aircraft starting to squawk an emergency code.
void Buzzer_Tick();
