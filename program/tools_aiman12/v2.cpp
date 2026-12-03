// Reconstruction (partial file p46 of the AI pilot maneuver file, Starsiege-only; retail 1.000 0x42a890, 0x6e8 B, ret 8: `first` (dl, stored at
// [ebp-1]) and two stack floats lo, hi; the Snipe step 0x42af78 calls it with 150, 350). Names are GUESSES.
// The body of the Snipe step (maneuver 2), a state machine on man.unkE8 (0, 1, 3):
// 0: dd = distance to the target - goal.unk74. Near (a vehicle definition with unk110 and dd within its primary range + unk74, or dd inside the
//    band the two limits leave): when 0x42a77c is over a constant it turns toward the target and goes to state 3; else it stops and: a
//    definition with unk110 posts once (fl198.unk199) a SimMessageEvent 0x14 to the vehicle (as 0x425f7c); otherwise a line-of-sight query
//    (SimContainer::findLOS, as 0x428668, mask 0x3202, both ends 3 m up) and, when something other than the vehicle or the target blocks, setManeuver(1) (StraightIn).
//    Far: avoid mode 2, goal mode 3, state 1 and on into state 1.
// 1: on `first` stops, posts one LocalNavigationArrivedEvent 0x455 (as 0x42923c) and state 0; else it keeps the distance dd between the limits: below
//    b it aims at b, above a at a, in between it ends the maneuver (unkA4 = 0, state 0); the aim point (target + (vehicle - target) normalised * that
//    distance) goes through the target's inverse transform into tgt.pos80, and avoid mode 2 is set when it was 0.
// 3: on `first` stops and posts the arrived event (as in state 1); else it keeps turning toward the target.
#include "aiManeuver_p.h"
#include "aiManeuverEv_p.h"
#include <m_dist.h>
#include <m_mul.h>
#include <m_trig.h>

void Navigator::sub_42a890(bool first, float lo, float hi)
{
   switch (man.unkE8)
   {
   case 0:
      {
      float dd = m_distf(self.vehicle->getTransform().p, ((SimMovement *)tgt.target)->getTransform().p);
      dd -= goal.unk74;
      if ((self.vehicle->def->unk110 && self.vehicle->getPrimaryRange() + goal.unk74 > dd) || !(hi + goal.unk74 < dd || lo - goal.unk74 > dd))
      {
         if (sub_42a77c() > 0.0522f)
         {
            Point3F d = ((SimMovement *)tgt.target)->getTransform().p;
            d -= self.vehicle->getTransform().p;
            goal.unk68 = -m_atan(d.y, d.x);
            avoid.unkAc = 4;
            avoid.unkA4 = 1;
            man.unkE8 = 3;
         }
         else
         {
            unk00 = 0;
            unk04 = 0;
            avoid.unkA4 = 0;
            if (self.vehicle->def->unk110)
            {
               if (!fl198.unk199)
               {
                  fl198.unk199 = true;
                  SimMessageEvent *ev = new SimMessageEvent;
                  ev->message = 0x14;
                  ev->address.set(self.vehicle);
                  ((SimObject *)self.vehicle->getManager())->postCurrentEvent(ev);
               }
            }
            else
            {
               SimCollisionInfo info;
               SimContainerQuery query;
               query.id = self.vehicle->getId();
               query.type = -1;
               query.mask = 0x3202;
               query.box.fMin = self.vehicle->getTransform().p;
               query.box.fMin.z = 3.0f + query.box.fMin.z;
               query.box.fMax = ((SimMovement *)tgt.target)->getTransform().p;
               query.box.fMax.z = 3.0f + query.box.fMax.z;
               SimContainer *root = 0;
               root = findObject(self.vehicle->getManager(), 7, root);
               if (root->findLOS(query, &info) && info.object != (SimObject *)self.vehicle && info.object != tgt.target)
                  setManeuver(1);
            }
         }
         break;
      }
      avoid.unkA4 = 2;
      avoid.unkAc = 2;
      goal.unk54 = 3;
      man.unkE8 = 1;
      }
   case 1:
      if (first)
      {
         unk00 = 0;
         unk04 = 0;
         avoid.unkA4 = 0;
         avoid.unkAc = 4;
         man.unkE8 = 0;
         int w = st170.unk178;
         LocalNavigationArrivedEvent ev(w);
         self.vehicle->processEvent(&ev);
      }
      else
      {
         float dd = m_distf(self.vehicle->getTransform().p, ((SimMovement *)tgt.target)->getTransform().p);
         dd -= goal.unk74;
         float want;
         if (dd < lo)
            want = lo;
         else if (dd > hi)
            want = hi;
         else
         {
            avoid.unkA4 = 0;
            man.unkE8 = 0;
            break;
         }
         Point3F v = self.vehicle->getTransform().p;
         v -= ((SimMovement *)tgt.target)->getTransform().p;
         v.normalizef();
         v *= want;
         v += ((SimMovement *)tgt.target)->getTransform().p;
         m_mul(v, ((SimMovement *)tgt.target)->getInvTransform(), &tgt.pos80);
         if (avoid.unkA4 == 0)
            avoid.unkA4 = 2;
      }
      break;
   case 3:
      if (first)
      {
         unk00 = 0;
         unk04 = 0;
         avoid.unkA4 = 0;
         avoid.unkAc = 4;
         man.unkE8 = 0;
         int w = st170.unk178;
         LocalNavigationArrivedEvent ev(w);
         self.vehicle->processEvent(&ev);
      }
      else
      {
         Point3F d = ((SimMovement *)tgt.target)->getTransform().p;
         d -= self.vehicle->getTransform().p;
         goal.unk68 = -m_atan(d.y, d.x);
      }
      break;
   }
}
