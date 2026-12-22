// =============================================================================
//  MeteoPlaneRadar
//  Extra facts about an aircraft for phone notifications - no download needed.
//
//  1) Country of registration from the ICAO 24-bit address. Every state gets a
//     block of addresses (ICAO Annex 10, vol. III), so "43c04e" is a British
//     airframe and "ae1ff3" an American one, whatever its callsign. Only the
//     blocks that realistically show up over Europe are listed; anything else
//     simply returns nullptr and the line is left out.
//  2) Operator from a well-known military callsign prefix ("RRR" Royal Air
//     Force, "RCH" US Air Mobility Command...). Only a fallback: adsb.fi's own
//     "ownOp" field wins when it is there.
//
//  Texts are UTF-8 - they go to a phone, not to the display font.
//
//  Project: MeteoPlaneRadar - live aircraft radar
//  Author:  Petr / chiptron.cz   (vyvoj / development: chiptron.cz)
//  Web:     https://chiptron.cz
// =============================================================================
#pragma once
#include <Arduino.h>
#include <string.h>
#include <stdlib.h>
#include "Lang.h"

struct IcaoBlock { uint32_t lo, hi; const char* cz; const char* en; const char* sk; };

static const IcaoBlock ICAO_BLOCKS[] = {
  { 0x004000, 0x0043FF, "Zimbabwe", "Zimbabwe", "Zimbabwe" },
  { 0x010000, 0x017FFF, "Egypt", "Egypt", "Egypt" },
  { 0x020000, 0x027FFF, "Maroko", "Morocco", "Maroko" },
  { 0x06A000, 0x06A3FF, "Katar", "Qatar", "Katar" },
  { 0x0A0000, 0x0A7FFF, "Alžírsko", "Algeria", "Alžírsko" },
  { 0x100000, 0x1FFFFF, "Rusko", "Russia", "Rusko" },
  { 0x300000, 0x33FFFF, "Itálie", "Italy", "Taliansko" },
  { 0x340000, 0x37FFFF, "Španělsko", "Spain", "Španielsko" },
  { 0x380000, 0x3BFFFF, "Francie", "France", "Francúzsko" },
  { 0x3C0000, 0x3FFFFF, "Německo", "Germany", "Nemecko" },
  { 0x400000, 0x43FFFF, "Velká Británie", "United Kingdom", "Veľká Británia" },
  { 0x440000, 0x447FFF, "Rakousko", "Austria", "Rakúsko" },
  { 0x448000, 0x44FFFF, "Belgie", "Belgium", "Belgicko" },
  { 0x450000, 0x457FFF, "Bulharsko", "Bulgaria", "Bulharsko" },
  { 0x458000, 0x45FFFF, "Dánsko", "Denmark", "Dánsko" },
  { 0x460000, 0x467FFF, "Finsko", "Finland", "Fínsko" },
  { 0x468000, 0x46FFFF, "Řecko", "Greece", "Grécko" },
  { 0x470000, 0x477FFF, "Maďarsko", "Hungary", "Maďarsko" },
  { 0x478000, 0x47FFFF, "Norsko", "Norway", "Nórsko" },
  { 0x480000, 0x487FFF, "Nizozemsko", "Netherlands", "Holandsko" },
  { 0x488000, 0x48FFFF, "Polsko", "Poland", "Poľsko" },
  { 0x490000, 0x497FFF, "Portugalsko", "Portugal", "Portugalsko" },
  { 0x498000, 0x49FFFF, "Česko", "Czechia", "Česko" },
  { 0x4A0000, 0x4A7FFF, "Rumunsko", "Romania", "Rumunsko" },
  { 0x4A8000, 0x4AFFFF, "Švédsko", "Sweden", "Švédsko" },
  { 0x4B0000, 0x4B7FFF, "Švýcarsko", "Switzerland", "Švajčiarsko" },
  { 0x4B8000, 0x4BFFFF, "Turecko", "Turkey", "Turecko" },
  { 0x4C0000, 0x4C7FFF, "Srbsko", "Serbia", "Srbsko" },
  { 0x4C8000, 0x4C83FF, "Kypr", "Cyprus", "Cyprus" },
  { 0x4CA000, 0x4CAFFF, "Irsko", "Ireland", "Írsko" },
  { 0x4CC000, 0x4CCFFF, "Island", "Iceland", "Island" },
  { 0x4D0000, 0x4D03FF, "Lucembursko", "Luxembourg", "Luxembursko" },
  { 0x4D2000, 0x4D23FF, "Malta", "Malta", "Malta" },
  { 0x501000, 0x5013FF, "Albánie", "Albania", "Albánsko" },
  { 0x501C00, 0x501FFF, "Chorvatsko", "Croatia", "Chorvátsko" },
  { 0x502C00, 0x502FFF, "Lotyšsko", "Latvia", "Lotyšsko" },
  { 0x503C00, 0x503FFF, "Litva", "Lithuania", "Litva" },
  { 0x504C00, 0x504FFF, "Moldavsko", "Moldova", "Moldavsko" },
  { 0x505C00, 0x505FFF, "Slovensko", "Slovakia", "Slovensko" },
  { 0x506C00, 0x506FFF, "Slovinsko", "Slovenia", "Slovinsko" },
  { 0x508000, 0x50FFFF, "Ukrajina", "Ukraine", "Ukrajina" },
  { 0x510000, 0x5103FF, "Bělorusko", "Belarus", "Bielorusko" },
  { 0x511000, 0x5113FF, "Estonsko", "Estonia", "Estónsko" },
  { 0x512000, 0x5123FF, "Severní Makedonie", "North Macedonia", "Severné Macedónsko" },
  { 0x513000, 0x5133FF, "Bosna a Hercegovina", "Bosnia and Herzegovina", "Bosna a Hercegovina" },
  { 0x514000, 0x5143FF, "Gruzie", "Georgia", "Gruzínsko" },
  { 0x516000, 0x5163FF, "Černá Hora", "Montenegro", "Čierna Hora" },
  { 0x600000, 0x6003FF, "Arménie", "Armenia", "Arménsko" },
  { 0x600800, 0x600BFF, "Ázerbájdžán", "Azerbaijan", "Azerbajdžan" },
  { 0x683000, 0x6833FF, "Kazachstán", "Kazakhstan", "Kazachstan" },
  { 0x710000, 0x717FFF, "Saúdská Arábie", "Saudi Arabia", "Saudská Arábia" },
  { 0x718000, 0x71FFFF, "Jižní Korea", "South Korea", "Južná Kórea" },
  { 0x728000, 0x72FFFF, "Irák", "Iraq", "Irak" },
  { 0x730000, 0x737FFF, "Írán", "Iran", "Irán" },
  { 0x738000, 0x73FFFF, "Izrael", "Israel", "Izrael" },
  { 0x740000, 0x747FFF, "Jordánsko", "Jordan", "Jordánsko" },
  { 0x760000, 0x767FFF, "Pákistán", "Pakistan", "Pakistan" },
  { 0x780000, 0x7BFFFF, "Čína", "China", "Čína" },
  { 0x7C0000, 0x7FFFFF, "Austrálie", "Australia", "Austrália" },
  { 0x800000, 0x83FFFF, "Indie", "India", "India" },
  { 0x840000, 0x87FFFF, "Japonsko", "Japan", "Japonsko" },
  { 0x896000, 0x896FFF, "Spojené arabské emiráty", "United Arab Emirates", "Spojené arabské emiráty" },
  { 0xA00000, 0xAFFFFF, "USA", "USA", "USA" },
  { 0xC00000, 0xC3FFFF, "Kanada", "Canada", "Kanada" },
  { 0xC80000, 0xC87FFF, "Nový Zéland", "New Zealand", "Nový Zéland" },
  { 0xE40000, 0xE7FFFF, "Brazílie", "Brazil", "Brazília" },
};

