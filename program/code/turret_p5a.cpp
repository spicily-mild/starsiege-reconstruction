// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x443458-0x44347c: the slot-66 override). Names are GUESSES (turret_p.h).
#include "turret_p.h"

// 0x443458 (vtable slot 66, retail name Turret::StaticShape_vfunc_66; called setQueryId in the swapped StaticShape part)
void Turret::setQueryIdVirt(int id)   // 170th: int (retail 0x443458 passes edx on to 0x4570f0 untouched; fearcc4 C case 052 calls slot 66 with a dword)
{
   StaticShape::setQueryId(id);   // was ((StaticShape *)this)->... on the stand-in
   char q = queryId;
   sensor.queryCopy = q;
   setTarget(0);
}
