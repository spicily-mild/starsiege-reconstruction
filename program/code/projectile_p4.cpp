// Reconstruction (partial file p4 of projectile, Starsiege-only): retail 1.000 0x44a4e8, 0x44a5b4. See projectile.cpp and projectile_p.h.
#include "projectile_p.h"

// (arm only) inline compare, see projectile.cpp
static inline bool isPositive(float f)
{
   return f > 0.0f;
}

// 0x44a4e8 (guess: the fuse is armed; false = nothing more to do now)
bool Projectile::arm()
{
   if (data->b134)
   {
      if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         detonate(0);
      return false;
   }
   if (!b408)
   {
      float now = manager->getCurrentTime();
      f3d0 = now + data->f118;
      f3c8 = now + data->f130;
      b408 = true;
   }
   if (isPositive(data->f5c))
      forceMask &= ~1;
   if (data->b136 && !b40c)
      startFade();
   return true;
}

// 0x44a5b4
void Projectile::armFuse()
{
   if (data->b79)
      forceMask |= 1;
   b40c = false;
}
