// =============================================================================
//  MeteoPlaneRadar
//  The onboard buzzer - see Buzzer.h.
//
//  Project: MeteoPlaneRadar - live aircraft radar on a round touchscreen
//  Author:  Petr / chiptron.cz   (vyvoj / development: chiptron.cz)
//  Web:     https://chiptron.cz
// =============================================================================
#include "Buzzer.h"
#include "TCA9554.h"
#include "Settings.h"
#include "SerialOut.h"
#include "StormWatch.h"
#include "ADSB.h"
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/idf_additions.h>   // xTaskCreatePinnedToCoreWithCaps
#include <esp_heap_caps.h>

// Patterns: on, off, on, off, ... in ms, ending with 0.
static const uint16_t P_TEST[]       = { 150, 0 };
static const uint16_t P_PLANE[]      = { 80, 0 };
static const uint16_t P_MIL[]        = { 80, 120, 80, 0 };
static const uint16_t P_SQUAWK[]     = { 400, 200, 400, 200, 400, 0 };
static const uint16_t P_STORM[]      = { 250, 150, 250, 0 };
static const uint16_t P_PRINT_OK[]   = { 350, 0 };
static const uint16_t P_PRINT_FAIL[] = { 400, 200, 400, 200, 400, 0 };

static const uint16_t* patternOf(BeepKind k) {
  switch (k) {
    case BZ_PLANE:      return P_PLANE;
    case BZ_MIL:        return P_MIL;
    case BZ_SQUAWK:     return P_SQUAWK;
    case BZ_STORM:      return P_STORM;
    case BZ_PRINT_OK:   return P_PRINT_OK;
    case BZ_PRINT_FAIL: return P_PRINT_FAIL;
    default:            return P_TEST;
  }
}

static QueueHandle_t s_q = nullptr;

static void task(void*) {
  uint8_t k;
  for (;;) {
    if (xQueueReceive(s_q, &k, portMAX_DELAY) != pdTRUE) continue;
    const uint16_t* p = patternOf((BeepKind)k);
    for (int i = 0; p[i]; i++) {
      const bool on = (i % 2) == 0;
      TCA9554_SetPin(EXIO_BUZZER, on);
      vTaskDelay(pdMS_TO_TICKS(p[i]));
    }
    TCA9554_SetPin(EXIO_BUZZER, false);      // always ends quiet
    vTaskDelay(pdMS_TO_TICKS(300));          // two patterns never run together
  }
}

void Buzzer_Begin() {
  if (s_q) return;
  TCA9554_SetPin(EXIO_BUZZER, false);
  s_q = xQueueCreate(2, sizeof(uint8_t));
  if (!s_q) return;
  TaskHandle_t h = nullptr;
  if (xTaskCreatePinnedToCoreWithCaps(task, "buzzer", 3072, nullptr, 2, &h, 1,
                                      MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT) != pdPASS)
    xTaskCreatePinnedToCore(task, "buzzer", 3072, nullptr, 2, &h, 1);
}

static bool wanted(BeepKind k) {
  if (k == BZ_TEST) return true;
  if (!Settings_BeepOn()) return false;
  if (Settings_IsNight()) return false;      // quiet at night, always
  switch (k) {
    case BZ_PLANE:      return Settings_BeepFlag(BEEP_F_PLANE);
    case BZ_MIL:        return Settings_BeepFlag(BEEP_F_MIL);
    case BZ_SQUAWK:     return Settings_BeepFlag(BEEP_F_SQUAWK);
    case BZ_STORM:      return Settings_BeepFlag(BEEP_F_STORM);
    case BZ_PRINT_OK:   return Settings_BeepFlag(BEEP_F_PRINT_OK);
    case BZ_PRINT_FAIL: return Settings_BeepFlag(BEEP_F_PRINT_FAIL);
    default:            return false;
  }
}

void Buzzer_Alert(BeepKind k) {
  if (!s_q || !wanted(k)) return;
  const uint8_t v = (uint8_t)k;
  if (xQueueSend(s_q, &v, 0) == pdTRUE)
    SerialOut.printf("PIP: %u\n", (unsigned)k);
}

// --- Events without an event of their own ------------------------------------
// The last few aircraft that already beeped for an emergency code, so one
// squawking aircraft beeps once, not every poll.
#define SQ_SEEN_N 4
static char s_sqSeen[SQ_SEEN_N][8];
static int  s_sqNext = 0;

void Buzzer_Tick() {
  if (!s_q || !Settings_BeepOn()) return;

  // A storm starting (rising edge only).
  static bool stormWas = false;
  const bool storm = StormWatch_Valid() && StormWatch_Active();
  if (storm && !stormWas) Buzzer_Alert(BZ_STORM);
  stormWas = storm;

  // An aircraft starting to squawk 7500/7600/7700 - every 5 s is plenty.
  static unsigned long lastScan = 0;
  if (millis() - lastScan < 5000) return;
  lastScan = millis();
  if (!Settings_BeepFlag(BEEP_F_SQUAWK) || ADSB_DataHidden()) return;
  const Aircraft* list = ADSB_List();
  const int n = ADSB_Count();
  for (int i = 0; i < n; i++) {
    if (!ADSB_EmergencyCode(list[i])) continue;
    bool seen = false;
    for (int j = 0; j < SQ_SEEN_N && !seen; j++) seen = strcmp(s_sqSeen[j], list[i].hex) == 0;
    if (seen) continue;
    strlcpy(s_sqSeen[s_sqNext], list[i].hex, sizeof(s_sqSeen[0]));
    s_sqNext = (s_sqNext + 1) % SQ_SEEN_N;
    SerialOut.printf("PIP: nouzovy kod %s u %s\n", list[i].squawk, list[i].hex);
    Buzzer_Alert(BZ_SQUAWK);
    return;
  }
}
