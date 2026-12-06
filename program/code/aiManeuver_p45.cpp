// Reconstruction (partial file p45 of the AI pilot maneuver file, Starsiege-only; retail 1.000 0x42cb64, 0x4f4 B). Names are GUESSES.
// The step of maneuver 6 (Circle; jump table of 0x42a728), a state machine on man.unkE8.
// 0: avoid mode 1/2, goal mode 3, state 1; radius unkF4 = distance to the target, step unkF8 = 50 / radius; falls into 1.
// 1: the vehicle's position in the target's frame (m_mul with the target's inverse transform, the +0xc8 TMat3F: SimMovement::getInvTransform)
//    gives the bearing; when it is more than 4 degrees from tgt.unk8c (+ the target's +0xc88 float when tgt.unk9e) the bearing advances by
//    unkF8 in the shorter direction and the circle point (radius unkF4) is stored at tgt.pos80; else it turns toward the target and goes to state 2.
// 2: on `first` stops (0x4294b8(5)), posts one LocalNavigationArrivedEvent 0x455, stores the vehicle's local position and goes to state 3;
//    else it keeps turning toward the target.  3: on `first` turns toward the target, avoid mode 1/4 and back to state 2.
#include "aiManeuver_p.h"
#include "aiManeuverEv_p.h"
#include <math.h>
#include <m_dist.h>
#include <m_mul.h>
#include <m_trig.h>

void Navigator::sub_42cb64(bool first)
{
   switch (man.unkE8)
   {
   case 0:
      avoid.unkA4 = 1;
      avoid.unkAc = 2;
      goal.unk54 = 3;
      man.unkE8 = 1;
      man.unkF4 = m_distf(((SimMovement *)tgt.target)->getTransform().p, self.vehicle->getTransform().p);
      man.unkF8 = 50.0f / man.unkF4;
   case 1:
      {
      Point3F rel;
      m_mul(self.vehicle->getTransform().p, ((SimMovement *)tgt.target)->getInvTransform(), &rel);
      float ang = (rel.x == 0.0f && rel.y == 0.0f) ? 0.0f : m_atan(rel.x, rel.y);
      float e = tgt.unk8c - ang;
      if (tgt.unk9e)
         e = *(float *)((char *)tgt.target + 0xc88) + e;
      if (e < -M_PI)
         e = 6.2831855f + e;
      else if (e > M_PI)
         e -= 6.2831855f;
      if ((e > 0.0f ? e : -e) > 0.06981317f)
      {
         ang += e > 0.0f ? man.unkF8 : -man.unkF8;
         tgt.pos80.set(m_cos(ang) * man.unkF4, m_sin(ang) * man.unkF4, 0.0f);   // 2026-12-06: cos first (target_sweep.py: retail calls _cos, then _sin)
      }
      else
      {
         Point3F d = ((SimMovement *)tgt.target)->getTransform().p;
         d -= self.vehicle->getTransform().p;
         goal.unk68 = -m_atan(d.y, d.x);
         avoid.unkA4 = 1;
         avoid.unkAc = 4;
         man.unkE8 = 2;
      }
      }
      break;
   case 2:
      if (first)
      {
         unk00 = 0;
         unk04 = 0;
         sub_4294b8(5, false);
         LocalNavigationArrivedEvent ev(st170.unk178);
         self.vehicle->processEvent(&ev);
         m_mul(self.vehicle->getTransform().p, ((SimMovement *)tgt.target)->getInvTransform(), &tgt.pos80);
         avoid.unkAc = 2;
         man.unkE8 = 3;
      }
      else
      {
         Point3F d = ((SimMovement *)tgt.target)->getTransform().p;
         d -= self.vehicle->getTransform().p;
         goal.unk68 = -m_atan(d.y, d.x);
      }
      break;
   case 3:
      if (first)
      {
         Point3F d = ((SimMovement *)tgt.target)->getTransform().p;
         d -= self.vehicle->getTransform().p;
         goal.unk68 = -m_atan(d.y, d.x);
         avoid.unkA4 = 1;
         avoid.unkAc = 4;
         man.unkE8 = 2;
      }
      break;
   }
}
