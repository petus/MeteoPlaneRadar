// =============================================================================
//  MeteoPlaneRadar
//  Push notifications to a phone through ntfy (https://ntfy.sh).
//
//  ntfy needs no account and no API key: the device POSTs a message to a
//  "topic" and the free ntfy app (Android, iOS) subscribed to that topic shows
//  it. The topic name is the only secret, so the web page offers a long random
//  one. A self-hosted ntfy server works too (Settings_NtfyServer).
//
//  Notify_Send() only queues - it never waits on the network, so an alarm can
//  be raised from anywhere in loop(). Notify_Tick() sends one message at a time
//  and retries a failed one a few times. It also watches the storm watch and
//  the firmware check and raises their notices itself.
//
//  Idea and the JSON-to-root trick: the community "kotel" fork of 0.9.9.
//  Author:  Petr / chiptron.cz   (vyvoj / development: chiptron.cz)
// =============================================================================
#pragma once
#include <Arduino.h>

enum NotifyKind : uint8_t {
  NK_TEST = 0,   // the test button on the web page (always allowed)
  NK_PLANE,      // aircraft nearby / in the window view
  NK_MIL,        // military aircraft
  NK_STORM,      // a storm is coming (storm watch)
  NK_PRINT,      // print finished / failed / paused
  NK_FW,         // a new firmware version is out
};

// Switched on, a topic set, and this kind of notice allowed?
bool Notify_Wants(NotifyKind k);

// Queue a message. prio 1..5 (ntfy: 3 = default, 5 = urgent); tag = ntfy tag
// (shown as an emoji, e.g. "airplane"); click = URL opened on a tap, or null.
// Text is UTF-8 - accents are fine. Does nothing unless Notify_Wants(k).
void Notify_Send(NotifyKind k, const char* title, const char* msg,
                 uint8_t prio = 3, const char* tag = nullptr, const char* click = nullptr);

// From loop(): sends what is queued, watches the storm and the firmware check.
void Notify_Tick();

// The web page's test button: sends a message right now and waits for the
// answer. Returns the HTTP status (200 = delivered to the server) or a
// negative number for no network / not enough memory / no topic.
int  Notify_TestNow();

// Text of the last attempt for the status page ("OK 21:40", "chyba 404"...).
void Notify_Status(char* out, size_t cap);
