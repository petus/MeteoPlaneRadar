# Changelog

Podstatné změny v projektu **MeteoPlaneRadar**, od nejnovější verze.
Verze je v `MeteoPlaneRadar/Version.h` a ukazuje se na obrazovce Nastavení,
na webu a v sériovém výpisu.

---

## [1.0.2]

### Opraveno

- Zařízení se restartovalo (důvod restartu WATCHDOG), když některá online
  služba neodpovídala. Nejčastěji to způsobil zdroj dat o výrobě elektřiny.
- Po restartu v noci se displej nerozsvítí naplno, zůstane noční jas.
- Meteoradar po nepovedeném stahování neztratí snímky, které už má.
  Stahují se jen ty, které chybí.
- Prázdná odpověď služby nesmaže poslední ceny, kurzy kryptoměn ani předpověď.
- Šipky změny u kurzů ČNB se doplní i po nepovedeném stažení předchozího kurzu.

### Změněno

- V jednu chvíli stahuje jen jedna služba, střídají se. Výpadek jedné tak
  nezdrží ostatní.
- Když nejde celý internet, stahování se na 30 až 120 sekund zastaví a pak
  se zkusí znovu.
- Nedostupná služba se zkouší v delších odstupech.
- Teplota starší než 90 minut je šedá a u předpovědi se ukáže „stará data“.
  Kvalita ovzduší se po stejné době skryje.
- Notifikace, kterou se nepodaří odeslat do 10 minut, se zahodí.
- Ve webovém stavu je u restartu WATCHDOG vidět, na kterou službu se čekalo.
- Z webu zmizelo upozornění, že Home Assistant není vyzkoušený. Funguje.

## [1.0.1]

### Přidáno

- **Název zařízení u notifikací**: kdo má víc zařízení, pozná, odkud
  notifikace přišla (např. „Obývák: Blíží se bouřka“). Nastavuje se
  v záložce Notifikace.

### Změněno

- Notifikace na bouřku nechodí v nočním režimu.
- V den, kdy Měsíc nezapadne nebo nevyjde, ukazují hodiny místo „--“
  nejbližší čas po půlnoci.
- Méně zápisů do paměti flash při připojování k WiFi.

## [1.0.0]

### Přidáno

- **Vítr se směrem** (např. „14 km/h SZ“) u hodin a v předpovědi.
- **Číslo týdne** u data na hodinách.
- **Vojenská letadla**: oranžový kroužek na mapě, nápis „vojenské“
  v detailu a vlastní upozornění s nastavitelnou vzdáleností.
- **Letiště na mapě letadel**: dráha a kód letiště. Velká a střední
  letiště v Evropě, na přání i malá v ČR a okolí.
- **OctoPrint** jako třetí typ tiskárny vedle Prusy a Klipperu. *Zatím
  nevyzkoušeno na skutečné tiskárně.*
- **Upozornění na novou verzi firmwaru** na obrazovce Nastavení a na webu.
  Firmware se dál nahrává ručně.
- **Meteoradar „Automaticky“**: v ČR ČHMÚ, v zahraničí RainViewer. Nová
  výchozí volba.
- **Upozornění do mobilu (ntfy)**: letadlo poblíž, vojenské letadlo, bouřka,
  3D tisk a nová verze firmwaru. U letadla i typ, provozovatel, země a trasa.
  Nápad a předloha od **Petra Gomoly**, díky!
- **Pípnutí bzučákem** při upozornění, každý typ jiným vzorem. Ve výchozím
  stavu vypnuto, v nočním režimu ticho.
- **Záložka Notifikace** ve webovém nastavení (ntfy a pípnutí).
- **Celý název typu v detailu letadla** (např. „Boeing C-17A Globemaster
  III“), když letadlo nemá známou trasu.

### Změněno

