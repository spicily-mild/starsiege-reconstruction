// Reconstruction (partial file p7 of weaponArray.cpp, weaparr run 2026-11-26). Retail 1.000 0x495f6c: WeaponArray::readIds (copy of Weapon_p1.cpp's with
// the counter declared before the pointer and both stepped in the for header, as p6; retail xor edi,edi / lea ebx / inc edi / inc ebx).
#include "Weapon.h"

// 0x495f6c
void WeaponArray::readIds(BitStream *s)
{
   WeaponList list;
   list.count = mounts.size();
   int i = 0;
   unsigned char *p = list.ids;
   for (; i < mounts.size(); i++, p++)
      *p = s->readInt(8);
   applyList(&list);
   if (!flagE7)
   {
      selectInitial();
      flagE7 = true;
   }
}
