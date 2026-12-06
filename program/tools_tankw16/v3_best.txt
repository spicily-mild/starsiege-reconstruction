// Reconstruction (Starsiege-only; retail 1.000 0x4316a4-0x432310, 3204 B): the collision body that slot 46 (thunk 0x42df24) of Tank forwards to; the
// Tank twin of Herc::processCollision 0x4a1c24 (herc_w14_p1.cpp). Name GUESS W7Tank::sub_4316a4 (0.3, declared in tank_w7_p.h).
// Bounds (tankw16): after helperSet_4315b0 (0x4315b0-0x4316a4, swapped) and before the float pool 0x432310-0x432328 (1/1000, 1.0, 0.0, cos-test time 0.25?
// literals of this function, 6 floats at the end of the part) and setMode 0x432328 (slot 55). One function: the part is 0x4316a4-0x432328 if the pool
// is its own literals, else 0x4316a4-0x432310.
// Steps: remember the velocity (prevVel +0x304) and the step time (+0xce0); rebuild the surface of every entry whose object is of type 0x200 from the two
// centres; base SimMovement::processCollision (0x588920); per entry: terrain-like (2: slope test cos(40 deg), push away, fall damage), vehicle-like
// (0x3000: damage 0x4757d4 and push), else 0x200 (collision event 0x475220); tell the navigator (0x42a1e0); finally the contact time (+0xcd4) and
// sub_432e54 on the target position. Unlike the Herc twin the damage test sits inside the "higher normal than the best" test, and there is no best vector.
#include "tank_w16_p.h"
#include <math.h>

bool W7Tank::sub_4316a4(SimMovement::MovementInfo *info)
{
   unkCe0 = manager->getCurrentTime();
   SimCollisionInfoList &list = info->collisionList;
   w16v(this)->prevVel = lVelocity;
   for (int i = 0; i < list.size(); i++)
   {
      if (list[i].object->getType().mask() & 0x200)
      {
         CollisionSurface *s = &list[i].surfaces[0];
         Point3F mine, theirs;
         m_mul(((W16Image *)info->image)->shape->center, getTransform(), &mine);
         m_mul(((W16Image *)list[i].image)->shape->center, ((W16Image *)list[i].image)->xf, &theirs);
         s->normal = mine - theirs;
         float d = m_dot(s->normal, s->normal);
         if (d >= 0.001f)
            s->normal *= 1.0f / m_sqrt(d);
         else
            s->normal.set(0, 0, 1);
         s->position = mine;
         list[i].surfaces.tWorld.identity();
      }
   }
   if (!SimMovement::processCollision(info))
      return false;
   w16v(this)->flag300 = 1;
   contact = false;
   float best = 0.0f;
   bool damaged = false;
   for (int i = 0; i < list.size(); i++)
   {
      bool hit = false;
      SimCollisionInfo &ci = list[i];
      unsigned type = ci.object->getType().mask();
      if ((type & 2) != 0)
      {
         contact = true;
         for (int j = 0; j < ci.surfaces.size(); j++)
         {
            CollisionSurface &s = ci.surfaces[j];
            RMat3F rm = ci.surfaces.tWorld;
            Point3F wn;
            m_mul(s.normal, rm, &wn);
            if (best < wn.z)
            {
               best = wn.z;
               if (cos(0.6981317) > wn.z && w16v(this)->prevVel.z >= 0.0f && m_dot(wn, w16v(this)->prevVel) < 0.0f
                   && w16v(this)->prevVel.x != 0.0f && w16v(this)->prevVel.y != 0.0f
                   && manager->getCurrentTime() - unkCd8 > 0.25f)
               {
                  setMode(2);
                  hit = true;
                  if (isFlagged())
                  {
                     Point3F pt;
                     m_mul(s.position, ci.surfaces.tWorld, &pt);
                     Point3F v;
                     v.x = getTransform().p.x - pt.x;
                     v.y = getTransform().p.y - pt.y;
                     v.z = 0;
                     v.normalizef();
                     v *= 5.0f;
                     lVelocity += v;
                  }
               }
               if (!flags714.test(0x400000) && w16v(this)->flag21c && !damaged)
               {
                  float excess = (lVelocity.z - w16v(this)->prevVel.z) - 20.0f;
                  if (excess > 0.0f)
                  {
                     Point3F pt;
                     m_mul(s.position, ci.surfaces.tWorld, &pt);
                     w16_sub_475dc0(this, &pt, id, excess * 30.0f, ((W16ShapeInst *)obj594)->inner->f4);
                  }
                  damaged = true;
               }
            }
         }
         w16v(this)->flag21c = 1;
      }
      if ((type & 0x3000) != 0)
      {
         bool applied = false;
         for (int j = 0; j < ci.surfaces.size(); j++)
         {
            CollisionSurface &s = ci.surfaces[j];
            RMat3F tm = ci.surfaces.tWorld;
            Point3F wn;
            m_mul(s.normal, tm, &wn);
            if (m_dot(wn, w16v(this)->prevVel) < 0.0f)
            {
               contact = true;
               if (best < wn.z)
               {
                  hit = true;
                  Point3F pt;
                  m_mul(s.position, ci.surfaces.tWorld, &pt);
                  if (m_dot(pt, wn) - m_dot(getTransform().p, wn) < 0.25f)
                     best = wn.z;
               }
               if (cos(0.6981317) > wn.z && w16v(this)->prevVel.x != 0.0f && w16v(this)->prevVel.y != 0.0f)
               {
                  Point3F pt;
                  m_mul(s.position, ci.surfaces.tWorld, &pt);
                  w16_sub_4757d4(this, ci.object, &pt, !applied);
                  if (isFlagged())
                  {
                     Point3F v;
                     v.x = getTransform().p.x - pt.x;
                     v.y = getTransform().p.y - pt.y;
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
      else if ((type & 0x200) != 0)
         w16_sub_475220(this, ci.object, &w16v(this)->prevVel);
      if (hit)
         w16_sub_42a1e0(nav, ci.object);
   }
   if (contact)
      padCd4 = manager->getCurrentTime();
   w16v(this)->flag300 = 0;
   sub_432e54(&info->target->p, 0);
   return true;
}
