// Reconstruction (partial file p31 of the AI pilot maneuver file, Starsiege-only; retail 1.000 0x425f7c, 0x144 B). Names are GUESSES.
// setManeuver: stores the maneuver (0 when no target); a vehicle definition with unk110 forces maneuver 2 (Snipe) and, once (+0x198),
// when the target is farther than the vehicle's primary range posts a SimMessageEvent 0x13 to the vehicle (retail inline constructor:
// vtables 0x6b51bc, 0x6b51e0, 0x6b5544; the call is SimObject::postCurrentEvent, slot 0x54, on the vehicle's manager). Form as esBeamRenderImage_p18.cpp.
#include "aiManeuver_p.h"
#include <m_dist.h>

void Navigator::setManeuver(int m)
{
   if (tgt.target == 0)
   {
      man.maneuver = 0;
      return;
   }
   man.maneuver = m;
   man.unkE8 = 0;
   if (man.maneuver == 7)
      goal.unk74 = 5.0f;
   if (self.vehicle->def->unk110)
   {
      man.maneuver = 2;
      if (!fl198.unk198)
      {
         if (self.vehicle->getPrimaryRange() < m_distf(self.vehicle->getTransform().p, ((SimMovement *)tgt.target)->getTransform().p))
         {
            fl198.unk198 = true;
            SimMessageEvent *ev = new SimMessageEvent;
            ev->message = 0x13;
            ev->address.set(self.vehicle);
            ((SimObject *)self.vehicle->getManager())->postCurrentEvent(ev);
         }
      }
   }
}
