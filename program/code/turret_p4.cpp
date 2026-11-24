// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x4436a8-0x443778: a forwarder to the weapon array, onSimTimerEvent). Names are GUESSES (turret_p.h).
#include "turret_p.h"

// 0x4436a8 (processEvent case 0x44a, GUESS): the weapon array handles the event
bool Turret::onEvent44a(const SimEvent *ev)
{
   return weapons->processEvent(ev);
}

// 0x4436b4 (processEvent case 0x40a)
bool Turret::onSimTimerEvent(const SimEvent *ev)
{
   if (testShapeFlag(2) || !orderFlags.test(8) || orderFlags.test(0x800))
      return true;
   timeNow = ((TurretTimerEv *)ev)->time;
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      timers[0].update(timeNow);
      timers[1].update(timeNow);
      timers[2].update(timeNow);
      timers[3].update(timeNow);
      timers[4].update(timeNow);
      tick();
   }
   else
      clientTick();
   return true;
}
