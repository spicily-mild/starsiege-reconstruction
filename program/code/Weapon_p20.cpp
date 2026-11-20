// Reconstruction (partial file p20, Starsiege-only). Retail 1.000 from 0x49813c: Weapon::onAdd, onRemove
// The functions are the exact ones of a contiguous run of Weapon_c.cpp (read Weapon_p1.cpp for the file bounds and the evidence; all names
// are GUESSES); neighbours that do not match yet are only there.
#include "Weapon.h"

extern void reactorAttach(void *reactor, float *value, int zero, float a, float b);   // 0x54ce24 (GUESS 0.2)
extern void updateEsPlugin(ESPluginInstance *s);   // 0x4bc124 (GUESS 0.2: refreshes the plugin's copy of the animation)
extern void reactorDetach(void *reactor, float *value);                               // 0x54cea4 (GUESS 0.2)

// 0x49813c
bool Weapon::onAdd()
{
   if (!SimObject::onAdd())
      return false;
   loadShape();
   return true;
}

// 0x49815c
void Weapon::onRemove()
{
   SimObject::onRemove();
   if (flashInSet)
   {
      removeFromSet(0xe);
      flashInSet = false;
   }
}
