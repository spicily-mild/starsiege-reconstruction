// Reconstruction (partial file p11 of projectile, Starsiege-only): retail 1.000 0x4497ec, 0x449968. See projectile.cpp and projectile_p.h.
#include "projectile_p.h"

// (arm only) inline compare, see projectile.cpp
static inline bool isPositive(float f)
{
   return f > 0.0f;
}

// 0x4497ec (guess: ground contact; p[2] is a height that is raised to the terrain when the projectile reaches it)
bool Projectile::stepGround(float *p)
{
   f418 = probeTerrain(&p41c);
   if (p[2] < f418 + 0.5f && !b40b && data->b137 && !canExplode(2))
   {
      b40b = true;
      startFade();
      forceMask &= ~1;
      if (isArmed() && !arm())
         return false;
      Point3F zero;
      zero.x = 0;
      zero.y = 0;
      zero.z = 0;
      setLinearVelocity(zero);
      p[2] = f418 + f410;
   }
   if (b40c && !b414 && isArmed())
      checkNear((Point3F *)p);
   return true;
}

// 0x449968: the shooter was deleted
void Projectile::onDeleteNotify(SimObject *obj)
{
   if (obj == shooter)
   {
      shooter = 0;
      b47d = false;
      setMaskBits(1);
   }
}
