// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x443a24-0x443a4c: onSimTriggerEvent). Names are GUESSES (turret_p.h).
#include "turret_p.h"

// 0x443a24 (processEvent case 0x420): leaves the event to StaticShape
bool Turret::onSimTriggerEvent(const SimEvent *ev)
{
   return StaticShape::processEvent(ev);   // was ((StaticShape *)this)->... on the stand-in
}

