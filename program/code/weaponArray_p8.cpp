// Reconstruction (partial file p8 of weaponArray.cpp, weaparr run 2026-11-26). Retail 1.000 0x495af0: WeaponArray::getList (the counter is declared before the
// pointer and both are stepped in the for header, as p6; retail xor ebx,ebx / lea edi,[edx+1] / inc ebx / inc edi). Bounds evidence: Weapon_p1.cpp.
#include "Weapon.h"

// 0x495af0
void WeaponArray::getList(WeaponList *out)
{
   int i;
   unsigned char *p;
   out->count = mounts.size();
   i = 0;
   p = out->ids;
   for (; i < mounts.size(); i++, p++)
      *p = mounts[i].getWeaponId();
}
