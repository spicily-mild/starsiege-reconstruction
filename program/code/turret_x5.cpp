// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x443694: onEvent419, 20 B). Names are GUESSES (turret_p.h).
// The event carries an id at +0x20 and a byte at +0x24; for id 0x1f the byte goes to a Turret-owned global (0x6b9848, first of two owned globals, read at 0x444c88).
#include "turret_p.h"

struct TurretEv419 { char pad[0x20]; int id; char value; };

char turretEv419Value;   // 0x6b9848 (GUESS name)

bool Turret::onEvent419(const SimEvent *ev)
{
   if (((TurretEv419 *)ev)->id == 0x1f)
      turretEv419Value = ((TurretEv419 *)ev)->value;
   return true;
}
