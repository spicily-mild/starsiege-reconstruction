// Reconstruction (partial file p2 of projectile, Starsiege-only): retail 1.000 0x448ce8, 0x448d3c, 0x448d60. See projectile.cpp and projectile_p.h.
#include "projectile_p.h"

// (arm only) inline compare, see projectile.cpp
static inline bool isPositive(float f)
{
   return f > 0.0f;
}

// 0x448ce8: stores the aim vector; b47c = the vector is longer than a constant (guess: not a null aim)
void Projectile::setAim(Point3F *p)
{
   aim = *p;
   b47c = m_dot(aim, aim) > 1.0f;
}

// 0x448d3c
void Projectile::setImpact(int t)
{
   b428 = true;
   b429 = true;
   f42c = t;
   f430 = 0;
   b42a = false;
}

// 0x448d60 (guess: sets the linear velocity; for a gliding projectile (data->b79, not b7a) the speed is kept in the horizontal plane's
// proportion: the vector is scaled by |v| / |v.xy|)
void Projectile::setVelocity(Point3F *v)
{
   b47f = true;
   if (!b428 && data->b79 && !data->b7a)
   {
      Point2F h(v->x, v->y);
      float l2 = h.len();
      float l3 = v->len();
      Point3F s = *v;
      float k = l3 / l2;
      s.x = k * s.x;
      s.y = k * s.y;
      s.z = k * s.z;
      setLinearVelocity(s);
   }
   else
      setLinearVelocity(*v);
}
