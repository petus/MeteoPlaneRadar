// =============================================================================
//  MeteoPlaneRadar Panel
//  New firmware notice - see FwCheck.h.
//
//  Author:  Petr / chiptron.cz   (vyvoj / development: chiptron.cz)
// =============================================================================
#include "FwCheck.h"
#include "SerialOut.h"
#include "Config.h"
#include "Version.h"
#include "Settings.h"
#include "Net.h"
#include <WiFi.h>
#include <ArduinoJson.h>
#include <stdlib.h>
#include <string.h>

static unsigned long s_next = FW_CHECK_FIRST_MS;   // after the boot settles
static char s_latest[16] = "";
static char s_url[128] = "";
static bool s_newer = false;

// "v1.2.3" / "1.2" -> compare part by part; > 0 when a is newer.
static int cmpVer(const char* a, const char* b) {
  if (*a == 'v' || *a == 'V') a++;
  if (*b == 'v' || *b == 'V') b++;
  for (int i = 0; i < 4; i++) {
    const long x = strtol(a, (char**)&a, 10), y = strtol(b, (char**)&b, 10);
    if (x != y) return x > y ? 1 : -1;
    if (*a == '.') a++;
    if (*b == '.') b++;
    if (!*a && !*b) break;
  }
  return 0;
}

void FwCheck_Tick() {
  if (!Settings_FwCheck()) { s_newer = false; return; }
  const unsigned long now = millis();
  if ((long)(now - s_next) < 0) return;
  if (WiFi.status() != WL_CONNECTED) { s_next = now + 60000UL; return; }
  if (!Net_BgMay()) return;                          // 1.0.2: the next pass, then
  s_next = now + FW_CHECK_PERIOD_MS;

  String body;
  if (!Net_GetString("https://api.github.com/repos/" FW_REPO "/releases/latest", body, "FW")) {
    s_next = millis() + FW_CHECK_RETRY_MS;
    return;
  }
  JsonDocument filter;
  filter["tag_name"] = true;
  filter["html_url"] = true;
  filter["draft"] = true;
  filter["prerelease"] = true;
  JsonDocument doc;
  if (deserializeJson(doc, body, DeserializationOption::Filter(filter))) return;
  if (doc["draft"] | false || doc["prerelease"] | false) return;
  const char* tag = doc["tag_name"] | "";
  if (!tag[0]) return;
  const char* t = (*tag == 'v' || *tag == 'V') ? tag + 1 : tag;
  strncpy(s_latest, t, sizeof(s_latest) - 1); s_latest[sizeof(s_latest) - 1] = '\0';
  strncpy(s_url, doc["html_url"] | "", sizeof(s_url) - 1); s_url[sizeof(s_url) - 1] = '\0';
  s_newer = cmpVer(s_latest, FW_VERSION) > 0;
  SerialOut.printf("FW: na GitHubu %s, tady %s%s\n", s_latest, FW_VERSION, s_newer ? " -> nova verze" : "");
}

const char* FwCheck_Newer() { return (s_newer && Settings_FwCheck()) ? s_latest : nullptr; }
const char* FwCheck_Url()   { return s_url; }
