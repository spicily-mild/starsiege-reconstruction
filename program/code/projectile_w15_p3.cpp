// Reconstruction (part 3 of projectile_w15, Starsiege-only): retail 1.000 0x44a8c8 (2356 B), Projectile::tick (the SimMovement-driven
// step of a shot; name from projectile_p.h, GUESS 0.3). The float argument on the stack is never read (the body measures its own dt from the
// manager clock against f3ec). Server side: lifetime end, hit tests, detonation; client side: fade offset, shape thread. Names GUESSES.
// Data: retail 0x44b1e4 (double 1e-4), 0x44b1ec 0.0f, 0x44b1f0 0.8f, 0x44b1f4 1.0f, 0x44b1f8 0.1f (literals inside the function's range).
#include "projectile_w15_p.h"
#include <simEv.h>
#include <ts_shapeInst.h>

extern unsigned projMaskA;   // retail 0x6b9cb0 (as in projectile_ud2.cpp / projectile_q4.cpp)
extern int projExplodeMask;  // retail 0x6b9cb8 (GUESS 0.2: the argument canExplode gets in tick)

struct ProjTargetView { char pad[0x604]; SimObject *owner604; };   // what f42c points at (GUESS 0.2)

static inline bool isPositive(float f) { return f > 0.0f; }   // inline compare as in projectile_p6.cpp

void Projectile::tick(float)
{
   if (b485)
      return;
   float now = manager->getCurrentTime();
   float dt = now - f3ec;
   if (dt < 0.0001)
      return;
   f3ec = now;
   if (SimGame::get()->getManager(SimGame::SERVER) == manager && now >= f3bc)
   {
      if (data->b135)
         detonate(0);
      else
         deleteObject();
      return;
   }
   p3ac.set(0.0f, 0.0f, 0.0f);
   Point3F oldPos = getTransform().p;
   bool moved = false;
   if (data->b129)
   {
      if (!update(&now))
         return;
   }
   if (isArmed() && data->b108)
   {
      if (advance(dt))
         moved = true;
   }
   if (isArmed() && isPositive(data->f5c) && !b3d5 && !b40a)
   {
      if (vfunc58(dt))
         moved = true;
   }
   setTimeSlice(dt);
   if (b428)
   {
      ProjTargetView *t = (ProjTargetView *)f42c;
      if (t && t->owner604 != shooter)
      {
         kill(0, 0);
         setMaskBits(2);
         b428 = false;
         setLinearVelocity(Point3F(lVelocity.x * 0.8f, lVelocity.y * 0.8f, lVelocity.z));
      }
      else if (shooter && !b42a)
      {
         Point3F d = *(Point3F *)((char *)shooter + 0xbc);
         d -= getTransform().p;
         float dist = d.lenf();
         if (!(dist > f430))
         {
            if (SimGame::get()->getManager(SimGame::SERVER) == manager)
            {
               Point3F w = p434;
               w -= getTransform().p;
               w *= 1.0f / w.len();
               float sp = lVelocity.len();
               w *= sp;
               setLinearVelocity(w);
            }
            forceMask &= ~1;
            b42a = true;
         }
      }
   }
   TMat3F newTm;
   updateMovement(&newTm);
   if (SimGame::get()->getManager(SimGame::SERVER) != manager && f3dc > 0.0f)
   {
      float t = f3dc > dt ? dt : f3dc;
      f3dc = f3dc - dt;
      Point3F e = p3e0;
      e *= t;
      newTm.p -= e;
   }
   if (data->b136)
   {
      if (!stepGround(&newTm.p))
         return;
   }
   if (moved)
   {
      Point3F v = lVelocity;
      v += p3ac;
      setLinearVelocity(v);
   }
   if (SimGame::get()->getManager(SimGame::SERVER) != manager)
   {
      if (data->b78 && b481)
         rimg.shape->getThread(0)->AdvanceTime(dt);
      if (data->b7c && isArmed())
         vfunc57();
   }
   Point3F seg = oldPos;
   seg -= newTm.p;
   if (m_dot(seg, seg) > 0.1f || canExplode(projExplodeMask))
   {
      SimCollisionInfo info;
      if (onHit(&oldPos, &newTm.p, &info))
      {
         setPosition(newTm, true);
         detonateInfo(&info, true);
         return;
      }
      if (projMaskA & 2)
      {
         CollisionSurface surf;
         if (terrainHit(&oldPos, &newTm.p, &surf))
         {
            explode(&surf.normal, &surf.position, &data->i4c, 0, 0);
            if (b428 && f42c)
            {
               SimMessageEvent ev;
               ev.message = 0x11;
               f42c->processEvent(&ev);
            }
            return;
         }
      }
   }
   if (SimGame::get()->getManager(SimGame::SERVER) == manager && data->f124 > 0.0f && isArmed() && probeSphere(&newTm.p))
   {
      setPosition(newTm, true);
      detonate(0);
      return;
   }
   setPosition(newTm, true);
}
