// PARTIAL FILE 1 (retail 0x4193d0-0x419748: getTeamName .. sub_4196e4, with the flag 0x6b72e0 and the aggregate 0x6b72e4; part 2 = teamHost_p2.cpp inspectReadTeam (DIFF, not swapped), part 3 = teamHost_p3.cpp printHostilities with the literals).
// Reconstruction (Starsiege-only; matcher run "teamhost" 2026-11-29): the team / hostility file, retail 1.000 0x4193d0-0x419840 (GUESS name
// "teamHost.cpp"; no retail string names the file). Bounds (evidence): the file before it (compType, 0x419204-0x4193d0) ends with its static
// initialiser/destructor pair (0x4193b0 / 0x4193c0) and owns _DATA up to 0x6b72dc; this file owns the flag 0x6b72e0, the 5-entry
// {string id, team bit} aggregate 0x6b72e4 (copied by rep movsd in 0x4196e4), a third ".dtb .dtf .sae" header literal run (0x6b730c: grdBlock.h,
// grdFile.h, simAction.h) and the literals "%s: " (0x6b7317), " " (0x6b731b), the last one at 0x6b7320 padded to 0x6b7324. The next file (playerPacketStream,
// 0x419840) starts with the Axis/Timer helper set and its own header run. No static pair, no class: all functions are free functions.
// Team model (retail): a team is a one-bit mask 1, 2, 4, 8 (teams 0..3); names are the string ids 0x1fc46 (1), 0x1fc48 (2), 0x1fc47 (4),
// 0x1fc49 (8), 0x1fd63 (none/neutral). hostileMask (0x71e074, another file's .bss) holds per team index the mask of teams hostile to it (PROGRESS_LOG 136th).
// Sources: Tribes has no relative (sources.py: only the console command getTeamName in FearPlugin.cpp); callers in recon declare these
// under several names (getTeamName/sub_4194c4; sub_4194c4, sub_419414, ...). Names are GUESSES (0.3-0.4), the callers' names are kept where one
// Placeholder names (kept as was-names): sub_4194c4 was teamIndex, sub_419414 teamFromName, sub_4194f0 teamSideCode, sub_419514 teamChoiceSideCode, sub_419534 sideCodeTeam, sub_4196e4 inspectWriteTeam: the swapped callers (esNavMarker, missionBrief_p2, vehicle_m3c, staticShape_p2c, staticInterior) use the sub_ names, one name per address.
// is in use. Inspect::write/read(des, val, n, list) bodies are the inline Tribes ones (tribes/darkstar/Sim/inc/inspect.h:295, 450).
#include "simBase.h"
#include "console.h"
#include "simTagDictionary.h"
#include <inspect.h>
#include <string.h>
#include <stdio.h>
#include <string.h>

typedef unsigned char BYTE;
class SimManager;
class BitStream;
extern unsigned char hostileMask[];     // 0x71e074 (another file's .bss; one name since 137th)

#define IDITG_TEAM 400057      // 0x61ab9 (staticShape_p.h)

BYTE hostilitiesChanged = 0;   // 0x6b72e0 (GUESS 0.3)

int sub_4194c4(char team);

// 0x4193d0: the display name of a team bit (second parameter, the manager the callers pass, is not used by retail)
const char *getTeamName(BYTE team, SimManager *manager)
{
   switch (sub_4194c4(team))
   {
      case 0: return SimTagDictionary::getString(0x1fc46);
      case 1: return SimTagDictionary::getString(0x1fc48);
      case 2: return SimTagDictionary::getString(0x1fc47);
      case 3: return SimTagDictionary::getString(0x1fc49);
   }
   return 0;
}

// 0x419414 (GUESS 0.3): team bit of a team name, 0 when unknown
int sub_419414(const char *name, SimManager *manager)
{
   char c;
   if (!name || !(c = *name))
      return 0;
   if (!stricmp(name, SimTagDictionary::getString(0x1fc46))) return 1;
   if (!stricmp(name, SimTagDictionary::getString(0x1fc48))) return 2;
   if (!stricmp(name, SimTagDictionary::getString(0x1fc47))) return 4;
   if (!stricmp(name, SimTagDictionary::getString(0x1fc49))) return 8;
   if (!stricmp(name, SimTagDictionary::getString(0x1fd63))) return 0;
   return 0;
}

