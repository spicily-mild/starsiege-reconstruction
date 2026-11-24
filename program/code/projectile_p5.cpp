// Reconstruction (partial file p5 of projectile, Starsiege-only): retail 1.000 0x44a630, 0x44a6f0. See projectile.cpp and projectile_p.h.
#include "projectile_p.h"

// (arm only) inline compare, see projectile.cpp
static inline bool isPositive(float f)
{
   return f > 0.0f;
}

// 0x44a630 (guess: sets b414 when within data->f13c of the target, or when the velocity is mostly vertical)
void Projectile::checkNear(Point3F *target)
{
   if (data->f13c > 0.0f)
   {
      Point3F d = p464;
      const Point3F &t = *target;
      d.x -= t.x;
      d.y -= t.y;
      d.z -= t.z;
      if (d.lenf() <= data->f13c)
      {
         b414 = true;
         return;
      }
   }
   if (!data->b138)
   {
      const Point3F &v = getLinearVelocity();
      if ((v.x * v.x + v.y * v.y) * 0.0625f < v.z * v.z)
         b414 = true;
   }
}

// 0x44a6f0
bool Projectile::isShort(Point3F *v)
{
   return m_dot(*v, *v) < 16.0f;
}
