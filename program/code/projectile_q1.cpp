// Reconstruction (partial file q1 of projectile, Starsiege-only): retail 1.000 0x4487dc. See projectile.cpp.
// 152nd we_proj. Uses projectile_q.h (projectile_p.h with projDefs as VectorPtr, header request H-032).
#include "code/projectile_q.h"

// 0x4487dc: the definition with this id (the global list, ids compared at +0); 0 when absent
ProjDef *Projectile::findDef(int id)
{
   for (int i = 0; i < projDefs.size(); ++i)
      if (id == projDefs[i]->id)
         return projDefs[i];
   return 0;
}
