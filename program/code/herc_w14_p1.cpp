// Reconstruction (partial file of the Herc sources, Starsiege-only; retail 1.000 0x4a1c24-0x4a27e0: slot 46, the collision handler). Names GUESSES.
// Bounds and evidence (hercw14, 2026-12-05): this is file A' of herc_p2.cpp (getMountPosition 0x4a1bfc ... addForce 0x4a2cf4, see the head of herc_p2.cpp); the function is
// the first after getMountPosition (0x4a1bfc-0x4a1c24, swapped herc_p2a) and ends before setMode 0x4a27e0 (herc_qd.cpp); the six float literals 0x4a27c8-0x4a27e0 are its pool
// (0.001, 1.0, 0.0, 2.0, 5.0, 0.25). The script tables call 0x4a1c24 Herc::initFromDefinition (confidence 45): that is WRONG, it sits in vtable slot 46 (SimMovement::processCollision,
// 0x588920 is the base version, called first) and its argument is the SimMovement::MovementInfo (+0x2c the SimCollisionInfoList, entries of 0x98 B = SimCollisionInfo). GUESS name Herc::processCollision (0.8).
// Tank twin: 0x4316a4 (not written). Entry kinds are bits of the object type: 0x200 (sphere-like: the surface is rebuilt from the two centres), 2 (terrain-like: slope test
// cos(40 deg), push away, damage), 0x1000/0x2000 (vehicle-like: damage 0x4757d4 and push), else 0x200 (vehicle collision event 0x475220).
#include "herc_w14_p.h"
#include <m_mul.h>
#include <m_dot.h>
#include <math.h>

bool Herc::processCollision(MovementInfo *info)
{
   SimCollisionInfoList &list = info->collisionList;
   prevVel = lVelocity;
   for (int i = 0; i < list.size(); i++)
   {
      SimCollisionInfo &ci = list[i];
      if (ci.object->getType().test(0x200))
      {
         CollisionSurface *s = &ci.surfaces[0];
         Point3F mine, theirs;
         m_mul(((W14Image *)info->image)->shape->center, getTransform(), &mine);
         m_mul(((W14Image *)ci.image)->shape->center, ((W14Image *)ci.image)->xf, &theirs);
         s->normal = mine - theirs;
         float d = m_dot(s->normal, s->normal);
         if (d >= 0.001f)
            s->normal *= 1.0f / m_sqrt(d);
         else
            s->normal.set(0, 0, 1);
         s->position = mine;
         ci.surfaces.tWorld.identity();
      }
   }
   if (!SimMovement::processCollision(info))
      return false;
   flag300 = 1;
   contact = false;
   bool haveBest = false;
   Point3F best(0, 0, 0);
   bool damaged = false;
   for (int i = 0; i < list.size(); i++)
   {
      bool hit = false;
      SimCollisionInfo &ci = list[i];
      BitSet32 type = ci.object->getType();
      if (type.test(2))
      {
         contact = true;
         for (int j = 0; j < ci.surfaces.size(); j++)
         {
            CollisionSurface &s = ci.surfaces[j];
            RMat3F rm = ci.surfaces.tWorld;
            Point3F wn;
            m_mul(s.normal, rm, &wn);
            if (wn.z > best.z)
            {
               best = wn;
               haveBest = true;
            }
            if (cos(0.6981317) > wn.z && m_dot(wn, prevVel) < 0.0f && prevVel.z >= 0.0f && prevVel.x != 0.0f && prevVel.y != 0.0f
                && manager->getCurrentTime() - unkCf0 > 2.0f)
            {
               hit = true;
               setMode(2);
               if (isFlagged())
               {
                  Point3F pt;
                  m_mul(s.position, ci.surfaces.tWorld, &pt);
                  Point3F v = getTransform().p;
                  v -= pt;
                  v.z = 0;
                  v.normalizef();
                  v *= 5.0f;
                  lVelocity += v;
               }
            }
            if (!flags714.test(0x400000) && flag21c && !damaged)
            {
               float excess = (lVelocity.z - prevVel.z) - 20.0f;
               if (excess > 0.0f)
               {
                  float dmg = excess * 40.0f;
                  float radius = ((W14ShapeInst *)obj594)->inner->f4 * 0.25f;
                  Point3F pt;
                  m_mul(s.position, ci.surfaces.tWorld, &pt);
                  sub_475dc0(&pt, id, dmg, radius);
               }
               damaged = true;
            }
         }
         flag21c = 1;
      }
      if (type.test(0x3000))
      {
         bool applied = false;
         for (int j = 0; j < ci.surfaces.size(); j++)
         {
            CollisionSurface &s = ci.surfaces[j];
            RMat3F rm = ci.surfaces.tWorld;
            Point3F wn;
            m_mul(s.normal, rm, &wn);
            if (m_dot(wn, prevVel) < 0.0f)
            {
               contact = true;
               if (wn.z > best.z)
               {
                  best = wn;
                  haveBest = true;
               }
               if (cos(0.6981317) > wn.z && prevVel.x != 0.0f && prevVel.y != 0.0f)
               {
                  hit = true;
                  Point3F pt;
                  m_mul(s.position, ci.surfaces.tWorld, &pt);
                  sub_4757d4(ci.object, &pt, !applied);
                  if (isFlagged())
                  {
                     Point3F v = getTransform().p;
                     v -= pt;
                     v.z = 0;
                     v.normalizef();
                     v *= 5.0f;
                     lVelocity += v;
                  }
                  applied = true;
               }
            }
         }
      }
      else if (type.test(0x200))
      {
         hit = true;
         sub_475220(ci.object, &prevVel);
      }
      if (hit)
         nav->sub_42a1e0(ci.object);
   }
   if (haveBest)
      unkD04 = best;
   if (contact)
      unkCf4 = manager->getCurrentTime();
   flag300 = 0;
   return true;
}
