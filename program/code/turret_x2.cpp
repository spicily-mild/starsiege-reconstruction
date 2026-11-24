// Reconstruction (Turret, Starsiege-only; retail 1.000 0x443b38-0x443b78: showNotice). NOT exact, not in the swaps: retail reads [this+0x44] twice (no CSE across the if) where we keep it in esi; permuter run, no variant found (-S 90%). Names are GUESSES (turret_p.h).
#include "turret_p.h"

// 0x443b38 (GUESS): on a client, object 0x15 of the manager is told a notice (the constant 0x706db), once; then the flag is set
void Turret::showNotice()
{
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
   }
   else
   {
      ClientObject15 *o15 = (ClientObject15 *) manager->findObject(0x15);
      if (o15)
         o15->fn5af408(0x706db);
   }
   noticeShown = true;
}
