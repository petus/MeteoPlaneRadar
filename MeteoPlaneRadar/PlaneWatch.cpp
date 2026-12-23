// =============================================================================
//  MeteoPlaneRadar
//  Aircraft-nearby watch - see PlaneWatch.h.
//
//  Author:  Petr / chiptron.cz   (vyvoj / development: chiptron.cz)
// =============================================================================
#include "PlaneWatch.h"
#include "Net.h"
#include "ADSB.h"
#include "Settings.h"
#include "Config.h"
#include "Status.h"
#include "Geo.h"
#include <WiFi.h>
#include <string.h>

// Home Assistant alone does not need an eight-second cadence - it polls far
// less often than that itself.
#define PLANE_WATCH_HA_PERIOD_MS 30000UL

static unsigned long s_next = 15000;      // after the boot settles

struct Seen { char hex[8]; unsigned long at; };
static Seen s_seen[PLANE_ALERT_MEMORY];
static int  s_seenPos = 0;

static bool seenRecently(const char* hex) {
  const unsigned long now = millis();
  for (const Seen& s : s_seen)
    if (s.hex[0] && strcmp(s.hex, hex) == 0 && now - s.at < PLANE_ALERT_FORGET_MS) return true;
  return false;
}
static void remember(const char* hex) {
  Seen& s = s_seen[s_seenPos];
  strncpy(s.hex, hex, sizeof(s.hex) - 1);
  s.hex[sizeof(s.hex) - 1] = '\0';
  s.at = millis();
  s_seenPos = (s_seenPos + 1) % PLANE_ALERT_MEMORY;
}

// The near circle: the alert radius, or the window if it reaches further.
static float nearRadiusKm() {
  float r = (float)Settings_PlaneAlertKm();
  if (Settings_WindowOn() && Settings_WindowKm() > r) r = (float)Settings_WindowKm();
  if (r < 5.0f) r = 5.0f;
  return r;
}

// The wide circle for military aircraft has a clock of its own (see
// MIL_WATCH_PERIOD_MS): asked for every 30 s, not with every near poll.
static unsigned long s_nextWide = 15000;

// The same rule the map uses for its filters (ScreenPlanes passesFilter), so
// what is hidden there does not pop up here.
static bool passes(const Aircraft& a) {
  if (Settings_OnlyWithCallsign() && !a.callsign[0]) return false;
  const uint16_t lo = Settings_AltMinFt(), hi = Settings_AltMaxFt();
  if (lo == 0 && hi >= 60000) return true;
  if (a.altFt <= 0) return true;
  return a.altFt >= (float)lo && a.altFt <= (float)hi;
}

void PlaneWatch_Tick(bool planesShowing) {
  const bool alert = Settings_PlaneAlert();
  const bool mil   = Settings_MilAlert();
  const bool ha    = Settings_HaEnabled();
  if (!alert && !mil && !ha) return;
  if (planesShowing) return;                        // the screen fetches itself
  const unsigned long now = millis();

  const float nearR = nearRadiusKm();
  const float milR  = mil ? (float)Settings_MilAlertKm() : 0.0f;
  // A military circle no wider than the near one simply rides along with it.
  const bool wideWanted = mil && milR > nearR;
  const bool nearWanted = alert || ha || (mil && !wideWanted);
  const bool nearDue = nearWanted && (long)(now - s_next) >= 0;
  const bool wideDue = wideWanted && (long)(now - s_nextWide) >= 0;
  if (!nearDue && !wideDue) return;
  if (WiFi.status() != WL_CONNECTED) {
    s_next = s_nextWide = now + PLANE_WATCH_PERIOD_MS;
    return;
  }

  if (!Net_BgMay()) return;                         // 1.0.2: the next pass, then

  const float r = wideDue ? milR : nearR;
  const bool ok = ADSB_Fetch(Settings_Lat(), Settings_Lon(), r);
  const unsigned long period = alert ? PLANE_WATCH_PERIOD_MS
                             : ha    ? PLANE_WATCH_HA_PERIOD_MS
                             :         MIL_WATCH_PERIOD_MS;
  const unsigned long t = millis();
  if (wideDue) s_nextWide = t + (ok ? MIL_WATCH_PERIOD_MS : MIL_WATCH_PERIOD_MS * 2);
  // The wide circle contains the near one, so either fetch counts as a near poll.
  s_next = t + (ok ? period : period * 2);
  if (ok) Status_Set(ST_PLANEWATCH, "OK, %d do %.0f km", ADSB_Count(), r);
  else    Status_Set(ST_PLANEWATCH, "ceka (pauza %lu s)", ADSB_PauseLeftMs() / 1000UL);
}

