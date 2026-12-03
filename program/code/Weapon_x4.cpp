// Reconstruction (partial file x4, Starsiege-only). Retail 1.000 from 0x496368: WeaponArray::processEvent (203 B)
// Exact function of Weapon_p1.cpp: a switch on ev->type (the first draft used if), `break` out of the case and a shared `return true`,
// the default calls SimSet::processEvent; setWeaponAt's true branch first. Evidence and bounds: Weapon_p1.cpp. Names are GUESSES.
#include "Weapon.h"

extern WeaponData *findWeaponData(int id);        // 0x49839c (Weapon_c.cpp)

// 0x496368: the mount event (a weapon type 0 clears the mount, else a new Weapon of that type is put there)
bool WeaponArray::processEvent(const SimEvent *ev)
{
   switch (ev->type)
   {
      case 0x44a:
      {
         const WeaponArrayMountEvent *e = (const WeaponArrayMountEvent *)ev;
         if (e->weaponType == 0)
         {
            Weapon *old;
            if (setWeaponAt(e->mount, 0, &old) && old != 0)
               manager->deleteObject(old);
         }
         else
         {
            if (findWeaponData(e->weaponType))
            {
               Weapon *w = new Weapon(e->weaponType);
               manager->addObject(w);
               Weapon *old;
               if (setWeaponAt(e->mount, w, &old))
               {
                  if (old != 0)
                     manager->deleteObject(old);
               }
               else
                  manager->deleteObject(w);
            }
         }
         break;
      }
      default:
         return SimSet::processEvent(ev);
   }
   return true;
}
