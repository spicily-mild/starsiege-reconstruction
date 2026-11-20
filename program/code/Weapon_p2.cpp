// Reconstruction (partial file p2, Starsiege-only). Retail 1.000 0x495b28-0x495c58: WeaponArray::getCount, writeAmmo and readAmmo.
// File bounds: the 1999 Weapon file(s) around 0x4943d0-0x49a170, see Weapon_p1.cpp (everything there is compiled and compared; this
// part holds the functions of a contiguous run that match exactly and need no literal or template). Names GUESSES (see Weapon.h).
#include "Weapon.h"

// 0x495b28
int WeaponArray::getCount()
{
   return size();
}

// 0x495b2c: the ammunition of every weapon that uses it (7 bits, or 15 when there is more than 127)
void WeaponArray::writeAmmo(BitStream *s)
{
   for (int i = 0; i < mounts.size(); i++)
   {
      Weapon *w = mounts[i].weapon;
      if (w && w->data->useAmmo)
      {
         int a = w->ammo;
         if (s->writeFlag(a >= 0x80))
            s->writeInt(a, 15);
         else
            s->writeInt(a, 7);
      }
   }
}

// 0x495bac
void WeaponArray::readAmmo(BitStream *s)
{
   for (int i = 0; i < mounts.size(); i++)
   {
      Weapon *w = mounts[i].weapon;
      if (w && w->data->useAmmo)
      {
         if (s->readFlag())
            w->ammo = s->readInt(15);
         else
            w->ammo = s->readInt(7);
      }
   }
}

