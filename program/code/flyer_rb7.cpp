// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x438ea4: loadSoundAnimEvents). Names are GUESSES (see flyer_rb.h).
#include "code/flyer_rb.h"
#include "actionCoordinator.h"   // ActionCoordinator::find, cameraState
#include "simAction.h"           // SimActionHandler::push

// 0x438ea4 (vtable slot 66; same code as Tank::loadSoundAnimEvents 0x43080c)
void Flyer::loadSoundAnimEvents()
{
   if (flag2fd)
      return;
   if (!bool(sae))
      sae = SimResource::get(manager)->load("Herc.sae", true);
   if (bool(sae))
   {
      SimManager *m = manager;
      ((SimActionHandler *)m->findObject(1))->push(this, (SimActionMap *)sae);
   }
   if (manager != SimGame::get()->getManager(SimGame::SERVER))   // operand order matters: with the retail order the manager is kept in esi
      ActionCoordinator::find(manager)->cameraState = 0;
}
