// Reconstruction (partial file p4 of weaponArray.cpp, weaparr run 2026-11-26). Retail 1.000 0x498360-0x4983d0: the two lookups in the global
// weapon definition list (by tag, by id). The first-file/second-file bounds are in Weapon_p1.cpp and Weapon_c.cpp (second 1999 file
// 0x497958-0x49a00c). The brief names 0x498188 findWeaponIdByTag; that function is the Weapon constructor (364 B, Light/SimObject calls),
// the lookup by tag is 0x498360 (gfn: compares *(def+0x9c), returns *def). Names GUESSES (0.3).
#include "Weapon.h"
#include <tVector.h>

// the weapon definition list: a Vector (count at 0x7208c0, array at +0xc = 0x7208cc), named weaponDefs as esCSDelegate.cpp does (Weapon.h splits it into
// weaponDefs.size() / weaponDataList; retail indexes the array with i*4 + base each time, which only an inline Vector::operator[] gives)
extern VectorPtr<WeaponData *> weaponDefs;   // 0x7208c0

// 0x498360 (GUESS name weaponIdOfTag 0.3; Weapon_c.cpp calls it findWeaponIdByTag, which function_names_retail binds to 0x498188 = the Weapon constructor)
int weaponIdOfTag(int tag)
{
   for (int i = 0; i < weaponDefs.size(); i++)
   {
      if (tag == weaponDefs[i]->shortNameTag)
         return weaponDefs[i]->id;
   }
   return 0;
}

// 0x49839c (name findWeaponData: the one hostDelegate_p1 and the Weapon parts call; sub_49839c in vehicle_*.h)
WeaponData *findWeaponData(int id)
{
   for (int i = 0; i < weaponDefs.size(); i++)
   {
      if (id == weaponDefs[i]->id)
         return weaponDefs[i];
   }
   return 0;
}
