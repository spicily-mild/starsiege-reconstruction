// Reconstruction (private header of vehicle_w15*.cpp = the inspect and net block of the Vehicle file A, retail 1.000 0x46d6c4-0x46eed0; nothing else includes it; vehw15, 2026-12-05).
// Adds to vehicle_m3.h (and through it vehicle_p.h) only declarations of free functions and tables the three functions call; no member of Vehicle is added. All names GUESSES.
#ifndef _VEHICLE_W15_P_H_
#define _VEHICLE_W15_P_H_
#include "vehicle_m3.h"
#include <string.h>
#include "mountable_p.h"
extern VectorPtr<MountableDefinition *> componentDefs;   // 0x71e064 (array 0x71e070; as compType_p1.cpp declares it)
extern int componentInspectCounts[];            // 0x71fc6c (GUESS 0.3: per component slot the list size inspectWrite stored, read back by inspectRead)
MountableDefinition *findComponent(int id);      // 0x4192a8 (compType_p1.cpp)
int sub_419748(Inspect *insp);                   // 0x419748 (teamHost_p2.cpp inspectReadTeam; the swapped callers use the sub_ name; returns the low four bits of the team list)
void sub_4196e4(Inspect *insp, int team);        // 0x4196e4 (teamHost_p1.cpp, swapped)
// inline in retail (GUESS name; inspectWrite copies a string into a 0x51-byte buffer four times and the sprintf buffer three times, always with `dst[0] = 0` and an `if (src)` test, kept for an array source too)
inline void copyString(char *dst, const char *src)
{
   dst[0] = 0;
   if (src)
      strcpy(dst, src);
}
// inline in retail (GUESS name 0.3; inspectWrite expands it twice): the engine's current turn term as the inspector shows it, 0 without an engine record
inline float engineTurn(EngineState &e)
{
   if (e.rec == 0)
      return 0.0f;
   if (e.def == 0)
      return 0.0;
   return (e.def->health * e.scale + 1.0f) * e.v4 * 0.5f;
}
#endif
