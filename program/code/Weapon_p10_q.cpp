// Reconstruction (part Weapon_p10_q, 152nd we_weapon; copy of weaponArray_p2 draft). Retail 1.000 0x496330: WeaponArray::onRemove (name is a guess, 0.5).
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
