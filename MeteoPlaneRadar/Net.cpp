// =============================================================================
//  MeteoPlaneRadar
//  Shared HTTPS fetch helper. See Net.h.
//
//  Author:  Petr / chiptron.cz   (vyvoj / development: chiptron.cz)
// =============================================================================
#include "Net.h"
#include "SerialOut.h"
#include "Config.h"
#include "Outside.h"
#include "NetSink.h"
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <esp_heap_caps.h>
#include <string.h>

// Kept open across a burst of tile requests - see Net.h.
static WiFiClientSecure* s_sess = nullptr;

static void (*s_poll)() = nullptr;
void Net_SetPollFn(void (*fn)()) { s_poll = fn; }
static inline void poll() { if (s_poll) s_poll(); }

// --- 1.0.2: around every request, see Net.h --------------------------------------
static bool          s_passUsed = false;   // a request went out in this pass
static bool          s_scrUsed  = false;   // ...and it was a screen's
static bool          s_bgTurn   = false;   // this pass belongs to the background

static uint32_t      s_badHost[NET_OUTAGE_HOSTS];   // servers failing in a row
static uint8_t       s_badN = 0;
static uint8_t       s_pauses = 0;         // pauses in a row
static unsigned long s_pauseAt = 0, s_pauseMs = 0;   // s_pauseMs 0 = not paused

static void hostOf(const char* url, char* out, size_t cap) {
  const char* p = strstr(url, "://");
  p = p ? p + 3 : url;
  size_t n = strcspn(p, "/:?");
  if (n >= cap) n = cap - 1;
  memcpy(out, p, n);
  out[n] = '\0';
}

bool Net_IsLocal(const char* url) {
  char h[80];
  hostOf(url, h, sizeof(h));
  IPAddress ip;
  if (ip.fromString(h))
    return ip[0] == 10 || (ip[0] == 192 && ip[1] == 168) ||
           (ip[0] == 172 && ip[1] >= 16 && ip[1] <= 31);
  const size_t n = strlen(h);
  return !strchr(h, '.') || (n > 6 && !strcmp(h + n - 6, ".local")) ||
         (n > 4 && !strcmp(h + n - 4, ".lan"));
}

static bool paused() {
  if (!s_pauseMs) return false;
  if (millis() - s_pauseAt < s_pauseMs) return true;
  s_pauseMs = 0;                           // over: the next request is the test
  return false;
}

static void outageReset() {
  if (s_pauses) SerialOut.println("NET: internet zase odpovida");
  s_badN = 0; s_pauses = 0; s_pauseMs = 0;
}

static void outageFail(const char* host) {
  uint32_t h = 2166136261UL;               // FNV-1a, enough to tell servers apart
  for (const char* p = host; *p; p++) h = (h ^ (uint8_t)*p) * 16777619UL;
  bool known = false;
  for (int i = 0; i < s_badN; i++) if (s_badHost[i] == h) known = true;
  if (!known && s_badN < NET_OUTAGE_HOSTS) s_badHost[s_badN++] = h;
  if (s_badN < NET_OUTAGE_HOSTS) return;
  unsigned long w = NET_OUTAGE_PAUSE_MS << (s_pauses < 4 ? s_pauses : 4);
  if (w > NET_OUTAGE_MAX_MS) w = NET_OUTAGE_MAX_MS;
  if (s_pauses < 100) s_pauses++;
  s_pauseAt = millis();
  s_pauseMs = w;
  SerialOut.printf("NET: internet neodpovida, stahovani stoji %lu s\n", w / 1000UL);
}

void Net_PassBegin() {
  s_bgTurn   = s_scrUsed;
  s_scrUsed  = false;
  s_passUsed = false;
  // Without WiFi the count says nothing about the internet - start afresh.
  if (WiFi.status() != WL_CONNECTED) { s_badN = 0; s_pauses = 0; s_pauseMs = 0; }
}
void Net_ScreenDone() { s_scrUsed = s_passUsed; }
bool Net_PassUsed()   { return s_passUsed; }
bool Net_ScreenMay()  { return !s_passUsed && !s_bgTurn && !paused(); }
bool Net_BgMay() {
  if (s_passUsed || paused()) return false;
  // RainViewer is holding a TLS connection open for its tiles. If there is no
  // room for a second one, wait for it instead of recording a failure.
  if (s_sess && (heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT) < NET_MIN_HEAP ||
                 heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT) < NET_MIN_BLOCK))
    return false;
  return true;
}

