// Reconstruction (partial file p26, Starsiege-only). Retail 1.000 0x49a618-0x49a6b8: WeaponEffectList::remove and the destructor (Weapon file B,
// Weapon_c.cpp). Names are GUESSES (0.3). remove takes a weapon out of the list at +4 (a Vector<Weapon*>: the erase is Tribes'
// Vector::erase(int) inline: memmove, then the count drops), unless the list is being destroyed; the destructor marks it and detaches
// every weapon (Weapon::setEffectList(0), which calls remove: hence the flag), then the Vector goes (0x4974a0, Vector<Weapon*> dtor).
#include "Weapon.h"

// 0x49a618
void WeaponEffectList::remove(Weapon *w)
{
   if (!destroying)
   {
      for (int i = 0; i < weapons.size(); i++)
      {
         if (weapons[i] == w)
         {
            weapons.erase(i);
            return;
         }
      }
   }
}

// 0x49a670
WeaponEffectList::~WeaponEffectList()
{
   destroying = true;
   for (int i = 0; i < weapons.size(); i++)
      weapons[i]->setEffectList(0);
}