- Spolehlivější stahování při dlouhém běhu.
- „Výroba ČR“ se jmenuje „Výroba elektřiny“, protože země jde vybrat.
- ESP32 core 4.0.0 a aktuální knihovny.
- Sériový výpis jde na oba USB-C konektory.

### Opraveno

- Meteoradar RainViewer po startu občas zůstal prázdný.

## [0.9.9]

### Přidáno

- **Upozornění „letadlo poblíž“ ve dvou krocích**: volba *Co ukázat*
  (hned detail, nejdřív radar a pak detail, nebo jen radar).
- **Ikona letadla v detailu**, natočená podle kurzu a v barvě podle výšky.

## [0.9.8]

### Přidáno

- Upozornění na letadlo poblíž jde zobrazit i bez detailu, jen s kroužkem
  kolem letadla.

### Změněno

- **Web: každá obrazovka má svou záložku** (nově Hodiny a Meteoradar),
  vidět jen se zapnutou obrazovkou. Záložka Vzhled se jmenuje Displej.
- **Web: všechno se ukládá hned**, tlačítko Uložit zmizelo. Změny, které
  potřebují restart, ukáže pruh s tlačítkem **Restartovat teď**; jinak se
  zařízení restartuje samo za 2 minuty.
- Trasa letadla se při výpadku jednoho zdroje bere z druhého (adsb.lol,
  adsbdb). Stavová stránka ukazuje, který zdroj je aktivní.
- Tečky obrazovek se vejdou na kulatý displej i při mnoha obrazovkách.

## [0.9.7]

### Přidáno

- **Obrazovka Kryptoměny**: až 6 mincí v domácí měně a změna za 24 hodin,
  zdroj CoinGecko.
- **Hodiny „Slunce a Měsíc“**: východ a západ Slunce i Měsíce a fáze
  Měsíce. Měsíc se počítá přímo v zařízení.
- **Trasa letadla se zase zobrazuje**: když adsb.lol neodpoví, zeptá se
  zařízení adsbdb.com a samo zkontroluje, jestli trasa sedí k poloze.
- Když se řádek počasí na hodinách nevejde, vynechá se vítr.

### Výpadky zdrojů

- Obrazovka nezůstane na „Načítám…“: bez dat napíše „Zdroj nedostupný“
  a kdy zkusí znovu.
- Stará data zůstanou na displeji a jsou označená jako stará.
- Nefunkční zdroj se zkouší s rostoucí pauzou.

## [0.9.6]

### Přidáno

- **Obrazovka Kurzy měn**: až šest měn v domácí měně se změnou proti
  předchozímu kurzu. Pro korunu kurzy ČNB, pro ostatní měny ECB.
- Webová záložka Kurzy: domácí měna a výběr měn.

## [0.9.4]

### Přidáno

- Výroba elektřiny ukazuje název země ve středu prstence.

### Opraveno

- Tenké tmavé čáry v barevných prstencích Ceny elektřiny a Výroby.
- Po změně země se data výroby načtou hned, ne až za 15 minut.
- Slepený popisek „OZE“.

## [0.9.3]

### Přidáno

- **Rozložení hodin na výběr**: základní, s dnešním max/min a sluncem, nebo
  s předpovědí na příští hodiny.
- Větší čas v pixelovém písmu.

## [0.9.2]

### Přidáno

- **Svátek na hodinách** nad datem, česky podle českého a slovensky podle
  slovenského kalendáře.
- Zvýrazněné vteřiny po pěti na vteřinovém prstenci.
- **Noční jas podle času** (vedle ručního a podle slunce).
- **Vypnutí displeje v noci**: zařízení běží dál, dotyk nebo upozornění
  displej rozsvítí.

### Opraveno

- Zamrzlý displej při výpadku spojení uprostřed stahování.
- Po 49,7 dnech běhu se mohlo zastavit střídání obrazovek.
- Hlídací pes se zapíná hned po startu a při zaseknutí zařízení restartuje.

## [0.9.1]

### Přidáno

