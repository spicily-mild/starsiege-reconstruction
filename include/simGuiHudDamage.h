// Private declarations of the HudMtrDamage file (retail 1.000 0x520e40-0x523438; class run dmg1, 2026-11-25). Only simGuiHudDamage*.cpp include it.
#ifndef _SIMGUIHUDDAMAGE_H_
#define _SIMGUIHUDDAMAGE_H_

namespace TS { class SceneLighting; class Light; }

// The two file-level pointers of the damage figure's scene (retail _DATA 0x6de864 and 0x6de868, both zero at start; renderShape 0x521794 news them
// on its first call, shutdownE 0x521764 deletes the lights). Names GUESSES (0.3): sources.py hudLights showed nothing.
extern TS::SceneLighting *hudLights;    // 0x6de864
extern TS::Light *hudLight;             // 0x6de868

// The query of type 0x494 as renderShape 0x521794 sends it (retail stack frame: +0 type, +8 byte, +0x10 and +0x14 zeroed, +0x18 and +0x1c are
// the answer: the target's shape instance and the thread playing on it). The same type 0x494 is AimQuery494 in simGuiHudAimRet.h, which
// reads the +0x18 member as a box record and +0x1c as a matrix: a union in truth. Names GUESSES (0.2).
#include "esShapeInstance.h"
struct DamageShapeQuery : public SimQuery
{
   int d04;                           // +4 (not written by the sender)
   unsigned char flag08;              // +8
   int pad0c;
   int d10, d14;                      // +0x10, +0x14
   ESShapeInstance *shape;            // +0x18 (answer)
   TSShapeInstance::Thread *thread;   // +0x1c (answer)
   DamageShapeQuery() { type = 0x494; flag08 = 0; d10 = 0; d14 = 0; }
};

#endif
