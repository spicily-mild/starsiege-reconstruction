// Reconstruction (part d of the Vehicle file B, Starsiege-only; retail 1.000 0x47e744-0x47e7a8: the visibility flag; all names are GUESSES, see vehicle_p.h).
#include "vehicle_p.h"
#include "simCollision.h"
#include "simContainer.h"

// 0x47e744 (GUESS name Vehicle::aiUpdateVisible): flags5d8 bit 0x80 = the target is in line of sight
void Vehicle::aiUpdateVisible()
{
   Point3F q;
   Point3F p;
   sub_4bd0d0(unk604, &p);
   q = p;
   bool vis = canSee(&q, unk604->getId());
   flags5d8.set(0x80, vis);
}
