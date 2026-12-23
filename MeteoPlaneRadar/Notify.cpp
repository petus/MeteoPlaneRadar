// =============================================================================
//  MeteoPlaneRadar
//  Push notifications through ntfy - see Notify.h.
//
//  The message goes as JSON to the server's ROOT, not to /<topic>:
//    POST https://ntfy.sh/
//    {"topic":"mpr-...","title":"Letadlo poblíž","message":"...","priority":3,
//     "tags":["airplane"]}
//  That is how ntfy takes a title with accents - an HTTP "Title:" header would
//  have to be plain ASCII.
//
//  Author:  Petr / chiptron.cz   (vyvoj / development: chiptron.cz)
// =============================================================================
#include "Notify.h"
#include "Config.h"
#include "Settings.h"
#include "Net.h"
#include "NetSink.h"
#include "SerialOut.h"
#include "Lang.h"
#include "StormWatch.h"
#include "FwCheck.h"
#include "Version.h"
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <string.h>
#include <time.h>

// A short queue: a print notice must not push out a storm warning still
// waiting, nor the other way round. Oldest first; when full the oldest goes.
#define NOTIFY_Q          3
#define NOTIFY_RETRIES    3
#define NOTIFY_RETRY_MS   60000UL
#define NOTIFY_MAX_AGE_MS 600000UL    // 1.0.2: older than this is no news any more
#define NOTIFY_FIRST_MS   20000UL     // after boot: let WiFi and the clock settle

struct Msg {
  char    title[64];
  char    msg[320];
  char    tag[24];
  char    click[128];
  uint8_t prio;
  uint8_t tries;
  unsigned long at;                   // millis() when it was queued
};
static Msg           s_q[NOTIFY_Q];
static int           s_qn = 0;
static unsigned long s_nextAt = NOTIFY_FIRST_MS;
static char          s_status[48] = "";

static bool kindOn(NotifyKind k) {
  switch (k) {
    case NK_TEST:  return true;
    case NK_PLANE: return Settings_NtfyPlane();
    case NK_MIL:   return Settings_NtfyMil();
    case NK_STORM: return Settings_NtfyStorm();
    case NK_PRINT: return Settings_NtfyPrint();
    case NK_FW:    return Settings_NtfyFw();
  }
  return false;
}

bool Notify_Wants(NotifyKind k) {
  return Settings_NtfyOn() && Settings_NtfyTopic()[0] && kindOn(k);
}

static void copyStr(char* dst, size_t cap, const char* src) {
  strncpy(dst, src ? src : "", cap - 1);
  dst[cap - 1] = '\0';
}

void Notify_Send(NotifyKind k, const char* title, const char* msg,
                 uint8_t prio, const char* tag, const char* click) {
  if (!Notify_Wants(k)) return;
  if (s_qn == NOTIFY_Q) {                         // full: drop the oldest
    for (int i = 1; i < NOTIFY_Q; i++) s_q[i - 1] = s_q[i];
    s_qn--;
  }
  Msg& m = s_q[s_qn++];
  copyStr(m.title, sizeof(m.title), title);
  copyStr(m.msg, sizeof(m.msg), msg);
  copyStr(m.tag, sizeof(m.tag), tag);
  copyStr(m.click, sizeof(m.click), click);
  m.prio = (prio < 1) ? 1 : (prio > 5) ? 5 : prio;
  m.tries = 0;
  m.at = millis();
  SerialOut.printf("NTFY: do fronty \"%s\"\n", m.title);
}

// One POST. Returns the HTTP status or a negative code.
static int post(const char* title, const char* msg, uint8_t prio, const char* tag, const char* click) {
  if (WiFi.status() != WL_CONNECTED) return -1;
  if (!Settings_NtfyTopic()[0]) return -2;
  const char* srv = Settings_NtfyServer();
  const bool tls = strncmp(srv, "http://", 7) != 0;
  if (tls && !Net_HeapOk("NTFY")) return -3;

  JsonDocument doc;
  doc["topic"] = Settings_NtfyTopic();
  // 1.0.1: the device's name first, if one is set - "Obývák: Blíží se bouřka".
  char named[112];
  if (Settings_NtfyName()[0]) {
    snprintf(named, sizeof(named), "%s: %s", Settings_NtfyName(), title);
    title = named;
  }
  doc["title"] = title;
  doc["message"] = msg;
  doc["priority"] = prio;
  if (tag && *tag) doc["tags"].to<JsonArray>().add(tag);
  if (click && *click) doc["click"] = click;
  String body;
  serializeJson(doc, body);

  WiFiClient       plain;
  WiFiClientSecure secure;
  if (tls) { secure.setInsecure(); secure.setHandshakeTimeout(NET_TLS_HANDSHAKE_S); }
  WiFiClient& client = tls ? static_cast<WiFiClient&>(secure) : static_cast<WiFiClient&>(plain);
  HTTPClient http;
  http.setConnectTimeout(6000);
  http.setTimeout(8000);
  http.setReuse(false);
  // The server's root - see the note at the top. A trailing '/' in the
  // setting is fine either way.
  char url[128];
  const size_t n = strlen(srv);
  snprintf(url, sizeof(url), "%s%s", srv, (n && srv[n - 1] == '/') ? "" : "/");
  if (!http.begin(client, url)) return -4;
  http.addHeader("Content-Type", "application/json");
  int code = -1;
  if (Net_Prepare(url, "NTFY")) { code = http.POST(body); Net_Done(url, code); }
  http.end();
  return code;
}

