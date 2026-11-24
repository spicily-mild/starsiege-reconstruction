// Reconstruction (partial file p3 of projectile, Starsiege-only): retail 1.000 0x449338, 0x449468, 0x449478, 0x4495e0. See projectile.cpp and projectile_p.h.
#include "projectile_p.h"

// (arm only) inline compare, see projectile.cpp
static inline bool isPositive(float f)
{
   return f > 0.0f;
}

// 0x449338 (guess: the fuse timers get t seconds more; on the server the first one is set from the definition and checked at once)
void Projectile::addTime(int a, int b, float t)
{
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      f3c0 = t + data->f12c;
      update(&t);
   }
   else
   {
      if (!b3c4)
         f3c0 = t + f3c0;
      if (isArmed())
      {
         if (data->b108 && !b3d4)
            f3d0 = t + f3d0;
         if (!b3cc)
            f3c8 = t + f3c8;
         b408 = true;
         arm();
      }
      else if (data->b136 && data->b137 && b40b)
      {
         startFade();
         forceMask &= ~1;
      }
   }
}

// 0x449468: remembers the manager's current time (guess: the birth time)
void Projectile::markTimeStamp()
{
   timeStamp = manager->getCurrentTime();
}

// 0x449478 (guess: advances the fuse timers to time *t; false = the projectile is gone)
bool Projectile::update(float *t)
{
   if (!b3c4 && *t >= f3c0)
   {
      b3c4 = true;
      if (isArmed() && !arm())
         return false;
   }
   if (data->b108 && !b3d4 && *t >= f3d0)
      b3d4 = true;
   if (!b3cc && *t >= f3c8)
   {
      if (isArmed())
      {
         b3cc = true;
         if (data->b129)
         {
            if (!(b3c4 && !b3cc && (!data->b137 || b40b)))
               armFuse();
         }
      }
   }
   return true;
}

// 0x4495e0 (guess: per-step update; tracks the shooter's transform and velocity, then moves via virtual slot 59)
bool Projectile::advance(float dt)
{
   if (b47d)
   {
      if (data->i11c != 0)
      {
         Point3F d = p464;
         const Point3F &pos = getTransform().p;
         d.x -= pos.x;
         d.y -= pos.y;
         d.z -= pos.z;
         if (m_dot(getLinearVelocity(), d) < -1.0f)
         {
            if (b480 && !vfunc61())
               return false;
         }
         else
            b480 = true;
      }
      if (b3f4)
      {
         SimMovement *s = (SimMovement *)shooter;
         m_mul(p3f8, s->getTransform(), &p464);
         p470 = s->getLinearVelocity();
      }
   }
   if (b47d || data->b136)
   {
      move(dt);
      return true;
   }
   return false;
}
