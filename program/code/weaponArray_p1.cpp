// Reconstruction (partial file p1 of weaponArray.cpp, Starsiege-only; weaparr run 2026-11-26). Retail 1.000 0x498420: Weapon attach/detachFromReactor.
// File bounds: see Weapon_p1.cpp (first 1999 file 0x4943d0-0x497760) and Weapon_c.cpp (second file 0x497958-0x49a00c, Weapon);
// sources.py showed WeaponData::useAmmo at +0xd4 declared bool in Weapon.h; retail reads it with movsx and tests (int)x == 0
// (cmp ecx,1 / sbb / neg), i.e. a signed char field: the cast below reproduces it (header change requested: char useAmmo). Names GUESSES.
#include "Weapon.h"

extern void reactorAttach(void *reactor, float *value, int zero, float a, float b);   // 0x54ce24 (GUESS 0.2)
extern void reactorDetach(void *reactor, float *value);                               // 0x54cea4 (GUESS 0.2)

static inline bool noAmmo(WeaponData *d) { return !*(const char *)&d->useAmmo; }

// 0x498420
void Weapon::attachToReactor(void *reactor)
{
   WeaponData *d = data;
   if (noAmmo(d) && reactor)
   {
      reactorAttach(reactor, &charge, 0, d->chargeTime, d->chargeRate);
      attached = true;
   }
}

// 0x498464
void Weapon::detachFromReactor(void *reactor)
{
   if (noAmmo(data) && reactor)
      reactorDetach(reactor, &charge);
   attached = false;
}