int PlaneWatch_Best(float* kmOut, float* brgOut, bool* winOut) {
  if (ADSB_DataStale()) return -1;
  const Aircraft* list = ADSB_List();
  const int n = ADSB_Count();
  const bool winOn = Settings_WindowOn();
  const float winKm = (float)Settings_WindowKm();
  const float winHalf = Settings_WindowWidth() * 0.5f;
  const float winAz = (float)Settings_WindowAz();
  const float nearKm = (float)Settings_PlaneAlertKm();

  int bestWin = -1, bestNear = -1;
  float kWin = 1e9f, kNear = 1e9f, bWin = 0, bNear = 0;
  for (int i = 0; i < n; i++) {
    const Aircraft& a = list[i];
    if (a.onGround || !passes(a)) continue;
    float km, brg;
    Geo_DistBearing(Settings_Lat(), Settings_Lon(), a.lat, a.lon, &km, &brg);
    if (winOn && km <= winKm && Geo_AngleDiff(brg, winAz) <= winHalf && km < kWin) {
      bestWin = i; kWin = km; bWin = brg;
    }
    if (km <= nearKm && km < kNear) { bestNear = i; kNear = km; bNear = brg; }
  }
  if (bestWin >= 0) {
    if (kmOut) *kmOut = kWin;
    if (brgOut) *brgOut = bWin;
    if (winOut) *winOut = true;
    return bestWin;
  }
  if (bestNear >= 0) {
    if (kmOut) *kmOut = kNear;
    if (brgOut) *brgOut = bNear;
    if (winOut) *winOut = false;
    return bestNear;
  }
  return -1;
}

bool PlaneWatch_Take(char* hex, size_t hexCap, float* km, bool* inWindow, bool* military) {
  const bool normal = Settings_PlaneAlert(), mil = Settings_MilAlert();
  if (military) *military = false;
  if (!normal && !mil) return false;
  // An aircraft from data a minute old is no longer where the list says - an
  // alert would point at an empty patch of sky.
  if (ADSB_DataStale()) return false;
  const Aircraft* list = ADSB_List();
  const int n = ADSB_Count();
  const bool winOn = Settings_WindowOn();
  const float winKm = (float)Settings_WindowKm();
  const float winHalf = Settings_WindowWidth() * 0.5f;
  const float winAz = (float)Settings_WindowAz();
  const float nearKm = (float)Settings_PlaneAlertKm();
  const float milKm = (float)Settings_MilAlertKm();

  // A military aircraft within its own radius goes first.
  if (mil) {
    int bm = -1; float bmKm = 1e9f;
    for (int i = 0; i < n; i++) {
      const Aircraft& a = list[i];
      if (!a.military || a.onGround || !a.hex[0] || seenRecently(a.hex)) continue;
      float d, brg;
      Geo_DistBearing(Settings_Lat(), Settings_Lon(), a.lat, a.lon, &d, &brg);
      if (d <= milKm && d < bmKm) { bm = i; bmKm = d; }
    }
    if (bm >= 0) {
      strncpy(hex, list[bm].hex, hexCap - 1);
      hex[hexCap - 1] = '\0';
      if (km) *km = bmKm;
      if (inWindow) *inWindow = false;
      if (military) *military = true;
      remember(list[bm].hex);
      return true;
    }
  }
  if (!normal) return false;

  // Same priority as PlaneWatch_Best(), but skipping what was already shown -
  // otherwise one aircraft parked in the window would block every other one.
  int best = -1; bool bestIsWin = false; float bestKm = 1e9f;
  for (int i = 0; i < n; i++) {
    const Aircraft& a = list[i];
    if (a.onGround || !a.hex[0] || !passes(a) || seenRecently(a.hex)) continue;
    float d, brg;
    Geo_DistBearing(Settings_Lat(), Settings_Lon(), a.lat, a.lon, &d, &brg);
    const bool w = winOn && d <= winKm && Geo_AngleDiff(brg, winAz) <= winHalf;
    const bool nr = d <= nearKm;
    if (!w && !nr) continue;
    // A window aircraft beats any non-window one; within the same class the
    // nearer one wins.
    if (best < 0 || (w && !bestIsWin) || (w == bestIsWin && d < bestKm)) {
      best = i; bestIsWin = w; bestKm = d;
    }
  }
  if (best < 0) return false;
  strncpy(hex, list[best].hex, hexCap - 1);
  hex[hexCap - 1] = '\0';
  if (km) *km = bestKm;
  if (inWindow) *inWindow = bestIsWin;
  remember(list[best].hex);
  return true;
}