- Trasu letadla v detailu jde vypnout.
- Tečky obrazovek nahoře mohou po chvíli samy zmizet.

## [0.9.0]

### Přidáno

- **Hlídání 3D tiskárny**: Prusa (PrusaLink) a Klipper (Moonraker). Nová
  obrazovka 3D tisk s průběhem, zbývajícím časem, materiálem a grafem teplot.
- **Upozornění na konec tisku, chybu a pozastavení**, i s vypnutou
  obrazovkou.
- Home Assistant dostal údaje o tisku.

### Poznámky

- Zařízení tiskárně nic neposílá, jen čte. Nedostupná tiskárna nezpomalí
  displej ani web.
- Heslo a API klíč tiskárny jdou do exportu nastavení jen po zaškrtnutí.
- *Zatím nevyzkoušeno se skutečnou tiskárnou.*

## [0.8.7]

### Opraveno

- Výšky letadel (legenda, hranice barev, filtr) se řídí volbou jednotek.

## [0.8.6]

### Přidáno

- **Slovenčina** na displeji i na webu.
- Kontrola překrývání textů na displeji.

### Změněno

- Heslo správce má vlastní kartu a tlačítko na záložce Systém.
- Směr okna a směr nahoře na radaru jsou jedno nastavení.
- Přehlednější webové nastavení, funguje i na telefonu.

### Opraveno

- Zařízení po restartu nezůstane viset na QR kódu: každé dvě minuty hledá
  uloženou síť a po 30 minutách bez obsluhy se restartuje.
- Popisky letadel a měst se nekreslí přes okraj displeje ani pod detail.

## [0.8.5]

### Změněno

- **Vyhlazené písmo na všech obrazovkách**, s diakritikou.

### Opraveno

- Špatné hodnoty v legendě meteoradaru ČHMÚ.

## [0.8.4]

### Změněno

- Šetrnější k API letadel: při chybách se zařízení ptá s rostoucí pauzou.
- Stará data o letadlech zešednou a po deseti minutách se přestanou kreslit.
- Střídání obrazovek se kvůli výpadku dat nezastaví.

## [0.8.3]

### Opraveno

- Výroba elektřiny zůstávala na „Načítám“, když zdroj neměl čerstvá data.

## [0.8.2]

### Přidáno

- Vysvětlivky ikon letadel ve webovém nastavení.

## [0.8.1]

### Opraveno

- Názvy měst na meteoradaru jsou čitelné i nad srážkami.

## [0.8.0]

### Přidáno

- **Meteoradar jen při bouřce**: meteoradar se do střídání přidá, jen když
  se blíží srážky.
- **Letadlo poblíž**: při přiblížení letadla se ukáže obrazovka Letadla
  s jeho detailem.
- **Výhled z okna**: letadlo, které je vidět z okna, má při upozornění
  přednost.
- **Až tři WiFi sítě.**
- **Home Assistant** přes integraci RESTful. *Nevyzkoušeno.*
- **ČHMÚ masked** jako třetí zdroj meteoradaru.
- Vlastní barvy výšek letadel.

### Změněno

- Vyhlazené písmo na hodinách (Inter, Poppins, Inter tenké, pixelové).
- Ikony letadel podle typu.

## [0.7.0]

### Přidáno

- **Cena elektřiny**: spotová cena z OTE na ciferníku, dnes i zítra.
- **Výroba ČR**: z čeho se vyrábí elektřina, podíl OZE, spotřeba.
- Webová záložka Energie s přirážkou a DPH.

### Změněno

- Předpověď ukazuje nyní, dvě tříhodinová okna a dny v týdnu.
- Časové pásmo se řídí polohou.
- Na displeji je „°C“ místo „degC“.

## [0.6.6]

### Přidáno

- Legendu na meteoradaru jde skrýt.

## [0.6.5]

### Přidáno

