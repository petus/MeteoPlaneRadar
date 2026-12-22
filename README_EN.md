# MeteoPlaneRadar

**A clock, aircraft radar, precipitation radar, weather forecast and
electricity prices on a round touchscreen.** Runs on the Waveshare
ESP32-S3-Touch-LCD-2.1 and ESP32-S3-Touch-LCD-2.8C boards and is configured
from a browser.

> Developed by **[chiptron.cz](https://chiptron.cz)** with Claude AI.
> Czech version: **[README.md](README.md)**

> The project is free. If you want to support it, you can buy me a coffee at **https://buymeacoffee.com/chiptroncz**.

---

![Screens](https://github.com/petus/MeteoPlaneRadar/blob/main/obrazovky.png)

## Switching to English

The device starts in Czech. Either way below works and survives a restart:

- **On the device:** long-press the right half of the screen until you reach
  **Nastaveni** (Settings, the last screen) and press the middle button
  **`Jazyk: cestina`**. Each press switches the language (English, Slovak,
  Czech).
- **In the browser:** open `http://meteoplaneradar.local/` and choose
  **English** in the language selector at the top right. The same selector is
  in the setup portal during the first WiFi setup.

## What it does

| Screen | Shows | Source |
| --- | --- | --- |
| **Clock** | time, date, week number, name day (CZ/SK), weather with wind and its direction, seconds ring | Open-Meteo |
| **Aircraft** | aircraft around you with an icon by type, airports, military aircraft marked, flight detail with route and full type name | adsb.fi, adsb.lol, adsbdb |
| **Weather radar** | animated precipitation | CHMI, CHMI masked or RainViewer |
| **Forecast** | now, +3 h, +6 h, today, tomorrow and further days, air quality and pollen | Open-Meteo |
| **Electricity price** | spot price on a 24-hour dial, today and tomorrow | OTE via spotovaelektrina.cz |
| **Electricity generation** | what the grid runs on, renewable share, load, export (the source is 1–2 h behind, the data time is on the screen) | ENTSO-E via energy-charts |
| **3D print** | print progress on a ring, time left, material, temperature graph | your printer (PrusaLink, Moonraker, OctoPrint) |
| **Exchange rates** | up to 6 currencies in your home currency with the change since the previous rate | CNB (for CZK), otherwise ECB |
| **Crypto** | up to 6 coins in your home currency with the change over 24 h | CoinGecko |
| **Settings** | brightness, map orientation, units, language | – |

Every screen except Settings can be switched off; Settings is always there. The
interface is in Czech, Slovak or English. The display typeface is chosen in the
browser: smooth Inter, Poppins, Inter thin (with diacritics), or the original
pixel font.

Both energy screens are off by default (switch them on in the browser), and
while they are off the device does not download their data. The price shown is
the **exchange price**, not what you pay. Your own margin and VAT can be added
on the Energy tab. The price screen covers the Czech market only.

## Hardware

**Waveshare ESP32-S3-Touch-LCD-2.1** or **ESP32-S3-Touch-LCD-2.8C** –
ESP32-S3R8 (8 MB PSRAM, 16 MB flash), round 480×480 display with an ST7701
controller, TCA9554 I/O expander. Touch is a CST820 (2.1) or a GT911 (2.8C).
All you need is the board and a USB-C cable, nothing to solder.

The two boards are pin-for-pin identical and **one binary runs on both**. The
firmware recognises the board at startup by its touch controller; which one it
found is in the serial log and on the web status page. If it ever gets it
wrong, set it with `BOARD_FORCE` in `Config.h`.

---

## First start

1. Flash the firmware (see below) and power the board.
2. Join the open WiFi network **`MeteoPlaneRadar`** (a QR code is on the
   display).
3. Open `http://192.168.4.1/`, choose your WiFi and save.

The access point stays up until you enter a network. If a network is already
saved and the device only failed to join it at startup (the router was still
booting after a power cut, say), it checks every two minutes whether the
network is back and joins it. After 30 minutes with nobody on the access
point the device restarts.

Once connected, the settings are at **`http://meteoplaneradar.local/`** or at
the IP address shown on the Settings screen.

## Configuration in a browser

The web interface runs all the time. It sets the location (also by searching
for a town), which screens to show and whether to cycle them, the radar
source, the language (Czech, Slovak, English – for both the web and the
display), day and night brightness, the clock look, aircraft filters and
emergency squawk alerts. It also has a remote control (switching screens and
range without touching the display), a status page, settings export and
import, and the firmware update. The **Notifications** tab switches on phone
notifications (ntfy) and buzzer beeps.

**Everything is saved the moment you change it.** Three things take effect
only after a restart: the location, the set of screens and the radar source.
After changing one, a bar with a **Restart now** button appears at the bottom;
if you don't use it, the device restarts by itself 2 minutes after the last
such change. Only WiFi, the saved networks, the printer details, the CoinGecko
key and the admin password have buttons of their own.

**Each screen has its own tab** (Clock, Aircraft, Weather radar, Energy,
Printer, Rates & Crypto), visible only while the screen is on. The exceptions
are features that work with their screen off: aircraft nearby, radar only for
storms and the printer watch. The Display tab holds what applies to the whole
display: brightness, night mode, display off at night and the typeface.

### Password

The password is **optional and there is none by default**, so the firmware
update, settings import and factory reset are open to anyone who can reach the
device's address. Set one on the System tab in the **Change the admin
password** card: leave *Current password* empty the first time and enter the
new one twice. An empty new password switches the protection off again. The
**Admin password** field at the top unlocks export, import and factory reset.
The user name on the `/update` page is `admin`.

The password is stored unencrypted. It protects against others in the
household, not against someone who reads the device's memory or listens on the
network.

A **forgotten password** can only be cleared by holding **BOOT at startup
(~3 s)**. That is a factory reset, so it also erases WiFi and all other
settings.

## Controls

| Gesture | Action |
| --- | --- |
| **Swipe** | change the range (aircraft, weather radar) |
| **Short tap** | select an aircraft / day–night switch on the clock |
| **Long press left / right** | previous / next screen |
| **BOOT at startup (~3 s)** | factory reset |

The `Nahore` / `Top` row on the Settings screen sets **which compass direction
is at the top** of the aircraft radar, i.e. where you look out of the window.
In the browser it is the *Window faces* field; the window view is drawn from
it too. The weather radar does not rotate.

**Night and display off.** Night brightness switches on manually, by the sun,
or by the clock (Display tab). The display can also switch off completely at a
chosen time (e.g. 23:00–6:00). The device keeps running, a touch lights the
display for 30 s and alerts light it if you allow it.

**Clock layout** is chosen on the Clock tab: basic, with the Sun and Moon, or
with the forecast for the next hours. The Sun and Moon variant shows today's
max/min, sunrise and sunset, moonrise and moonset and the Moon phase, all for
the configured location. On a day when the Moon does not set or rise, the
nearest time after midnight is shown. When the weather line does not fit, the
wind is left out first.

**Name day** is shown on the clock above the date: in Czech from the Czech
calendar, in Slovak from the Slovak one, not in English.

**The aircraft route** (from–to) in the detail can be switched off on the
Aircraft tab. It is looked up by callsign and is sometimes wrong.

**Screen dots** at the top can hide themselves after switching (Screens tab:
always, or hide after 3, 5 or 10 s). A touch, a long press or switching from
the browser brings them back. The default is *always shown*.

## Weather radar

**Automatic** (default) picks the source by location: CHMI in Czechia,
RainViewer abroad. The other options are for those who want one fixed source.

**CHMI** is sharper but covers only Czechia and its surroundings; with a
location abroad the screen stays empty. It shows everything the radars see, at
full colour.

**CHMI masked** is the same image, but CHMI compares it with measurements at
2 km: only places where the rain really reaches the ground are at full colour,
the rest (rain that evaporates on the way, anvils of distant storms) is paler.
It answers "will it rain here?" better; plain CHMI is better for watching
storms. **RainViewer** covers Europe and the world. At closer ranges the image
is coarser, RainViewer has no more detail. The newest frame shows first, the
animation loads in the background. The legend changes with the source.

## Screen cycling: storm and aircraft nearby

Two options make the cycling smarter (the radar in the Weather radar card on
the Screens tab, the aircraft on the Aircraft tab):

- **Radar only when a storm is coming**: the weather radar joins the cycling
  only while an echo of at least the set strength (default 20 dBZ) is within
  the set distance (default 50 km). The newest CHMI frame is checked every
  5 minutes; after two calm frames the radar drops out again. Works even with
  the weather radar screen switched off.
- **Aircraft nearby**: when an aircraft comes within the set distance (default
  5 km), the Aircraft screen is shown for the set time (default 15 s), then the
  cycling carries on where it was. Each aircraft once per 15 minutes. *What to
  show* sets the course: **the detail at once**, **the radar first, then the
  detail**, or **the radar only**. On the radar the aircraft gets a cyan ring.

**Military aircraft** (Aircraft tab) always have an orange ring on the map.
The alert for them is switched on separately, has its own distance (default
50 km) and works even without the aircraft-nearby alert.

**Airports** (Aircraft tab): the runway and the airport code are drawn on the
map. Choose *Large and medium* or *Also small airfields*; small ones appear
only at closer ranges so the map does not get crowded.

**Window view** (Aircraft tab): the width of the view and how far you can see.
The window faces the direction at the top of the radar (see Controls). An
aircraft in the view takes priority for the alert over a nearer one you
cannot see from the window. The sector is drawn on the aircraft radar.

## 3D printer

> **⚠ Not yet tested with a real printer.** Reading follows the documentation
> of PrusaLink, Moonraker and OctoPrint. If something does not fit, please send
> the Printer line from the web status page.

The device can watch one 3D printer on the local network: **Prusa** via
PrusaLink (MK4, MK3.9, XL, MINI, CORE One, older MK3S with an RPi), **Klipper**
via Moonraker or **OctoPrint** (with an API key). Set it up on the **Printer**
tab: type, IP address (for Klipper optionally with a port, default 7125), for
Prusa the user name and password from the printer's menu (PrusaLink in the
network settings) or an API key.

The **3D print** screen is off by default; switch it on on the Screens tab. It
joins the cycling only while a print is running. It shows a ring of elapsed
and remaining time, the same as numbers including the finish time, the
material from the file and a graph of nozzle and bed temperature for the last
30 minutes.

Alerts for **print finished, error and pause** work even with the screen off.
The display switches to 3D print and holds the alert until you touch it (at
most 30 minutes, then a coloured dot stays on the clock). At night you choose
night brightness with blinking, full brightness, or calm without blinking.

**The password, user name and API key are remembered across restarts** (in
flash, which is not encrypted). They are never sent back to the browser. They
go into the settings export and import only after ticking *Password and API
key in export and import too*; such an export then needs the admin password,
if one is set.

Nothing is ever sent to the printer, the device only reads. An unreachable
printer does not slow down the display or the web.

## Exchange rates

The **Exchange rates** screen is off by default; switch it on on the Screens
tab and set it up on the **Rates & Crypto** tab. It shows up to six
currencies: their price in your home currency and an arrow with the change
since the previous rate.

The source follows the home currency. For **CZK** it is the **CNB** foreign
exchange rates, for the others (EUR, PLN, HUF, CHF, GBP, DKK, SEK, NOK, RON,
USD) the **ECB** reference rates; a rate between two non-euro currencies is
calculated via the euro. Home currency "automatic" means: Czech → CZK, Slovak
→ EUR, English → the currency of the country chosen for electricity
generation (otherwise EUR).

Rates are published once per working day (CNB around 14:30, ECB around 16:00).

## Crypto and source outages

The **Crypto** screen (off by default) shows up to 6 coins in the same home
currency and the change over 24 hours. The source is CoinGecko without a key,
once every 10 minutes; an optional Demo key goes on the Rates & Crypto tab and
is not stored in the export.

When a source does not work, a screen without data says "Source unavailable"
and when it will try again; a screen with data keeps showing it and marks it
as old.

## Several WiFi networks

The device remembers up to **three networks**. They are entered on the Control
tab and can be added even when the network is out of range. At startup the
strongest reachable one is used; after a lost connection the others are tried
after a minute.

## Home Assistant

> **⚠ Not yet tested with a real Home Assistant.** The format follows the
> documentation of the RESTful integration but has not been verified. If
> something does not fit, let me know.

The device can offer its data to Home Assistant. **Home Assistant downloads
the data itself** from

```
http://meteoplaneradar.local/api/ha
```

(or from the device's IP address). No MQTT, broker or add-on is needed, the
built-in **RESTful** integration is enough:

1. In the device's web settings, on the **Home Assistant** tab, tick *Make
   data available to Home Assistant*.
2. Copy the prepared block from that tab and paste it into Home Assistant's
   `configuration.yaml`.
3. Restart Home Assistant. Sensors `MPR Teplota`, `MPR Bourka`,
   `MPR Nejblizsi letadlo` and others appear.

The answer looks like this (shortened):

```json
{
  "temperature": 12.4, "wind_kmh": 14, "precip_mm": 0, "weather_code": 3,
  "today_min": 6.1, "today_max": 14.8, "sunrise": "06:41", "sunset": "16:52",
  "screen": "clock",
  "storm": { "active": false, "max_dbz": 16, "nearest_km": null, "frame": "10:05" },
  "aircraft": { "count": 3, "alert": false, "callsign": "CSA1234", "type": "A20N",
                "kind": "narrow-body", "distance_km": 4.2, "altitude_m": 3200,
                "in_window": true },
  "price_czk_kwh": 2.41, "renewable_pct": 18.5
}
```

The data is read-only and without a password; it says nothing that is not
visible on the display. Screens and range can be switched from Home Assistant
with `rest_command` calls to `/api/screen` and `/api/range`.

## Phone notifications (ntfy)

Alerts can also go to your phone through the ntfy app (Android, iOS, free, no
account): aircraft nearby, military aircraft, storm, 3D print and a new
firmware version. On the Notifications tab in the browser, switch them on and
let the page generate a topic, subscribe to the same topic in the ntfy app
and send a test message. An aircraft notice also shows the type, operator,
country and route. With more than one device, give each a name; it is shown
at the start of the notification. Storm notices are not sent in night mode.

## Beep

The board can beep on alerts, each kind with its own pattern (aircraft,
military aircraft, emergency squawk, storm, 3D print). It is off by default
and is switched on on the Notifications tab. It stays quiet in night mode.

## New firmware version

Now and then the device checks GitHub for a newer release. If there is one,
it says so on the Settings screen and in the browser (System tab, with a
download link). Nothing is downloaded or installed by itself, and the check
can be switched off. Not tested yet, as no newer release has been published.

---

## Flashing the firmware

**Over USB** (first flash and recovery): download `*.merged.bin` from
Releases, connect the board over USB-C and flash it at
[esp32flasher.chiptron.cz](https://esp32flasher.chiptron.cz) in Chrome or
Edge.

**Over WiFi**: download `*.ino.bin` (without `merged`) and upload it at
`http://meteoplaneradar.local/update`. The display goes dark during the
upload and lights up when it is done. The settings are kept.

---

## For developers

Arduino IDE, **ESP32 core 4.0.0**, libraries **GFX Library for Arduino** 1.7.0,
**PNGdec** 1.1.6, **ArduinoJson** 7.4.3, QRCode (included).
`WebServer`, `DNSServer`, `ESPmDNS`, `Update` and `Preferences` come with the
core.

IDE settings: ESP32S3 Dev Module, **PSRAM: OPI**, Flash 16 MB QIO,
**Partition Scheme: Custom** (`partitions.csv`, two app slots for OTA),
USB CDC On Boot: Enabled. Or `arduino-cli compile --profile default MeteoPlaneRadar`.

```
MeteoPlaneRadar.ino   screen manager, touch, main loop
Config.h              tunable constants
Settings.*            settings in NVS + JSON for the web
Lang.*                Czech, English and Slovak strings
Layout.*              screen bands and collision checks
WebConfig.* WebPage.h web server, API, portal, OTA
Net.*                 shared HTTPS download
Forecast.*            Open-Meteo: forecast, sun, air quality
Energy.*              spot electricity price and generation mix
ADSB.* Route.*        aircraft from adsb.fi and their routes
PlaneInfo.h           country of registration and operator for notifications
Notify.*              phone notifications (ntfy)
Buzzer.*              buzzer beeps
FwCheck.*             check for a new version on GitHub
Board.* Touch*.*      board detection and touch
NightMode.*           night brightness and display off
RainViewer.*          tiled radar
StormWatch.*          storm watch from the CHMI frame
PrintWatch.* PrintParse.*  3D printer watch
Fx.* FxParse.*        CNB / ECB exchange rates
Crypto.*              crypto from CoinGecko
RateTable.*           table of rates and coins
SrcHealth.h           data source state, retries and data age
Moon.*                moonrise, moonset and phase, calculated on the device
NameDay.* NameDays.h  name days on the clock
PlaneWatch.*          aircraft nearby and window view
PlaneIcon.*           aircraft icons by type
AAFont.* ClockFonts.h smooth clock typeface
Screen*.{h,cpp}       the individual screens
tools/gen_airports.py generator of AirportsData.h from OurAirports data
```

**Why elements do not overlap:** a screen reserves its bands before the map is
drawn. Anything placed by data (town labels, callsigns) then has to ask for
room, and when it is taken it is not drawn at all. The `LY_*` constants in
`Layout.h` keep the same elements on the same lines across screens. With
`TEXT_CHECK 1` in `Config.h` the device reports texts that overlap or run past
the edge of the display on the serial line.

**Time** comes from the `Date` header of the responses the device downloads
anyway; NTP is not used. The time zone is `TZ_INFO` in `Config.h`.

The serial log (115200 Bd) goes to both USB-C connectors. The device state is
also on the web status page.

---

## Data sources

For personal non-commercial use only; respect the providers' terms.

**Aircraft, registration and type:** [adsb.fi](https://adsb.fi) · **routes:** [adsb.lol](https://adsb.lol), [adsbdb](https://www.adsbdb.com) ·
**precipitation Czechia:** [CHMI](https://opendata.chmi.cz) ·
**precipitation world:** [RainViewer](https://www.rainviewer.com) ·
**weather, air quality, geocoding:** [Open-Meteo](https://open-meteo.com) ·
**electricity prices:** OTE-ČR via [spotovaelektrina.cz](https://spotovaelektrina.cz) ·
**electricity generation:** ENTSO-E via [energy-charts](https://api.energy-charts.info) (Fraunhofer ISE) ·
**exchange rates:** [CNB](https://www.cnb.cz), [ECB](https://data.ecb.europa.eu) ·
**crypto:** [Data provided by CoinGecko](https://www.coingecko.com/en/api) ·
**location by IP:** [ip-api.com](http://ip-api.com) ·
**map:** borders Natural Earth (public domain), towns [GeoNames](https://www.geonames.org) (CC BY 4.0), airports [OurAirports](https://ourairports.com/data/) (public domain) ·
**time:** `Date` header (no NTP) ·
**aircraft icon groups:** [ADS-B Radar](https://adsb-radar.com/help/icons.html) ·
**name days:** [namedays-cs](https://github.com/OzzyCzech/namedays-cs) (Roman Ožana, MIT),
[slovak-name-days](https://github.com/jozefgrencik/slovak-name-days) (Jozef Grenčík, MIT; official calendar of the Slovak Ministry of Culture)

## Contributors

- **[Pájeníčko.cz](https://pajenicko.cz)**
  - **Support for the Waveshare ESP32-S3-Touch-LCD-2.8C.** The board is
    recognised at startup by its touch controller, so one binary runs on both
    the 2.1 and the 2.8C and nobody has to pick which file to flash.
  - **The weather radar legend can be hidden** (a switch in the web settings).
- **Petr Gomola**
  - **Phone notifications via ntfy** and the idea for more reliable downloads
    over long uptimes, both from his modifications of the project. Thank you!

## Built on

- [ok1cdj/MeteoPlaneRadar](https://github.com/ok1cdj/MeteoPlaneRadar) – fork by Ondra OK1CDJ; the idea of RainViewer, the forecast screen, optional screens and their cycling came from it
- [CooLajz/waveshare-hodiny](https://github.com/CooLajz/waveshare-hodiny) – Home Assistant dashboard on the same board; inspiration for the clock, seconds ring, night mode and web configuration
- [MatixYo/ESP32-Plane-Radar](https://github.com/MatixYo/ESP32-Plane-Radar) – the original aircraft radar and the adsb.fi source
- [Selbyl/ESP32-S30Touch-LCD-2.1_Plane-Radar](https://github.com/Selbyl/ESP32-S30Touch-LCD-2.1_Plane-Radar) – port to the Waveshare 480×480
- [mylms/ESP-MeteoRadar](https://github.com/mylms/ESP-MeteoRadar) – CHMI precipitation radar

## License

**MIT**, see [LICENSE.txt](LICENSE.txt). It covers the source code and the
binaries built from it. The project has no copyleft dependency.

The clock typefaces (**Inter**, **Poppins**) are under the SIL Open Font
License 1.1, which allows embedding them in firmware. The mapping of aircraft
types to icons follows the scheme of
[adsb-radar.com](https://adsb-radar.com/help/icons.html).

**MIT does not cover the data.** **GeoNames**, **CHMI**, **RainViewer** and
**Open-Meteo** require **attribution**; Open-Meteo and adsb.fi have free APIs
for non-commercial use only. Details are in `LICENSE.txt`; **read all of it
before using the project commercially.**

Beyond the license, I would be glad if you kept the **chiptron.cz** line on
the Settings screen.

Change history: [CHANGELOG.md](CHANGELOG.md). Version: `MeteoPlaneRadar/Version.h`.
