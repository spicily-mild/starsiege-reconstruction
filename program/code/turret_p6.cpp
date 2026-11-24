// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x4435dc-0x443694: onDeleteNotify, processEvent). Names are GUESSES (turret_p.h);
// the event ids are the retail switch values (script evidence: 0x401 message, 0x40a timer, 0x420 trigger, 0x433 damage, 0x464 issue order).
#include "turret_p.h"

// 0x4435dc (vtable slot 18)
void Turret::onDeleteNotify(SimObject *obj)
{
   StaticShape::onDeleteNotify(obj);   // was ((StaticShape *)this)->... on the stand-in
   if (obj == (SimObject *)weapons)
      weapons = 0;
   if (obj == (SimObject *)target)
      setTarget(0);
}

// 0x443614 (vtable slot 8)
bool Turret::processEvent(const SimEvent *ev)
{
   if (isRemoved())
      return false;
   switch (ev->type)
   {
   case 0x433: return onSimDamageEvent(ev);
   case 0x44a: return onEvent44a(ev);
   case 0x40a: return onSimTimerEvent(ev);
   case 0x401: return onSimMessageEvent(ev);
   case 0x420: return onSimTriggerEvent(ev);
   case 0x419: return onEvent419(ev);
   case 0x464: return onIssueOrderEvent((TurretOrderEv *)ev);
   }
   return StaticShape::processEvent(ev);   // was ((StaticShape *)this)->... on the stand-in
}