- **Podpora desky Waveshare ESP32-S3-Touch-LCD-2.8C.** Jedna binárka běží
  na obou deskách, deska se pozná podle dotykového řadiče.
- Deska je uvedená na stavové stránce webu.

## [0.6.4]

### Opraveno

- Radar letadel zůstával prázdný.
- Meteoradar se přestal aktualizovat.
- Několik příčin nečekaných restartů při stahování.

## [0.6.3]

### Opraveno

- V detailu letadla se ukazovala trasa, která neodpovídala skutečnosti.
- Trasa se ukáže hned, ne až s dalším stažením letadel.

### Změněno

- Trasy z adsb.lol, registrace a typ letadla z adsb.fi.

## [0.6.2]

### Opraveno

- Automatické střídání se po prvním dotyku zastavilo.

### Změněno

- Aktualizace firmwaru bez knihovny ElegantOTA. Projekt je celý pod MIT.

## [0.6.1]

### Opraveno

- Několik chyb webového nastavení a obrazovky s QR kódem.

### Změněno

- Střídání obrazovek se nastavuje v sekundách.
- Většina nastavení se ukládá hned po změně.

## [0.6.0]

### Přidáno

- **Webové nastavení** na `http://meteoplaneradar.local/`.
- **Obrazovky Hodiny a Předpověď.**
- **RainViewer**: meteoradar funguje i v zahraničí.
- Volitelné obrazovky a jejich střídání, noční jas, angličtina.
- Nouzové squawky, filtry letadel a sledovaný volací znak.
- Dálkové ovládání z webu.

### Poznámky k aktualizaci

- Uloženou WiFi je potřeba zadat znovu.

## [0.5.5]

### Přidáno

- Česká města s vlastními zkratkami (PHA, OVA, PLZ).
- Popisky měst se nepřekrývají.
- Meteoradar používá stejnou mapu Evropy jako radar letadel.
- Čas a venkovní teplota na radaru letadel i na meteoradaru.
- Rozsah „celá ČR“ na meteoradaru.
- Odkud a kam letadlo letí.

### Opraveno

- Meteoradar při načítání nezčerná.
- Názvy měst s diakritikou se vykreslují správně.
- Poloha na meteoradaru u velkých rozsahů.

## [0.5.4]

### Opraveno

- Displej po chvíli zčernal.

### Přidáno

- Hlídání displeje: když přestane vykreslovat, zařízení ho oživí nebo se
  restartuje.

## [0.5.3]

### Opraveno

- Přejetí prstem se rozpadalo na několik klepnutí.
- Čas u snímků meteoradaru byl v létě o hodinu vedle.
- Bílý záblesk při startu.

## [0.5.2]

### Změněno

- Otočení mapy se zadává jako světový směr nahoře (S, SV, V …). Po
  aktualizaci je potřeba ho nastavit znovu.

## [0.5.1]

### Opraveno

- Detail letadla se zavíral sám od sebe.

## [0.5]

### Přidáno

- Otočení mapy letadel a značky světových stran.

### Změněno

- Rozhraní je česky.

### Opraveno

- Trhající se pás uprostřed displeje.
- Detail letadla se nezavře při krátkém výpadku dat.

## [0.4]

> **Upozornění:** z verze 0.3 a starší se na 0.4 nedá přejít přes WiFi.
> Jednou je potřeba nahrát `*.merged.bin` přes USB.

### Přidáno

- Aktualizace firmwaru přes WiFi.
- Zařízení si pamatuje poslední obrazovku a rozsah.
- Verze firmwaru na obrazovce Nastavení.

## [0.3]

### Změněno

- Spolehlivější stahování letadel.
- Dlouhý stisk přepíná obrazovky doleva a doprava.

### Opraveno

- Radar při chybě stahování nebliká na prázdno.

## [0.2]

### Přidáno

- První veřejná verze: radar letadel (adsb.fi) a animovaný meteoradar ČHMÚ
  na kulatém displeji.