bool Net_Prepare(const char* url, const char* tag) {
  s_passUsed = true;
  Net_SetActivity(tag);
  poll();
  char host[80];
  hostOf(url, host, sizeof(host));
  IPAddress ip;
  const bool ok = WiFi.hostByName(host, ip) == 1;
  poll();
  if (ok) return true;
  SerialOut.printf("%s: DNS neprelozilo %s\n", tag, host);
  Net_Done(url, -1);
  return false;
}

void Net_Done(const char* url, int code) {
  poll();
  Net_SetActivity(nullptr);
  if (Net_IsLocal(url)) return;
  if (code > 0) { outageReset(); return; }   // any status: the server answered
  char host[80];
  hostOf(url, host, sizeof(host));
  outageFail(host);
}

// Collect the Date header on every request. The clock is seeded from whatever
// we happen to be fetching anyway - see Outside.h for why there is no NTP.
static const char* DATE_HDR[] = { "Date" };

void Net_SessionBegin() {
  if (s_sess) return;
  s_sess = new WiFiClientSecure();
  if (s_sess) { s_sess->setInsecure();
                s_sess->setHandshakeTimeout(NET_TLS_HANDSHAKE_S); }
}

void Net_SessionEnd() {
  if (!s_sess) return;
  s_sess->stop();
  delete s_sess;
  s_sess = nullptr;
}

// Shared scratch for text bodies (PSRAM, reused across calls). It grows to what
// the server declares and never past NET_MAX_TEXT - http.getString() used to
// take the body with no ceiling at all, onto the heap TLS draws from.
static char*  s_txt    = nullptr;
static size_t s_txtCap = 0;

static bool txtReserve(size_t need) {
  if (need <= s_txtCap) return true;
  char* nb = (char*)heap_caps_realloc(s_txt, need, MALLOC_CAP_SPIRAM);
  if (!nb) { SerialOut.println("NET: telo se nevejde do PSRAM"); return false; }
  s_txt = nb; s_txtCap = need;
  return true;
}

// 0.9.7: the HTTP status of the last Net_GetString(), negative for a
// connection error (HTTPClient's codes), 0 before the first.
static int s_lastCode = 0;
int Net_LastCode() { return s_lastCode; }

bool Net_GetString(const char* url, String& out, const char* tag) {
  out = "";
  s_lastCode = 0;          // 1.0.2: no request sent yet - not the previous answer
  if (WiFi.status() != WL_CONNECTED) return false;

  // Plain http:// endpoints exist too - ip-api.com serves TLS to paying users
  // only - and they belong on the same path as everything else instead of
  // growing a second copy of this function elsewhere. The heap guard is about
  // the handshake, so it only applies when there is one.
  const bool tls = (strncmp(url, "http://", 7) != 0);
  if (tls && !Net_HeapOk(tag)) return false;

  WiFiClient       plain;
  WiFiClientSecure secure;
  if (tls) { secure.setInsecure(); secure.setHandshakeTimeout(NET_TLS_HANDSHAKE_S); }
  WiFiClient& client = tls ? static_cast<WiFiClient&>(secure)
                           : static_cast<WiFiClient&>(plain);

  HTTPClient http;
  http.setConnectTimeout(6000);
  http.setTimeout(10000);
  http.setReuse(false);
  if (!http.begin(client, url)) { SerialOut.printf("%s: begin() selhalo\n", tag); return false; }
  http.collectHeaders(DATE_HDR, 1);

  int code = -1;
  if (Net_Prepare(url, tag)) { code = http.GET(); Net_Done(url, code); }
  s_lastCode = code;
  if (code != HTTP_CODE_OK) {
    SerialOut.printf("%s: HTTP %d\n", tag, code);
    // Say what was asked and what the server said about it. A bare "HTTP 404"
    // cannot tell a wrong parameter from a source that simply has no data yet.
    if (code > 0) {
      SerialOut.printf("%s: URL %s\n", tag, url);
      // 0.9.7: at most 240 characters and 2 seconds. http.getString() here was
      // the same read loop that could spin for ever on a server that sends the
      // headers of an error page and then goes quiet.
      String err;
      WiFiClient* st = http.getStreamPtr();
      const unsigned long t0 = millis();
      while (st && err.length() < 240 && millis() - t0 < 2000UL) {
        const int c = st->available() ? st->read() : -1;
        if (c < 0) { if (!st->connected()) break; delay(5); continue; }
        if (c >= 32 && c < 127) err += (char)c;
      }
      SerialOut.printf("%s: odpoved: %s\n", tag, err.c_str());
    }
    http.end();
    poll();
    return false;
  }
  if (http.hasHeader("Date")) Outside_NoteHttpDate(http.header("Date").c_str());

  int declared = http.getSize();               // -1 when chunked / unknown
  if (declared > (int)NET_MAX_TEXT) {
    SerialOut.printf("%s: odpoved %d B, strop je %u B\n",
                  tag, declared, (unsigned)NET_MAX_TEXT);
    http.end();
    return false;
  }
  if (!txtReserve((declared > 0) ? (size_t)declared + 1 : NET_MAX_TEXT)) {
    http.end();
    return false;
  }

  long len = Net_ReadBody(http, (uint8_t*)s_txt, s_txtCap, tag, s_poll);
  http.end();
  poll();

  if (len <= 0) { SerialOut.printf("%s: prazdna odpoved\n", tag); return false; }
  out = s_txt;
  return true;
}