// 0x4194c4: team bit 1, 2, 4, 8 -> 0..3, else -1
int sub_4194c4(char team)
{
   switch (team)
   {
      case 1: return 0;
      case 2: return 1;
      case 4: return 2;
      case 8: return 3;
   }
   return -1;
}

// 0x4194f0 (GUESS 0.3): team bit -> side code 0xf0..0xf3, else 0xf9
unsigned char sub_4194f0(unsigned char team)
{
   switch (team)
   {
      case 1: return 0xf0;
      case 2: return 0xf1;
      case 4: return 0xf2;
      case 8: return 0xf3;
   }
   return 0xf9;
}

// 0x419514 (GUESS 0.3): inspector choice -> side code
unsigned char sub_419514(int index)
{
   switch (index)
   {
      case 0: return 0xf0;
      case 1: return 0xf1;
      case 2: return 0xf2;
      case 3: return 0xf3;
   }
   return 0xf9;
}

// 0x419534 (GUESS 0.3): side code -> team bit
char sub_419534(char code)
{
   switch (code)
   {
      case (char)0xf0: return 1;
      case (char)0xf1: return 2;
      case (char)0xf2: return 4;
      case (char)0xf3: return 8;
   }
   return 0;
}

// 0x419558 (GUESS 0.3): the colour of a team index (r, g, b)
struct TeamColor { float r, g, b; TeamColor &set(float x, float y, float z) { r = x; g = y; b = z; return *this; } };
TeamColor *teamColor(int team, TeamColor *out)
{
   switch (team)
   {
      case 0: return &out->set(1.0f, 1.0f, 0.0f);
      case 1: return &out->set(0.0f, 0.0f, 1.0f);
      case 2: return &out->set(1.0f, 0.0f, 0.0f);
      case 3: return &out->set(1.0f, 0.0f, 1.0f);
   }
   return &out->set(0.0f, 1.0f, 1.0f);
}

// 0x4195d4 (GUESS 0.2; esCSDelegate.cpp calls it "setHostilityMode"): team play, every team hostile to the others
void setHostilityTeamPlay()
{
   for (int i = 0; i < 4; i++)
      hostileMask[i] = ~(1 << i) & 0xf;
}

// 0x4195f4 (GUESS 0.2): everyone hostile to everyone, itself included
void setHostilityAll()
{
   for (int i = 0; i < 4; i++)
      hostileMask[i] = 0xf;
}

// 0x419608 (GUESS 0.2): make a team hostile to no one and everyone allied to... clears its bit in every mask
void clearHostility(BYTE team)
{
   hostilitiesChanged = 1;
   hostileMask[sub_4194c4(team)] = 0;
   for (int i = 0; i < 4; i++)
      hostileMask[i] &= ~team & 0xf;
}

// 0x41963c (GUESS 0.2): set / clear the hostility between two teams, both directions
void setHostility(BYTE a, BYTE b, char on)
{
   hostilitiesChanged = 1;
   if (on)
   {
      hostileMask[sub_4194c4(a)] |= b;
      hostileMask[sub_4194c4(b)] |= a;
   }
   else
   {
      hostileMask[sub_4194c4(a)] &= ~b;
      hostileMask[sub_4194c4(b)] &= ~a;
   }
}

// 0x419694 / 0x4196bc: the four masks as 4 bits each (BitStream::writeInt/readInt)
void packHostilities(BitStream *bs)
{
   for (int i = 0; i < 4; i++)
      bs->writeInt(hostileMask[i], 4);
}

void unpackHostilities(BitStream *bs)
{
   for (int i = 0; i < 4; i++)
      hostileMask[i] = bs->readInt(4);
}

// 0x4196e4 (GUESS 0.4; staticShape_p.h sub_4196e4): the team selection field of the inspector, a list of five {string id, team bit} pairs
void sub_4196e4(Inspect *insp, int team)
{
   Inspect::SimTagValPair pairs[5] = {
      { 0x1fd63, 0 }, { 0x1fc46, 1 }, { 0x1fc48, 2 }, { 0x1fc47, 4 }, { 0x1fc49, 8 } };
   insp->write(IDITG_TEAM, team, 5, pairs);
}
