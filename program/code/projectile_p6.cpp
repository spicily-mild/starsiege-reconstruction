// Reconstruction (partial file p6 of projectile, Starsiege-only): retail 1.000 0x44ba74, 0x44bb58, 0x44bb70. See projectile.cpp and projectile_p.h.
#include "projectile_p.h"

// (arm only) inline compare, see projectile.cpp
static inline bool isPositive(float f)
{
   return f > 0.0f;
}

// 0x44ba74: reflects the linear velocity about the normal and damps it to a quarter
void Projectile::bounce(Point3F *n, Point3F *)
{
   Point3F v = getLinearVelocity();
   Point3F nn = *n;
   float k = m_dot(*n, v) * 2.0f;
   nn.x = k * nn.x;
   nn.y = k * nn.y;
   nn.z = k * nn.z;
   v.x -= nn.x;
   v.y -= nn.y;
   v.z -= nn.z;
   v.x = 0.25f * v.x;
   v.y = 0.25f * v.y;
   v.z = 0.25f * v.z;
   setLinearVelocity(v);
   b409 = true;
}

// 0x44bb58: leaves the set with id 12 (guess) and flags the object (b483)
void Projectile::leaveSet()
{
   removeFromSet(0xc);
   b483 = true;
}

// 0x44bb70 (guess: the projectile ends here; spawns the explosion through virtual slot 60, then on the server damages the area and
// schedules the removal, on a client just leaves the set)
void Projectile::explode(Point3F *dir, Point3F *pos, void *def, int a4, char arg)
{
   if (!b484)
   {
      b484 = true;
      spawnExplosion(dir, pos, a4, def, arg);
      if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      {
         if (data->f140 > 0.0f)
            applyDamage(pos);
         scheduleRemoval();
      }
      else
         leaveSet();
      if (b1fc)
         stopSound();
   }
}
