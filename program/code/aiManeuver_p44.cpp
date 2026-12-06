// Reconstruction (partial file p44 of the AI pilot maneuver file, Starsiege-only; retail 1.000 0x42af98, 0x4b4 B). Names are GUESSES.
// The step of maneuver 1 (StraightIn; jump table of 0x42a728), a state machine on man.unkE8; sets fl194.unk195 on every call.
// 0: picks a point 85 m from the target at bearing tgt.unk8c (plus the target's +0xc88 float when tgt.unk9e), mode 1/2, goes to state 1 and
//    on to state 2 at once when the point is within goal.unk74 of the vehicle; 1: waits (on `first` it falls into state 2; else it advances the
//    bearing by the target's +0xc88 float and recomputes the offset); 2: turns toward the target (unk68 = -atan2) and, when the heading error
//    is within one degree, stops (unk00 = unk04 = 0, 0x4294b8(5)), state 4; otherwise mode 4 and state 3; 3: keeps turning, or on `first` stops
//    and posts one LocalNavigationArrivedEvent 0x455 (the form of 0x42923c), state 4; 4: back to state 1 once +0xa4 is neither 0 nor 5.
#include "aiManeuver_p.h"
#include "aiManeuverEv_p.h"
#include <math.h>
#include <m_dist.h>
#include <m_mul.h>
#include <m_trig.h>

void Navigator::sub_42af98(bool first)
{
   fl194.unk195 = true;
   switch (man.unkE8)
   {
   case 0:
      {
      goal.unk74 = 20.0f;
      avoid.unkA4 = 1;
      avoid.unkAc = 2;
      man.unkE8 = 1;
      float a = tgt.unk8c;
      if (tgt.unk9e)
         a = *(float *)((char *)tgt.target + 0xc88) + a;
      tgt.pos80.set(m_cos(a) * 85.0f, m_sin(a) * 85.0f, 0.0f);   // 2026-12-06: cos first (target_sweep.py: retail calls 0x6ad8b0 _cos, then 0x6ae0a4 _sin; the draft had them swapped, hidden by the masked call targets)
      Point3F w;
      m_mul(tgt.pos80, ((SimMovement *)tgt.target)->getTransform(), &w);
      if (m_distf(w, self.vehicle->getTransform().p) <= goal.unk74)
      {
         man.unkE8 = 2;
         sub_42af98(false);
      }
      }
      break;
   case 1:
      if (!first)
      {
         if (tgt.unk9e)
         {
            float a = tgt.unk8c = *(float *)((char *)tgt.target + 0xc88) + tgt.unk8c;
            tgt.pos80.set(m_cos(a) * 85.0f, m_sin(a) * 85.0f, 0.0f);   // 2026-12-06: cos first (target_sweep.py: retail calls 0x6ad8b0 _cos, then 0x6ae0a4 _sin; the draft had them swapped, hidden by the masked call targets)
         }
         return;
      }
   case 2:
      {
      Point3F d = ((SimMovement *)tgt.target)->getTransform().p;
      d -= self.vehicle->getTransform().p;
      goal.unk68 = -m_atan(d.y, d.x);
      float h = tmatHeading((TMat3F *)&self.vehicle->getTransform());
      float e = h - goal.unk68;
      if (e < -M_PI)
         e = 6.2831855f + e;
      else if (e > M_PI)
         e -= 6.2831855f;
      if ((e > 0.0f ? e : -e) <= 0.017453292f)
      {
         unk00 = 0;
         unk04 = 0;
         sub_4294b8(5, false);
         man.unkE8 = 4;
         avoid.unkAc = 2;
      }
      else
      {
         avoid.unkA4 = 1;
         avoid.unkAc = 4;
         man.unkE8 = 3;
      }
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
         man.unkE8 = 4;
         avoid.unkAc = 2;
      }
      else
      {
         Point3F d = ((SimMovement *)tgt.target)->getTransform().p;
         d -= self.vehicle->getTransform().p;
         goal.unk68 = -m_atan(d.y, d.x);
      }
      break;
   case 4:
      if (avoid.unkA4 != 0 && avoid.unkA4 != 5)
         man.unkE8 = 1;
      break;
   }
}
