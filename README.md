# MeteoPlaneRadar

**Hodiny, radar letadel, srážkový meteoradar, předpověď počasí a ceny
elektřiny na kulatém dotykovém displeji.** Běží na deskách Waveshare
ESP32-S3-Touch-LCD-2.1 a ESP32-S3-Touch-LCD-2.8C a nastavuje se z prohlížeče.

> Vyvíjí **[chiptron.cz](https://chiptron.cz)** a Claude AI.
> English version: **[README_EN.md](README_EN.md)**

> Projekt je zdarma. Pokud ho chcete podpořit, můžete mi koupit kávu na **https://buymeacoffee.com/chiptroncz**.

---

![Obrazovky](https://github.com/petus/MeteoPlaneRadar/blob/main/obrazovky.png)

## Co to umí

| Obrazovka | Co ukazuje | Zdroj |
| --- | --- | --- |
| **Hodiny** | čas, datum, číslo týdne, svátek (CZ/SK), počasí s větrem a jeho směrem, vteřinový prstenec | Open-Meteo |
| **Letadla** | letadla v okolí s ikonou podle typu, letiště, označení vojenských letadel, detail letu včetně trasy a celého názvu typu | adsb.fi, adsb.lol, adsbdb |
| **Meteoradar** | animovaná srážková situace | ČHMÚ, ČHMÚ masked nebo RainViewer |
| **Předpověď** | nyní, +3 h, +6 h, dnes, zítra, pozítří a další dny, ovzduší a pyl | Open-Meteo |
| **Cena elektřiny** | spotová cena na 24hodinovém ciferníku, dnes i zítra | OTE přes spotovaelektrina.cz |
| **Výroba elektřiny** | z čeho se vyrábí, podíl OZE, spotřeba, vývoz (zdroj se zpožděním 1–2 h, čas dat je na obrazovce) | ENTSO-E přes energy-charts |
| **3D tisk** | průběh tisku na prstenci, zbývající čas, materiál, graf teplot | vaše tiskárna (PrusaLink, Moonraker, OctoPrint) |
| **Kurzy měn** | až 6 měn v domácí měně se změnou proti předchozímu kurzu | ČNB (pro CZK), jinak ECB |
| **Kryptoměny** | až 6 mincí v domácí měně se změnou za 24 h | CoinGecko |
| **Nastavení** | jas, orientace mapy, jednotky, jazyk | – |

Všechny kromě Nastavení jde vypnout, Nastavení je dostupné vždy. Rozhraní je
česky, slovensky nebo anglicky. Písmo pro celý displej se volí na webu: vyhlazené Inter, Poppins,
Inter tenké (s diakritikou), nebo původní pixelové.

Obě energetické obrazovky jsou ve výchozím stavu vypnuté (zapnou se ve
webovém nastavení) a dokud jsou vypnuté, zařízení jejich data nestahuje.
Zobrazená cena je **burzovní**, ne to, co platíte. Vlastní přirážku a DPH
si lze doplnit na záložce Energie.

## Hardware

**Waveshare ESP32-S3-Touch-LCD-2.1** nebo **ESP32-S3-Touch-LCD-2.8C** –
ESP32-S3R8 (8 MB PSRAM, 16 MB flash), kulatý displej 480×480 s řadičem
ST7701, expandér TCA9554. Dotyk je CST820 (2.1), respektive GT911 (2.8C).
Stačí deska a USB-C kabel, nic se nepájí.

Obě desky jsou pinově totožné a **jedna binárka běží na obou**. Firmware desku
pozná při startu podle dotykového řadiče; kterou desku našel, ukazuje sériový
výpis a stavová stránka webu. Kdyby ji určil špatně, dá se nastavit napevno
přes `BOARD_FORCE` v `Config.h`.

---

## První zapnutí

1. Nahrajte firmware (viz níže) a zapněte desku.
2. Připojte se k otevřené síti **`MeteoPlaneRadar`** (na displeji je QR kód).
3. Otevřete `http://192.168.4.1/`, vyberte svou WiFi a uložte.

Přístupový bod zůstane aktivní, dokud síť nezadáte. Pokud už má zařízení nějakou
síť uloženou a jen se k ní po startu nepřipojilo (třeba po výpadku proudu ještě
nenaběhl router), každé dvě minuty se podívá, jestli je síť zpátky, a připojí se.
Když se na přístupový bod 30 minut nikdo nepřipojí, zařízení se restartuje.

Po připojení najdete nastavení na
**`http://meteoplaneradar.local/`** nebo na IP adrese, která je vypsaná na
obrazovce Nastavení.

## Nastavení v prohlížeči

Web běží trvale. Nastavíte v něm polohu (i vyhledáním města), které obrazovky
zobrazovat a jestli se mají střídat, zdroj meteoradaru, jazyk (čeština,
slovenčina, English – platí pro web i displej), denní a noční
jas, vzhled hodin, filtry letadel a upozornění na nouzové squawky. Je tam i
dálkové ovládání (přepínání obrazovek a rozsahu bez dotyku displeje), stavová
stránka, export a import nastavení a aktualizace firmwaru. V záložce
**Notifikace** se zapínají upozornění do mobilu (ntfy) a pípnutí bzučákem.

**Všechno se ukládá hned po změně.** Tři věci se projeví až po restartu:
poloha, výběr obrazovek a zdroj meteoradaru. Po jejich změně se dole objeví
pruh s tlačítkem **Restartovat teď**; když ho nepoužijete, zařízení se
restartuje samo 2 minuty po poslední takové změně. Vlastní tlačítka mají jen
WiFi, uložené sítě, údaje tiskárny, klíč CoinGecko a heslo správce.

**Každá obrazovka má svou záložku** (Hodiny, Letadla, Meteoradar, Energie,
Tiskárna, Kurzy & Krypto), která je vidět jen se zapnutou obrazovkou.
Výjimkou jsou funkce, které fungují i s vypnutou obrazovkou: letadlo poblíž,
meteoradar jen při bouřce a hlídání tiskárny. Záložka Displej má věci společné
pro celý displej: jas, noční režim, vypnutí v noci a písmo.

### Heslo

Heslo je **nepovinné a ve výchozím stavu žádné není**, takže aktualizace
firmwaru, import nastavení i tovární reset jsou přístupné komukoli, kdo se
dostane na adresu zařízení. Nastavíte ho v záložce Systém v kartě **Změnit heslo
správce**: *Současné heslo* poprvé necháte prázdné, nové zadáte dvakrát.
Prázdné nové heslo ochranu zase vypne. Pole **Heslo správce** nahoře slouží
k odemčení exportu, importu a továrního resetu. Uživatelské jméno na stránce
`/update` je `admin`.

Heslo se ukládá nešifrovaně. Chrání před ostatními v domácnosti, ne před
někým, kdo si přečte paměť zařízení nebo odposlouchává síť.

**Zapomenuté heslo** jde zrušit jedině podržením tlačítka **BOOT při startu
(~3 s)**. To provede tovární reset, takže smaže i WiFi a všechna ostatní
nastavení.

## Ovládání

| Gesto | Akce |
| --- | --- |
| **Přejetí prstem** | změna rozsahu (letadla, meteoradar) |
| **Krátké klepnutí** | výběr letadla / přepnutí den–noc na hodinách |
| **Dlouhý stisk vlevo / vpravo** | předchozí / následující obrazovka |
| **BOOT při startu (~3 s)** | tovární reset |

Na obrazovce Nastavení se řádkem `Nahore` volí, **který světový směr je nahoře**
na radaru letadel, tedy kam se díváte z okna. Na webu je to pole *Okno míří na*,
podle něj se kreslí i výhled z okna. Meteoradar se neotáčí.

**Noc a vypnutý displej.** Noční jas se zapíná ručně, podle slunce, nebo podle
času (záložka Displej). Displej se může ve zvoleném čase úplně vypnout
(např. 23:00–6:00). Zařízení běží dál, dotyk ho rozsvítí na 30 s a upozornění
ho rozsvítí, pokud to povolíte.

**Rozložení hodin** si vyberete na záložce Hodiny: základní, se Sluncem
a Měsícem, nebo s předpovědí na příští hodiny. Varianta se Sluncem a Měsícem
ukazuje dnešní max/min, východ a západ Slunce i Měsíce a fázi Měsíce, vše pro
nastavenou polohu. Když Měsíc daný den nezapadne nebo nevyjde, ukáže se
nejbližší čas po půlnoci. Když se řádek počasí nevejde, vynechá se nejdřív vítr.

**Svátek** se ukazuje na hodinách nad datem: česky podle českého,
slovensky podle slovenského kalendáře, v angličtině ne.

**Trasu letadla** (odkud–kam) v detailu jde vypnout na záložce Letadla.
Dohledává se podle volacího znaku a občas nesedí.

**Tečky obrazovek** nahoře mohou po přepnutí samy zmizet (záložka Obrazovky:
vždy, nebo skrýt po 3, 5 či 10 s). Vrátí je dotyk, dlouhý stisk nebo přepnutí
z prohlížeče. Výchozí je *vždy zobrazené*.

## Meteoradar

**Automaticky** (výchozí) vybere zdroj podle polohy: v ČR ČHMÚ, v zahraničí
RainViewer. Ostatní volby jsou pro ty, kdo chtějí jeden zdroj napevno.

**ČHMÚ** je ostřejší, ale pokrývá jen ČR a okolí; s polohou v zahraničí zůstane
obrazovka prázdná. Ukazuje všechno, co radary vidí, plnou barvou.

**ČHMÚ masked** je tentýž snímek, ale ČHMÚ ho porovná s měřením ve výšce 2 km:
plnou barvou jsou jen místa, kde srážky opravdu dopadají na zem, zbytek
(srážky, které se cestou vypaří, kovadliny vzdálených bouřek) je bledší. Na
otázku „bude u nás pršet?“ odpovídá přesněji, pro sledování bouřek je lepší
plný ČHMÚ. **RainViewer** pokrývá Evropu i svět. Na bližších rozsazích je obraz
hrubší, víc detailu RainViewer nemá. Nejdřív se ukáže nejnovější snímek,
animace se dotáhne na pozadí. Legenda se přepíná podle zdroje.

## Střídání obrazovek: bouřka a letadlo poblíž

Dvě volby dělají ze střídání něco chytřejšího (meteoradar v kartě Meteoradar
na záložce Obrazovky, letadlo na záložce Letadla):

- **Meteoradar jen při bouřce**: meteoradar se do střídání přidá, jen když je
  do zadané vzdálenosti (výchozí 50 km) odraz aspoň zadané síly (výchozí
  20 dBZ). Kontroluje se každých 5 minut nejnovější snímek ČHMÚ. Po dvou
  klidných snímcích meteoradar zase vypadne. Funguje i s jinak vypnutou
  obrazovkou Meteoradar.
- **Letadlo poblíž**: když se letadlo přiblíží na zadanou vzdálenost (výchozí
  5 km), obrazovka Letadla se ukáže na zadanou dobu (výchozí 15 s) a pak se
  pokračuje tam, kde se skončilo. Každé letadlo jednou za 15 minut. Volba
  *Co ukázat* určuje průběh: **hned detail**, **nejdřív radar, pak detail**,
  nebo **jen radar**. Na radaru má letadlo tyrkysový kroužek.

**Vojenská letadla** (záložka Letadla) mají na mapě vždy oranžový kroužek.
Upozornění na ně se zapíná zvlášť, má vlastní vzdálenost (výchozí 50 km)
a funguje i bez upozornění na letadlo poblíž.

**Letiště** (záložka Letadla): na mapě se kreslí dráha a kód letiště. Volba
*Velká a střední* nebo *I malá letiště*; malá se ukazují jen při bližším
rozsahu, aby mapa nebyla přeplněná.

**Výhled z okna** (záložka Letadla): šířka výhledu a dohled. Směr okna je směr
nahoře na radaru (viz Ovládání).
Letadlo ve výhledu má při upozornění přednost před bližším letadlem, které
z okna vidět není. Výseč se zakreslí do radaru letadel.

## 3D tiskárna

> **⚠ Zatím nevyzkoušeno se skutečnou tiskárnou.** Čtení odpovídá dokumentaci
> PrusaLinku, Moonrakeru a OctoPrintu. Pokud něco nesedí, pošlete prosím řádek
> Tiskárna ze stavové stránky webu.

Zařízení umí hlídat jednu 3D tiskárnu v místní síti: **Prusa** přes PrusaLink
(MK4, MK3.9, XL, MINI, CORE One, starší MK3S s RPi), **Klipper** přes
Moonraker nebo **OctoPrint** (s API klíčem). Nastavuje se na záložce **Tiskárna**: typ, IP adresa (u Klipperu
případně s portem, výchozí je 7125), u Prusy jméno a heslo z menu tiskárny
(v nastavení sítě u PrusaLinku) nebo API klíč.

Obrazovka **3D tisk** je ve výchozím stavu vypnutá, zapíná se na záložce
Obrazovky. Do střídání obrazovek se zařadí jen během tisku. Ukazuje prstenec
uplynulého a zbývajícího času, stejné údaje číslem včetně času dokončení,
materiál ze souboru a graf teploty trysky a podložky za posledních 30 minut.

Upozornění na **konec tisku, chybu a pozastavení** chodí, i když je obrazovka
vypnutá. Displej se přepne na 3D tisk a drží upozornění, dokud se ho
nedotknete (nejdéle 30 minut, potom zůstane barevná tečka na hodinách).
V noci volíte noční jas s blikáním, plný jas, nebo klid bez blikání.

**Heslo, jméno a API klíč si zařízení pamatuje i po restartu** (ve flash, která
není šifrovaná). Na web se nikdy nevracejí. Do exportu a importu nastavení
jdou jen po zaškrtnutí *Heslo a API klíč i do exportu a importu nastavení*;
takový export pak chce heslo správce, pokud je nastavené.

Tiskárně se nikdy nic neposílá, zařízení jen čte. Nedostupná tiskárna
nezpomalí displej ani web.

## Kurzy měn

Obrazovka **Kurzy měn** je ve výchozím stavu vypnutá, zapíná se na záložce
Obrazovky, nastavuje na záložce **Kurzy & Krypto**. Ukazuje až šest měn: kolik stojí
v domácí měně a šipkou změnu proti předchozímu kurzu.

Zdroj se řídí domácí měnou. Pro **CZK** jsou to kurzy devizového trhu
**ČNB**, pro ostatní (EUR, PLN, HUF, CHF, GBP, DKK, SEK, NOK, RON, USD)
referenční kurzy **ECB**; kurz mezi dvěma měnami jinými než euro se přepočítá
přes euro. Domácí měna „automaticky“ znamená: čeština → CZK, slovenština →
EUR, angličtina → měna země vybrané u výroby elektřiny (jinak EUR).

Kurz se vyhlašuje jednou za pracovní den (ČNB kolem 14:30, ECB kolem 16:00).

## Kryptoměny a výpadky zdrojů

Obrazovka **Kryptoměny** (ve výchozím stavu vypnutá) ukazuje až 6 mincí
v téže domácí měně a změnu za 24 hodin. Zdroj je CoinGecko bez klíče, dotaz
jednou za 10 minut; nepovinný Demo klíč se zadává na záložce Kurzy & Krypto a do
exportu se neukládá. Miliony se píšou jako „2,05 mil.“.

Když zdroj nefunguje, obrazovka bez dat napíše „Zdroj nedostupný“ a kdy
zkusí znovu; obrazovka s daty je ukazuje dál a označí je jako stará.

## Více WiFi sítí

Zařízení si pamatuje až **tři sítě**. Zapisují se v záložce Ovládání a jdou
zadat i když síť zrovna není v dosahu. Při startu se zkusí nejsilnější
dosažitelná, po výpadku spojení se po minutě projdou ostatní.

## Home Assistant

> **⚠ Tato funkce nebyla vyzkoušena se skutečným Home Assistantem.** Formát
> odpovídá dokumentaci integrace RESTful, ale ověřený zatím není. Pokud něco
> nesedí, dejte vědět.

Zařízení umí Home Assistantu nabídnout svá data. Funguje to opačně, než by se
čekalo: **Home Assistant si data sám stahuje** z adresy

```
http://meteoplaneradar.local/api/ha
```

(nebo z IP adresy zařízení). Nepotřebujete MQTT, broker ani doplněk, stačí
integrace **RESTful**, která je v Home Assistantu vestavěná. Postup:

1. Ve webovém nastavení zařízení na záložce **Home Assistant** zaškrtněte
   *Zpřístupnit data pro Home Assistant*.
2. Zkopírujte z té záložky připravený blok a vložte ho do
   `configuration.yaml` v Home Assistantu.
3. Restartujte Home Assistant. Objeví se senzory `MPR Teplota`, `MPR Bourka`,
   `MPR Nejblizsi letadlo` a další.

Odpověď vypadá takhle (zkráceno):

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

Data jsou jen ke čtení a bez hesla, neříkají nic, co by nebylo vidět na
displeji. Přepínat obrazovky a rozsah z Home Assistantu jde přes `rest_command`
na adresy `/api/screen` a `/api/range`.

## Upozornění do mobilu (ntfy)

Upozornění můžou chodit i do mobilu přes aplikaci ntfy (Android, iOS,
zdarma, bez účtu): letadlo poblíž, vojenské letadlo, bouřka, 3D tisk a nová
verze firmwaru. Na webu v záložce Notifikace zapněte upozornění a nechte
vygenerovat téma, v aplikaci ntfy se přihlaste k odběru stejného tématu
a pošlete zkušební zprávu. Zpráva o letadle ukáže i typ, provozovatele,
zemi a trasu. Kdo má víc zařízení, může každému dát název, který se objeví
na začátku notifikace. V nočním režimu notifikace na bouřku nechodí.

## Pípnutí

Deska umí při upozornění pípnout, každý typ jiným vzorem (letadlo,
vojenské letadlo, nouzový kód, bouřka, 3D tisk). Ve výchozím stavu je to
vypnuté, zapíná se v záložce Notifikace. V nočním režimu je ticho.

## Nová verze firmwaru

Zařízení se občas podívá na GitHub, jestli nevyšla novější verze. Když ano,
ukáže to na obrazovce Nastavení a na webu (záložka Systém, s odkazem ke
stažení). Nic se nestahuje ani neinstaluje samo, upozornění jde vypnout.
Zatím to není vyzkoušené, protože novější verze na GitHubu ještě nevyšla.

---

## Nahrání firmwaru

**Přes USB** (první nahrání a záchrana): stáhněte `*.merged.bin` z Releases,
připojte desku přes USB-C a nahrajte na
[esp32flasher.chiptron.cz](https://esp32flasher.chiptron.cz) v Chrome nebo Edge.

**Přes WiFi**: stáhněte `*.ino.bin` (bez `merged`) a nahrajte na
`http://meteoplaneradar.local/update`. Displej během nahrávání zhasne, po
dokončení se rozsvítí. Nastavení zůstane zachované.

---

## Pro vývojáře

Arduino IDE, **ESP32 core 4.0.0**, knihovny **GFX Library for Arduino** 1.7.0,
**PNGdec** 1.1.6, **ArduinoJson** 7.4.3, QRCode (přibalen).
`WebServer`, `DNSServer`, `ESPmDNS`, `Update` a `Preferences` jsou v core.

Nastavení IDE: ESP32S3 Dev Module, **PSRAM: OPI**, Flash 16 MB QIO,
**Partition Scheme: Custom** (`partitions.csv`, dvě aplikační oblasti pro OTA),
USB CDC On Boot: Enabled. Nebo `arduino-cli compile --profile default MeteoPlaneRadar`.

```
MeteoPlaneRadar.ino   správce obrazovek, dotyk, hlavní smyčka
Config.h              laditelné konstanty
Settings.*            nastavení v NVS + JSON pro web
Lang.*                české, anglické a slovenské řetězce
Layout.*              pásy obrazovky a hlídání kolizí
WebConfig.* WebPage.h webový server, API, portál, OTA
Net.*                 sdílené HTTPS stahování
Forecast.*            Open-Meteo: předpověď, slunce, ovzduší
Energy.*              spotová cena elektřiny a mix výroby
ADSB.* Route.*        letadla z adsb.fi a jejich trasy
PlaneInfo.h           země registrace a provozovatel pro notifikace
Notify.*              upozornění do mobilu (ntfy)
Buzzer.*              pípání bzučákem
FwCheck.*             kontrola nové verze na GitHubu
Board.* Touch*.*      rozpoznání desky a dotyk
NightMode.*           noční jas a vypnutí displeje
RainViewer.*          dlaždicový radar
StormWatch.*          hlídání bouřky ze snímku ČHMÚ
PrintWatch.* PrintParse.*  hlídání 3D tiskárny
Fx.* FxParse.*        kurzy měn ČNB / ECB
Crypto.*              kryptoměny z CoinGecko
RateTable.*           tabulka kurzů a kryptoměn
SrcHealth.h           stav zdroje dat, opakování a stáří dat
Moon.*                východ, západ a fáze Měsíce, výpočet v zařízení
NameDay.* NameDays.h  svátky na hodinách
PlaneWatch.*          hlídání letadel poblíž a výhledu z okna
PlaneIcon.*           ikony letadel podle typu
AAFont.* ClockFonts.h vyhlazené písmo hodin
Screen*.{h,cpp}       jednotlivé obrazovky
tools/gen_airports.py generátor AirportsData.h z dat OurAirports
```

**Proč se prvky nepřekrývají:** obrazovka si své pásy zabere dřív, než se kreslí
mapa. Cokoli umístěného podle dat (popisky měst, callsigny) si pak musí místo
vyžádat, a když je zabrané, nekreslí se vůbec. Konstanty `LY_*` v `Layout.h`
drží stejné prvky na stejných řádcích napříč obrazovkami. S `TEXT_CHECK 1`
v `Config.h` zařízení hlásí na sériovou linku texty, které se překrývají nebo
přesahují okraj displeje.

**Čas** se bere z hlavičky `Date` odpovědí, které zařízení stahuje tak jako tak,
NTP se nepoužívá. Časové pásmo je v `TZ_INFO` v `Config.h`.

Sériový výpis (115200 Bd) jde na oba USB-C konektory. Stav zařízení je vidět
i na stavové stránce webu.

---

## Zdroje dat

Jen pro osobní nekomerční použití, respektujte podmínky poskytovatelů.

**Letadla, registrace a typ:** [adsb.fi](https://adsb.fi) · **trasy:** [adsb.lol](https://adsb.lol), [adsbdb](https://www.adsbdb.com) ·
**srážky ČR:** [ČHMÚ](https://opendata.chmi.cz) ·
**srážky svět:** [RainViewer](https://www.rainviewer.com) ·
**počasí, ovzduší, geokódování:** [Open-Meteo](https://open-meteo.com) ·
**ceny elektřiny:** OTE-ČR přes [spotovaelektrina.cz](https://spotovaelektrina.cz) ·
**výroba elektřiny:** ENTSO-E přes [energy-charts](https://api.energy-charts.info) (Fraunhofer ISE) ·
**kurzy měn:** [ČNB](https://www.cnb.cz), [ECB](https://data.ecb.europa.eu) ·
**kryptoměny:** [Data provided by CoinGecko](https://www.coingecko.com/en/api) ·
**poloha podle IP:** [ip-api.com](http://ip-api.com) ·
**mapa:** hranice Natural Earth (public domain), města [GeoNames](https://www.geonames.org) (CC BY 4.0), letiště [OurAirports](https://ourairports.com/data/) (public domain) ·
**čas:** hlavička `Date` (bez NTP) ·
**rozdělení ikon letadel:** [ADS-B Radar](https://adsb-radar.com/help/icons.html) ·
**svátky:** [namedays-cs](https://github.com/OzzyCzech/namedays-cs) (Roman Ožana, MIT),
[slovak-name-days](https://github.com/jozefgrencik/slovak-name-days) (Jozef Grenčík, MIT; oficiální kalendár MK SR)

## Přispěvatelé

- **[Pájeníčko.cz](https://pajenicko.cz)**
  - **Podpora desky Waveshare ESP32-S3-Touch-LCD-2.8C.** Deska se pozná při
    startu podle dotykového řadiče, takže jedna binárka běží na 2.1 i na 2.8C
    a nikdo nemusí vybírat, který soubor nahrát.
  - **Legendu na meteoradaru jde skrýt** (přepínač ve webovém nastavení).
- **Petr Gomola**
  - **Upozornění do mobilu přes ntfy** a nápad na spolehlivější stahování při
    dlouhém běhu, obojí z jeho úprav projektu. Díky!

## Z čeho projekt vychází

- [ok1cdj/MeteoPlaneRadar](https://github.com/ok1cdj/MeteoPlaneRadar) – fork Ondry OK1CDJ; odtud pochází nápad na RainViewer, obrazovku předpovědi, volitelné obrazovky a jejich střídání
- [CooLajz/waveshare-hodiny](https://github.com/CooLajz/waveshare-hodiny) – Home Assistant dashboard na stejné desce; inspirace pro hodiny, vteřinový prstenec, noční režim a webovou konfiguraci
- [MatixYo/ESP32-Plane-Radar](https://github.com/MatixYo/ESP32-Plane-Radar) – původní radar letadel a zdroj adsb.fi
- [Selbyl/ESP32-S30Touch-LCD-2.1_Plane-Radar](https://github.com/Selbyl/ESP32-S30Touch-LCD-2.1_Plane-Radar) – port na Waveshare 480×480
- [mylms/ESP-MeteoRadar](https://github.com/mylms/ESP-MeteoRadar) – srážkový meteoradar ČHMÚ

## Licence

**MIT**, viz [LICENSE.txt](LICENSE.txt). Vztahuje se na zdrojový kód i na
binárky z něj přeložené. Projekt nemá žádnou copyleftovou závislost.

Písma hodin (**Inter**, **Poppins**) jsou pod licencí SIL Open Font License
1.1, která vložení do firmwaru dovoluje. Přiřazení typů letadel k ikonám
vychází ze schématu [adsb-radar.com](https://adsb-radar.com/help/icons.html).

**Na data se MIT nevztahuje.** **GeoNames**, **ČHMÚ**, **RainViewer** a
**Open-Meteo** vyžadují **uvedení zdroje**; Open-Meteo a adsb.fi mají bezplatné
API určené jen pro nekomerční použití. Podrobnosti jsou v `LICENSE.txt`;
**přečtěte si ho celý, než projekt použijete komerčně.**

Nad rámec licence budeme rádi, když na obrazovce nastavení ponecháte řádek
**chiptron.cz**.

Historie změn: [CHANGELOG.md](CHANGELOG.md). Verze: `MeteoPlaneRadar/Version.h`.
