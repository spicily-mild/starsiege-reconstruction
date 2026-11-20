// Reconstruction (partial file p19, Starsiege-only). Retail 1.000 from 0x497d4c: Weapon::setMount, setNoShape, setFlag65, noProjectileFlag
// The functions are the exact ones of a contiguous run of Weapon_c.cpp (read Weapon_p1.cpp for the file bounds and the evidence; all names
// are GUESSES); neighbours that do not match yet are only there.
#include "Weapon.h"

extern void reactorAttach(void *reactor, float *value, int zero, float a, float b);   // 0x54ce24 (GUESS 0.2)
extern void updateEsPlugin(ESPluginInstance *s);   // 0x4bc124 (GUESS 0.2: refreshes the plugin's copy of the animation)
extern void reactorDetach(void *reactor, float *value);                               // 0x54cea4 (GUESS 0.2)

// 0x497d4c: the mount tells the weapon where it sits (null: it was taken off); the shape is loaded or released
void Weapon::setMount(WeaponMount *m)
{
   mount = m;
   if (mount)
      loadShape();
   else
      unloadShape();
   ready = false;
}

// 0x497d70
void Weapon::setNoShape()
{
   noShape = true;
}

// 0x497d78
void Weapon::setFlag65()
{
   flag65 = true;
}

// 0x497d80
bool Weapon::noProjectileFlag()
{
   if (projData->flag137)
      return false;
   return true;
}
