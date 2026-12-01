// Reconstruction (private header of missionBrief_p2.cpp, retail 1.000 0x552f78-0x553650; nothing else includes it). GUESSES (0.2-0.3) read
// off the retail code at the offsets named. Local views, because SaveGame.h and vehicle_p.h cannot be included next to datRegistry_p.h /
// missionBrief_p.h (DatRegistry, Reporter are declared in each). Data names have no type in the mangled name, so the views do not change
// any symbol: gSaveGame is the object at 0x74c16c (class SaveGame, SaveGame.h; +0x190 campaign, +0x160 current[4], pilot at +4).
#ifndef _MISSIONBRIEF_P2_H_
#define _MISSIONBRIEF_P2_H_

#include "missionBrief_p.h"
#include <simBase.h>

struct ReportPilot { char pad0[0xc]; int id; char pad10[8]; int kills18; char pad1c[0x13c - 0x1c]; };   // Pilot (0x13c B): id +0xc, a counter +0x18 (GUESS 0.2)
struct ReportCampaign { char pad[0xfe88]; const char *playerTeam; };                                     // Campaign +0xfe88 (registered as "playerTeam")
struct ReportSave
{
   char pad0[4];
   ReportPilot pilot;                    // +0x004
   char pad140[0x160 - 0x140];
   ReportPilot *current[4];              // +0x160
   char pad170[0x190 - 0x170];
   ReportCampaign *campaign;             // +0x190
};
extern ReportSave gSaveGame;             // 0x74c16c

struct ReportDef { char pad[0x10]; int id; };                       // what +0x204 of a vehicle points to (VehicleDef +0x10 is the tag id passed to the lists; vehicle_p.h)
struct ReportObj                                                    // an object seen through the type bits the report tests
{
   char pad0[0x48]; BitSet32 type;       // +0x48 (SimObject::type)
   char pad4c[0x204 - 0x4c]; ReportDef *def;           // +0x204 vehicle definition (type bit 0x4000: vehicle)
   char pad208[0x428 - 0x208]; unsigned char team428;  // +0x428 (vehicles)
   char pad429[0x9bc - 0x429]; int pilotId;            // +0x9bc (vehicle +0x9bc, the pilot id)
};
class StaticShape { public: char pad[0x360]; unsigned char team360; /* +0x360 (type bit 0x20 objects; staticShape_p.h queryId) */ int sub_4573b8(); };                    // 0x4573b8 (staticShape_p3c.cpp, swapped; GUESS 0.3: the tag id of the shape's first name)
char sub_419414(const char *teamName, SimManager *manager);         // 0x419414 (another file; GUESS 0.2: team bit of a team name)
int  sub_4194c4(char team);                                         // 0x4194c4 (as vehicle_p.h: 1, 2, 4, 8 -> 0..3)
extern unsigned char hostileMask[];                                          // 0x71e074 (as vehicle_p.h)

#endif