static void noteResult(int code) {
  time_t now = time(nullptr);
  struct tm lt; localtime_r(&now, &lt);
  if (code == 200) snprintf(s_status, sizeof(s_status), "OK %02d:%02d", lt.tm_hour, lt.tm_min);
  else if (code > 0) snprintf(s_status, sizeof(s_status), "chyba HTTP %d", code);
  else snprintf(s_status, sizeof(s_status), "neodeslano (%d)", code);
}

// --- Watchers: storm and firmware ---------------------------------------------
// "Accents always": notifications are UTF-8 on a phone, whatever font the
// display uses, so these pick the accented spelling by language directly.
static const char* L3(const char* cz, const char* en, const char* sk) {
  const int l = Lang_Get();
  return l == LANG_EN ? en : l == LANG_SK ? sk : cz;
}

static void watchStorm() {
  static bool was = false;
  const bool on = StormWatch_Active();
  // 1.0.1: not at night - a storm notice is no reason to wake anybody up.
  if (on && !was && StormWatch_Valid() && !Settings_IsNight()) {
    char m[160];
    const float km = StormWatch_NearestKm();
    if (km >= 0)
      snprintf(m, sizeof(m), L3("Odraz %.0f dBZ ve vzdálenosti %.0f km.",
                                "Echo of %.0f dBZ, %.0f km away.",
                                "Odraz %.0f dBZ vo vzdialenosti %.0f km."),
               StormWatch_MaxDbz(), km);
    else
      snprintf(m, sizeof(m), L3("Odraz %.0f dBZ v okolí.", "Echo of %.0f dBZ around.", "Odraz %.0f dBZ v okolí."),
               StormWatch_MaxDbz());
    Notify_Send(NK_STORM, L3("Blíží se bouřka", "A storm is coming", "Blíži sa búrka"), m, 4, "zap");
  }
  was = on;
}

static void watchFirmware() {
  const char* v = FwCheck_Newer();
  if (!v || !*v) return;
  if (!strcmp(v, Settings_NtfyFwSeen())) return;   // already told about this one
  if (!Notify_Wants(NK_FW)) return;                 // try again once switched on
  char m[200];
  snprintf(m, sizeof(m), L3("Verze %s je k dispozici (v zařízení je %s). Nahrajte ji přes Aktualizace firmwaru.",
                            "Version %s is out (the device runs %s). Upload it via Firmware update.",
                            "Verzia %s je k dispozícii (v zariadení je %s). Nahrajte ju cez Aktualizácia firmvéru."),
           v, FW_VERSION);
  Notify_Send(NK_FW, L3("Nová verze firmwaru", "New firmware", "Nová verzia firmvéru"), m, 2, "arrow_up",
              FwCheck_Url());
  Settings_SetNtfyFwSeen(v);
}

void Notify_Tick() {
  if (!Settings_NtfyOn()) { s_qn = 0; return; }
  watchStorm();
  watchFirmware();
  if (s_qn == 0) return;
  const unsigned long now = millis();
  if ((long)(now - s_nextAt) < 0) return;
  if (WiFi.status() != WL_CONNECTED) { s_nextAt = now + 5000; return; }

  // 1.0.2: a message waits out an internet outage in the queue, but not for
  // ever - "aircraft nearby" from an hour ago is worse than nothing.
  if (now - s_q[0].at > NOTIFY_MAX_AGE_MS) {
    SerialOut.printf("NTFY: \"%s\" zahozeno (stare)\n", s_q[0].title);
    for (int i = 1; i < s_qn; i++) s_q[i - 1] = s_q[i];
    s_qn--;
    return;
  }
  // A server of one's own at home works without the internet too.
  if (Net_IsLocal(Settings_NtfyServer()) ? Net_PassUsed() : !Net_BgMay()) return;

  Msg& m = s_q[0];
  const int code = post(m.title, m.msg, m.prio, m.tag, m.click);
  noteResult(code);
  if (code == 200) {
    SerialOut.printf("NTFY: odeslano \"%s\"\n", m.title);
  } else if (++m.tries < NOTIFY_RETRIES && (code <= 0 || code == 429 || code >= 500)) {
    // Network, memory or a busy server: try again in a minute.
    SerialOut.printf("NTFY: \"%s\" neodeslano (%d), zkusim znovu\n", m.title, code);
    s_nextAt = millis() + NOTIFY_RETRY_MS;
    return;
  } else {
    // Out of tries, or a 4xx that a retry will not cure (wrong topic, server).
    SerialOut.printf("NTFY: \"%s\" zahozeno (%d)\n", m.title, code);
  }
  for (int i = 1; i < s_qn; i++) s_q[i - 1] = s_q[i];
  s_qn--;
  s_nextAt = millis() + 2000;   // a little gap between two messages
}

int Notify_TestNow() {
  const int code = post(L3("MeteoPlaneRadar – zkouška", "MeteoPlaneRadar – test", "MeteoPlaneRadar – skúška"),
                        L3("Upozornění do mobilu fungují.", "Phone notifications work.", "Upozornenia do mobilu fungujú."),
                        3, "white_check_mark", nullptr);
  noteResult(code);
  SerialOut.printf("NTFY: zkusebni zprava -> %d\n", code);
  return code;
}

void Notify_Status(char* out, size_t cap) {
  if (!Settings_NtfyOn()) { copyStr(out, cap, "vypnuto"); return; }
  if (!Settings_NtfyTopic()[0]) { copyStr(out, cap, "chybi tema"); return; }
  copyStr(out, cap, s_status[0] ? s_status : "zatim nic");
}
