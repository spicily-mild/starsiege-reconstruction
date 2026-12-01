// Reconstruction (partial file, twin integration). Retail 1.000 0x40f84c-0x40f8d0 (1 function, 122 B, no _DATA).
// Code from recon/twins/job06.cpp (twin job06, verified SAME-SHAPE by scripts/twin_verify.py).
// headers109 2026-11-29 (W-057 resolved): the twin's stand-ins ScopeOwner / ScopeObj were the cloak object and the reactor record: `this` is
// vehicle_p.h CloakState (was ScopeOwner: sky = rec, +0; visibleDist = mass, +0x18), the argument the reactor object at Vehicle +0x9c8 (Obj9c8 =
// ShieldEffectList; was ScopeObj **), whose +0 `ref` is the ReactorDefinition of mountable_p.h (was ScopeObj::radius = f0b4, +0xb4).
// File name kept (placeholder). Names GUESSES (0.3): the range of the cloak, grown by the mass above the record's limit.
#include "vehicle_p.h"

// 0x40f84c
float CloakState::getScope(Obj9c8 *o)
{
   float k = 1.1f;
   float t = o->ref ? ((ReactorDefinition *) o->ref)->output /* was f0b4, H-016 */ : 0.0f;
   float dist = k * t;
   if (mass > rec->f0b4) {
      float x = (mass / rec->f0b4 - 1.0f) * 2.0f;
      dist = (x * x + 1.0f) * dist;
   }
   return dist;
}
