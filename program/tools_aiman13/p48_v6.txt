// Reconstruction (partial file p48 of the AI pilot maneuver file, Starsiege-only; retail 1.000 0x42b700, 0xd78 B). Names are GUESSES.
// The step of maneuver 5 (Flank; jump table of 0x42a728), a state machine on man.unkE8; clears fl194.unk195 on every call.
// 0: unless sub_42a574 (is the target ahead?) says yes (then it falls into state 1), picks the flank point of tgt.pos80: the distance to the
//    target clamped to 10..100 along the target's side axis, whichever of the two points (left, right) is farther from the vehicle's position in
//    the target's frame (with tgt.unk9e the two points are rotated by the target's +0xc88 float, and unkF0 records the side 0/1); mode 1/2,
//    goal mode 3, state 1.
// 1: on `first` or when sub_42a574 says yes: mode 1/2, state 2, pos80 = the distance (10..100) along the bearing tgt.unk8c (+ the target's
//    +0xc88 float when tgt.unk9e); else with tgt.unk9e the side of unkF0 keeps pos80 at that distance and the goal point is pos80 in the
//    target's frame (m_mul with the target's transform).
// 2: on `first` turns toward the target (unk68 = -atan2), mode 1/4, state 3; else with tgt.unk9e like state 1's update from the bearing.
// 3: on `first` stops (unk00 = unk04 = 0, 0x4294b8(5)), posts one LocalNavigationArrivedEvent 0x455, mode 2, state 4; else keeps turning.
// 4: on `first` turns toward the target, mode 1/4, back to state 3.
#include "aiManeuver_p.h"
#include "aiManeuverEv_p.h"
#include <math.h>
#include <m_dist.h>
#include <m_mul.h>
#include <m_trig.h>

static inline float clampDist(float v) { return v > 100.0f ? 100.0f : (v < 10.0f ? 10.0f : v); }   // GUESS (m_clamp-like inline, 10..100)
static inline Point3F &sub3(Point3F a, const Point3F &b) { return a -= b; }   // GUESS shape: the by-value operand first (retail loads the minuend's pointer first), then the reference

void Navigator::sub_42b700(bool first)
{
   Point3F rel;
   fl194.unk195 = false;
   switch (man.unkE8)
   {
   case 0:
      if (!sub_42a574())
      {
         float dist = clampDist(m_distf(self.vehicle->getTransform().p, ((SimMovement *)tgt.target)->getTransform().p));
         if (tgt.unk9e)
         {
            m_mul(self.vehicle->getTransform().p, ((SimMovement *)tgt.target)->getInvTransform(), &rel);
            float ang = *(float *)((char *)tgt.target + 0xc88);
            float sx = m_sin(ang) * dist;
            float sy = m_cos(ang) * dist;
            Point3F a(-sx, -sy, 0.0f);
            Point3F b(sx, sy, 0.0f);
            if (m_distf(a, rel) < m_distf(b, rel))
            {
               tgt.pos80 = a;
               man.unkF0 = 0;
            }
            else
            {
               tgt.pos80 = b;
               man.unkF0 = 1;
            }
         }
         else
         {
            Point3F a(-dist, 0.0f, 0.0f);
            Point3F b(dist, 0.0f, 0.0f);
            m_mul(self.vehicle->getTransform().p, ((SimMovement *)tgt.target)->getInvTransform(), &rel);
            tgt.pos80 = *(m_distf(a, rel) < m_distf(b, rel) ? &a : &b);
         }
         avoid.unkA4 = 1;
         avoid.unkAc = 2;
         goal.unk54 = 3;
         man.unkE8 = 1;
         break;
      }
   case 1:
      if (first || sub_42a574())
      {
         avoid.unkA4 = 1;
         avoid.unkAc = 2;
         man.unkE8 = 2;
         float ang = tgt.unk8c;
         if (tgt.unk9e)
            ang = *(float *)((char *)tgt.target + 0xc88) + ang;
         float dist = clampDist(m_distf(self.vehicle->getTransform().p, ((SimMovement *)tgt.target)->getTransform().p));
         tgt.pos80.set(m_sin(ang) * dist, m_cos(ang) * dist, 0.0f);
      }
      else if (tgt.unk9e)
      {
         float dist = clampDist(m_distf(self.vehicle->getTransform().p, ((SimMovement *)tgt.target)->getTransform().p));
         float ang = *(float *)((char *)tgt.target + 0xc88);
         if (man.unkF0 == 0)
            tgt.pos80.set(m_sin(ang) * -dist, m_cos(ang) * -dist, 0.0f);
         else
            tgt.pos80.set(m_sin(ang) * dist, m_cos(ang) * dist, 0.0f);
         m_mul(tgt.pos80, ((SimMovement *)tgt.target)->getTransform(), &goal.pos44);
      }
      break;
   case 2:
      if (first)
      {
         Point3F d = ((SimMovement *)tgt.target)->getTransform().p;
         d -= self.vehicle->getTransform().p;
         goal.unk68 = -m_atan(d.y, d.x);
         avoid.unkA4 = 1;
         avoid.unkAc = 4;
         man.unkE8 = 3;
      }
      else if (tgt.unk9e)
      {
         float ang = tgt.unk8c;
         ang = *(float *)((char *)tgt.target + 0xc88) + ang;
         float dist = clampDist(m_distf(self.vehicle->getTransform().p, ((SimMovement *)tgt.target)->getTransform().p));
         tgt.pos80.set(m_sin(ang) * dist, m_cos(ang) * dist, 0.0f);
         m_mul(tgt.pos80, ((SimMovement *)tgt.target)->getTransform(), &goal.pos44);
      }
      break;
   case 3:
      if (first)
      {
         unk00 = 0;
         unk04 = 0;
         sub_4294b8(5, false);
         LocalNavigationArrivedEvent ev(st170.unk178);
         self.vehicle->processEvent(&ev);
         avoid.unkAc = 2;
         man.unkE8 = 4;
      }
      else
      {
         Point3F d = ((SimMovement *)tgt.target)->getTransform().p;
         d -= self.vehicle->getTransform().p;
         goal.unk68 = -m_atan(d.y, d.x);
      }
      break;
   case 4:
      if (first)
      {
         Point3F d = ((SimMovement *)tgt.target)->getTransform().p;
         d -= self.vehicle->getTransform().p;
         goal.unk68 = -m_atan(d.y, d.x);
         avoid.unkA4 = 1;
         avoid.unkAc = 4;
         man.unkE8 = 3;
      }
      break;
   }
}
