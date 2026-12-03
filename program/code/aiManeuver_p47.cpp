// Reconstruction (partial file p47 of the AI pilot maneuver file, Starsiege-only; retail 1.000 0x42c480, 0x6e4 B). Names are GUESSES.
// The step of maneuver 4 (Strafe; jump table of 0x42a728), a state machine on man.unkE8.
// 0: picks a speed factor unkFc (self.f18 / f1c / f20 by a random 0..2, always f20 when the vehicle is more than 330 from the target), the
//    planar offset of the vehicle from the target turned a quarter circle to a random side (unkF0 = 0 or 1) into tgt.pos80, rescaled by a random
//    10..70 and pushed 100 m further along the unit offset; the goal point is the target's position + pos80; mode 1/2, goal mode 3, state 1;
//    scales the speed self.f24 by unkFc and stores the time.
// 1: on `first` posts one LocalNavigationArrivedEvent 0x455 and goes back to state 0; else the goal point follows the target + pos80;
//    when 3 s have passed and the target's velocity points along ours and is above 15 it restarts (state 0, step(false)); and while the
//    angle between our forward row and the direction to the target is under 59 degrees (1.0297443 rad) and the goal's unk64 is at most 330 the speed is scaled again.
#include "aiManeuver_p.h"
#include "aiManeuverEv_p.h"
#include <m_dot.h>
#include <m_random.h>
#include <m_trig.h>

extern Random aiRandom;   // retail 0x71e078 (as p14)

static inline Point2F xy(const Point3F &p) { return Point2F(p.x, p.y); }
static inline Point2F &sub2(const Point2F &b, Point2F a) { return a -= b; }

void Navigator::sub_42c480(bool first)
{
   switch (man.unkE8)
   {
   case 0:
      {
      Point2F a = xy(self.vehicle->getTransform().p);
      Point2F b = xy(((SimMovement *)tgt.target)->getTransform().p);
      int k = sub2(a, b).len() > 330.0f ? 2 : aiRandom.getInt(2);
      switch (k)
      {
      case 0: man.unkFc = self.f18; break;
      case 1: man.unkFc = self.f1c; break;
      case 2: man.unkFc = self.f20; break;
      }
      Point3F o = self.vehicle->getTransform().p;
      o -= ((SimMovement *)tgt.target)->getTransform().p;
      if (aiRandom.getInt(2) == 0)
      {
         tgt.pos80.set(-o.y, o.x, 0.0f);
         man.unkF0 = 0;
      }
      else
      {
         tgt.pos80.set(o.y, -o.x, 0.0f);
         man.unkF0 = 1;
      }
      tgt.pos80.normalizef();
      tgt.pos80 *= aiRandom.getFloat(1.0f) * 60.0f + 10.0f;
      Point3F t = tgt.pos80;
      t -= o;
      t.normalizef();
      t *= 100.0f;
      tgt.pos80 += t;
      goal.pos44 = ((SimMovement *)tgt.target)->getTransform().p + tgt.pos80;
      avoid.unkA4 = 1;
      avoid.unkAc = 2;
      goal.unk54 = 3;
      man.unkE8 = 1;
      self.f24 = man.unkFc * self.f24;
      man.unkEc = self.vehicle->getManager()->getCurrentTime();
      }
      break;
   case 1:
      if (first)
      {
         LocalNavigationArrivedEvent ev(st170.unk178);
         self.vehicle->processEvent(&ev);
         man.unkE8 = 0;
      }
      else
      {
         goal.pos44 = ((SimMovement *)tgt.target)->getTransform().p + tgt.pos80;
         sub_4267e8();
         if (self.vehicle->getManager()->getCurrentTime() - man.unkEc > 3.0f)
         {
            float dp = m_dot(((SimMovement *)tgt.target)->getLinearVelocity(), self.vehicle->getLinearVelocity());
            float sp = ((SimMovement *)tgt.target)->getLinearVelocity().lenf();
            if (dp > 0.0f && sp > 15.0f)
            {
               man.unkE8 = 0;
               sub_42c480(false);
            }
         }
         Point3F r;
         self.vehicle->getTransform().getRow(1, &r);
         Point3F w = ((SimMovement *)tgt.target)->getTransform().p;
         w -= self.vehicle->getTransform().p;
         w.normalizef();
         float c = m_dot(r, w);
         c = c >= 1.0f ? 1.0f : (c <= -1.0f ? -1.0f : c);
         if (m_acos(c) < 1.0297443f && goal.unk64 <= 330.0f)
            self.f24 = man.unkFc * self.f24;
      }
      break;
   }
}
