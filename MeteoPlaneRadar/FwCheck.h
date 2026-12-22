// =============================================================================
//  MeteoPlaneRadar Panel
//  New firmware notice: asks GitHub for the latest release now and then and
//  tells whether it is newer than the running FW_VERSION. A notice only - the
//  update itself is still done by hand (web "Firmware update").
//
//  Author:  Petr / chiptron.cz   (vyvoj / development: chiptron.cz)
// =============================================================================
#pragma once
#include <Arduino.h>

void        FwCheck_Tick();
// "1.1.0" when a newer release exists, otherwise nullptr.
const char* FwCheck_Newer();
// Link to that release page ("" when unknown).
const char* FwCheck_Url();
