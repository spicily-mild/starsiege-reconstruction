// Reconstruction (partial file q1 of projectile, Starsiege-only): retail 1.000 0x4487dc. See projectile.cpp.
// 152nd we_proj; 154th (R40/R40b): projectile_p.h now has projDefs as VectorPtr (H-032), so projectile_q.h is gone.
#include "projectile_p.h"

// 0x4487dc: the definition with this id (the global list, ids compared at +0); 0 when absent.
// 154th R40b (tried and parked): the swapped callers use two names for this one function: Projectile::findDef (DatPlugin_p1b, flyer_p1a/p4b,
// herc_p1/p2/p2g/p2h) and the free stand-in sub_4487dc(int) (sources.py sub_4487dc: vehicle_p.h:285, esDamage.h:25, esBeamRenderImage_p1/p9,
// shieldState_p5, esDamage_p2, vehicle_p1/x3). Defining either leaves the other unresolved in the relink (check of 154th: `Unresolved external
// Projectile::findDef(int)` from DatPlugin_p1b). Swap this file once the sub_4487dc callers call Projectile::findDef (GUESS 0.3 name).
ProjDef *Projectile::findDef(int id)
{
   for (int i = 0; i < projDefs.size(); ++i)
      if (id == projDefs[i]->id)
         return projDefs[i];
   return 0;
}
