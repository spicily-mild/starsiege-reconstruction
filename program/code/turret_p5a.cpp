// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x443458-0x44347c: the slot-66 override). Names are GUESSES (turret_p.h).
#include "turret_p.h"

// 0x443458 (vtable slot 66, retail name Turret::StaticShape_vfunc_66; called setQueryId in the swapped StaticShape part)
void Turret::setQueryIdVirt(char id)
{
   StaticShape::setQueryId(id);   // was ((StaticShape *)this)->... on the stand-in
   char q = queryId;
   sensor.queryCopy = q;
   setTarget(0);
}
