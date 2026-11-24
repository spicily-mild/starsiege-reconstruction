// Reconstruction (partial file p8 of projectile, Starsiege-only): retail 1.000 0x44cf60. See projectile.cpp and projectile_p.h.
#include "projectile_p.h"

// (arm only) inline compare, see projectile.cpp
static inline bool isPositive(float f)
{
   return f > 0.0f;
}

// 0x44cf60 (virtual slot 14)
void Projectile::onRemove()
{
   if (shooter)
      clearNotify(shooter);
   if (b1fc)
      stopSound();
   if (b3a8)
      removeFromSet(0xe);
   SimContainer::onRemove();
}
