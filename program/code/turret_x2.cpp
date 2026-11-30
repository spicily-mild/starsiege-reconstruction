// Reconstruction (Turret, Starsiege-only; retail 1.000 0x443b38-0x443b78: showNotice). SAME-SHAPE 2026-11-30 (125th; Sfx::Manager::Play inline + `manager != ...` order; before: 90% -S, retail reads [this+0x44] twice). Names are GUESSES (turret_p.h).
#include "turret_p.h"

// 0x443b38 (GUESS): on a client, object 0x15 of the manager is told a notice (the constant 0x706db), once; then the flag is set
void Turret::showNotice()
{
   if (manager != SimGame::get()->getManager(SimGame::SERVER))   // this order (manager first) is the one that reloads [this+0x44]
      Sfx::Manager::Play(manager, 0x706db);   // the soundFX.h inline (was: ClientObject15 stand-in, findObject(0x15), fn5af408)
   noticeShown = true;
}
