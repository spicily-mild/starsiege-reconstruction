// Reconstruction (partial file p6 of weaponArray.cpp, weaparr run 2026-11-26). Retail 1.000 0x495c58-0x495d88: WeaponArray::getTotalMass, getTotalCombatValue
// (copies of Weapon_p1.cpp's with the loop counter declared before the pointer and both stepped in the for header: retail
// xor esi,esi / inc esi / inc ebx). Bounds evidence: Weapon_p1.cpp. Names GUESSES.
#include "Weapon.h"
extern WeaponData *findWeaponData(int id);   // 0x49839c (weaponArray_p4.cpp)

// 0x495c58: the cost of the weapons of the selection (the client part of the loop does nothing in retail)
float WeaponArray::getTotalMass()
{
   float total = 0;
   if (isClient)
   {
      for (int i = 0; i < mounts.size(); i++)
      {
         Weapon *w = getWeapon(i);
         if (w)
            total += w->data->mass;
      }
   }
   else
   {
      if (hasSel)
      {
         WeaponList *l = &sel;
         int i = 0;
         unsigned char *p = l->ids;
         for (; i < l->count; i++, p++)
         {
            if (*p)
            {
               WeaponData *d = findWeaponData(*p);
               if (d)
                  total += d->mass;
            }
         }
      }
   }
   return total;
}

// 0x495cf0
float WeaponArray::getTotalCombatValue()
{
   float total = 0;
   if (isClient)
   {
      for (int i = 0; i < mounts.size(); i++)
      {
         Weapon *w = getWeapon(i);
         if (w)
            total += w->data->combatValue;
      }
   }
   else
   {
      if (hasSel)
      {
         WeaponList *l = &sel;
         int i = 0;
         unsigned char *p = l->ids;
         for (; i < l->count; i++, p++)
         {
            if (*p)
            {
               WeaponData *d = findWeaponData(*p);
               if (d)
                  total += d->combatValue;
            }
         }
      }
   }
   return total;
}

