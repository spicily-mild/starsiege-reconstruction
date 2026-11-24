// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x444da4-0x444dd8: clientTick, retarget). Names are GUESSES (turret_p.h).
#include "turret_p.h"

// 0x444da4 (GUESS name): the non-server half of the timer step
void Turret::clientTick()
{
   aimWeapons();
   fireMarked();
}

// 0x444db8 (GUESS name)
void Turret::retarget()
{
   if (reloadStep())
      setTarget(pickTarget());
}
