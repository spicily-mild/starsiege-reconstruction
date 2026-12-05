// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x443bb4 sendMount (132 B; GUESS name 0.3 in turret_wc.h)). Names are GUESSES (turret_w7_p.h).
// Puts a weapon (by tag) on a mount: a stack WeaponArrayMountEvent goes to the weapon array, then the net mask gets 0x100000 and 0x1000000.
#include "turret_w7_p.h"

extern int weaponIdOfTag(int tag);   // 0x498360 (weaponArray_p4.cpp)

void Turret::sendMount(int i, int id)
{
   WeaponArrayMountEvent e;
   e.mount = i;
   e.weaponType = weaponIdOfTag(id);
   weapons->processEvent(&e);
   setMaskBits(0x100000);
   setMaskBits(0x1000000);
}
