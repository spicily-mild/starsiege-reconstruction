// Reconstruction (partial file p1 of weaponArray.cpp, Starsiege-only; weaparr run 2026-11-26). Retail 1.000 0x498420: Weapon attach/detachFromReactor.
// File bounds: see Weapon_p1.cpp (first 1999 file 0x4943d0-0x497760) and Weapon_c.cpp (second file 0x497958-0x49a00c, Weapon);
// sources.py showed WeaponData::useAmmo at +0xd4 declared bool in Weapon.h; retail reads it with movsx and tests (int)x == 0
// (cmp ecx,1 / sbb / neg), i.e. a signed char field: Weapon.h now declares `char useAmmo` (2026-11-26, 70th) and the code uses its inline
// Weapon::usesReactor() (`data->useAmmo == 0`; was a local cast helper noAmmo). Names GUESSES.
// STOP RULE (2026-11-26, 70th; 3 rounds, 18 spellings of the test, in the inline and in place; tables/blockers.csv): no spelling gives
// retail's sbb/neg; the closest, `(unsigned)useAmmo < 1`, gives setb (88.9% / 91.7%); this natural form 77.8% / 60.9%. Not swapped.
#include "Weapon.h"

extern void reactorAttach(void *reactor, float *value, int zero, float a, float b);   // 0x54ce24 (GUESS 0.2)
extern void reactorDetach(void *reactor, float *value);                               // 0x54cea4 (GUESS 0.2)

// 0x498420
void Weapon::attachToReactor(void *reactor)
{
   if (usesReactor() && reactor)
   {
      reactorAttach(reactor, &charge, 0, data->chargeTime, data->chargeRate);
      attached = true;
   }
}

// 0x498464
void Weapon::detachFromReactor(void *reactor)
{
   if (usesReactor() && reactor)
      reactorDetach(reactor, &charge);
   attached = false;
}
