// Reconstruction (partial file p2 of weaponArray.cpp, weaparr run 2026-11-26). Retail 1.000 0x496330: WeaponArray::onRemove.
#include "Weapon.h"
// 0x496330
void WeaponArray::onRemove()
{
   if (reactor != 0)
   {
      for (int i = 0; i < size(); i++)
      {
         Weapon *w = (Weapon *)objectList[i];
         w->detachFromReactor(0);
      }
   }
   SimSet::onRemove();
}
