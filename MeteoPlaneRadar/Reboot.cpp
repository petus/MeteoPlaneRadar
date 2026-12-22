// =============================================================================
//  MeteoPlaneRadar
//  Restarts the firmware asks for itself - see Reboot.h.
//
//  Author:  Petr / chiptron.cz   (vyvoj / development: chiptron.cz)
// =============================================================================
#include "Reboot.h"
#include <esp_attr.h>
#include <esp_system.h>

#define REBOOT_MAGIC 0x52424F54UL   // "RBOT"

// Not cleared at reset; random after a power cut - the magic checks for that.
static RTC_NOINIT_ATTR uint32_t s_why;
static RTC_NOINIT_ATTR uint32_t s_check;

void Reboot_Now(RebootWhy why) {
  s_why = why;
  s_check = REBOOT_MAGIC ^ (uint32_t)why;
  delay(50);
  ESP.restart();
  for (;;) delay(1000);
}

const char* Reboot_LastText() {
  const uint32_t why = s_why;
  const bool ours = (s_check == (REBOOT_MAGIC ^ why));
  s_check = 0;
  if (!ours) return nullptr;
  // A power cut, the reset button or a brown-out is never "ours", whatever
  // RTC memory happens to hold.
  const esp_reset_reason_t r = esp_reset_reason();
  if (r == ESP_RST_POWERON || r == ESP_RST_EXT || r == ESP_RST_BROWNOUT) return nullptr;
  switch (why) {
    case RB_SETTINGS: return "restart na zadost (zmena nastaveni)";
    case RB_UPDATE:   return "restart po aktualizaci firmwaru";
    case RB_FACTORY:  return "restart po tovarnim resetu";
    case RB_DISPLAY:  return "restart - displej se neobnovil";
    case RB_AP_IDLE:  return "restart - pristupovy bod bez obsluhy";
    default:          return nullptr;
  }
}