// Country of registration for an ICAO hex address ("43c04e"), or nullptr.
// Non-ICAO targets ("~1a2b3c", TIS-B/ADS-R) have no country.
static inline const char* PlaneInfo_Country(const char* hex) {
  if (!hex || !hex[0] || hex[0] == '~') return nullptr;
  char* end = nullptr;
  const unsigned long a = strtoul(hex, &end, 16);
  if (!end || *end) return nullptr;
  const uint8_t lang = Lang_Get();
  for (const IcaoBlock& b : ICAO_BLOCKS)
    if (a >= b.lo && a <= b.hi)
      return lang == LANG_EN ? b.en : lang == LANG_SK ? b.sk : b.cz;
  return nullptr;
}

// Well-known military callsign prefixes. Proper names, so mostly the same in
// every language.
struct MilPrefix { const char* pfx; const char* cz; const char* en; };
static const MilPrefix MIL_PREFIXES[] = {
  { "RCH",  "US Air Force (Air Mobility Command)", "US Air Force (Air Mobility Command)" },
  { "SAM",  "US Air Force (Special Air Mission)", "US Air Force (Special Air Mission)" },
  { "CNV",  "US Navy", "US Navy" },
  { "PAT",  "US Army", "US Army" },
  { "RRR",  "Royal Air Force", "Royal Air Force" },
  { "GAF",  "Luftwaffe (Německo)", "Luftwaffe (Germany)" },
  { "CEF",  "Vzdušné síly AČR", "Czech Air Force" },
  { "PLF",  "Polské letectvo", "Polish Air Force" },
  { "FAF",  "Francouzské letectvo", "French Air and Space Force" },
  { "CTM",  "Francouzské letectvo (COTAM)", "French Air and Space Force (COTAM)" },
  { "IAM",  "Italské letectvo", "Italian Air Force" },
  { "AME",  "Španělské letectvo", "Spanish Air and Space Force" },
  { "BAF",  "Belgické letectvo", "Belgian Air Component" },
  { "NAF",  "Nizozemské letectvo", "Royal Netherlands Air Force" },
  { "CFC",  "Kanadské ozbrojené síly", "Canadian Forces" },
  { "IRL",  "Irský letecký sbor", "Irish Air Corps" },
  { "AFP",  "Portugalské letectvo", "Portuguese Air Force" },
  { "NATO", "NATO", "NATO" },
  { "RSD",  "Rusko – státní letka", "Russia – state flight detachment" },
};

// Operator guessed from the callsign prefix, or nullptr. The prefix must be
// followed by a digit ("RRR6204"), so an ordinary word does not match.
static inline const char* PlaneInfo_MilOperator(const char* callsign) {
  if (!callsign) return nullptr;
  while (*callsign == ' ') callsign++;
  const bool en = Lang_Get() == LANG_EN;
  for (const MilPrefix& p : MIL_PREFIXES) {
    const size_t n = strlen(p.pfx);
    if (strncmp(callsign, p.pfx, n) == 0 && isdigit((unsigned char)callsign[n]))
      return en ? p.en : p.cz;
  }
  return nullptr;
}
