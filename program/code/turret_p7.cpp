// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x446974-0x446a50: nextSameWeapon).
// All names are GUESSES (turret_p.h).
#include "turret_p.h"

// 0x446974: the next mount after `from` (wrapping round) that holds a weapon of the same type, -1 when none
int Turret::nextSameWeapon(int from)
{
   Weapon *w = weapons->getWeapon(from);
   if (w == 0)
      return -1;
   int i = from + 1;
   while (i < def->mountCount)
   {
      Weapon *o = weapons->getWeapon(i);
      if (o != 0 && o->typeId == w->typeId)
         return i;
      i++;
   }
   for (i = 0; i < from; i++)
   {
      Weapon *o = weapons->getWeapon(i);
      if (o != 0 && o->typeId == w->typeId)
         return i;
   }
   return -1;
}