bool Net_GetBinary(const char* url, uint8_t* buf, size_t cap, size_t* outLen,
                   const char* tag) {
  if (outLen) *outLen = 0;
  if (!buf || cap == 0) return false;
  if (WiFi.status() != WL_CONNECTED) return false;

  // Inside a session the connection is already up, so the big handshake
  // allocation is not about to happen and the heap guard would only get in the
  // way. Outside one it still applies.
  const bool sess = (s_sess != nullptr);
  if (!sess && !Net_HeapOk(tag)) return false;

  WiFiClientSecure  own;
  WiFiClientSecure& client = sess ? *s_sess : own;
  if (!sess) { own.setInsecure(); own.setHandshakeTimeout(NET_TLS_HANDSHAKE_S); }

  HTTPClient http;
  http.setConnectTimeout(6000);
  http.setTimeout(10000);
  http.setReuse(sess);            // keep the socket open for the next tile
  if (!http.begin(client, url)) return false;
  http.collectHeaders(DATE_HDR, 1);

  // A connection that is already open needs no name looked up again.
  int code = -1;
  if (sess && client.connected()) { s_passUsed = true; Net_SetActivity(tag); poll();
                                    code = http.GET(); Net_Done(url, code); }
  else if (Net_Prepare(url, tag)) { code = http.GET(); Net_Done(url, code); }
  if (code != HTTP_CODE_OK) { SerialOut.printf("%s: HTTP %d\n", tag, code); http.end(); return false; }
  if (http.hasHeader("Date")) Outside_NoteHttpDate(http.header("Date").c_str());

  int declared = http.getSize();
  if (declared > 0 && (size_t)declared > cap) {
    SerialOut.printf("%s: odpoved %d B se nevejde do %u B\n", tag, declared, (unsigned)cap);
    http.end();
    return false;
  }

  long got = Net_ReadBody(http, buf, cap, tag, s_poll);
  http.end();
  poll();
  if (got <= 0) return false;
  if (outLen) *outLen = got;
  return true;
}

bool Net_TouchDate(const char* url) {
  if (WiFi.status() != WL_CONNECTED) return false;
  if (!Net_HeapOk("HODINY")) return false;

  WiFiClientSecure client;
  client.setInsecure();
  client.setHandshakeTimeout(NET_TLS_HANDSHAKE_S);
  HTTPClient http;
  http.setConnectTimeout(5000);
  http.setTimeout(6000);
  http.setReuse(false);
  if (!http.begin(client, url)) return false;
  http.collectHeaders(DATE_HDR, 1);
  int code = -1;
  if (Net_Prepare(url, "HODINY")) { code = http.sendRequest("HEAD"); Net_Done(url, code); }
  bool ok = false;
  if (code > 0 && http.hasHeader("Date")) {
    Outside_NoteHttpDate(http.header("Date").c_str());
    ok = true;
  }
  http.end();
  return ok;
}
