// Reconstruction (partial file p12 of weaponArray.cpp, weaparr run 2026-11-26). Retail 1.000 0x498a70 (228 B + the 4-byte constant 0.0f at 0x498b50):
// the shots of a multi-barrel weapon: a barrel without delay fires at once (Weapon::fireProjectile), the others get a message event (0x401, message = the
// barrel number) posted to the weapon for now + delay; Weapon::processEvent -> handleMessage -> fireProjectile fires them later. A Weapon member in the
// 1999 source (Weapon.h has no declaration yet: a free function with the same first argument, GUESS name 0.3).
#include "weaponArray_p.h"

struct WeaponMuzzleEntry { Point3F pos; float delay; };                              // see weaponArray_p11.cpp
struct WeaponDataMuzzles : public WeaponData { WeaponMuzzleEntry muzzles[1]; };   // +0x148...

// retail keeps (object, time, message) in the frame: an inline helper (GUESS 0.2)
static inline void postMessageEvent(Weapon *obj, float time, int message)
{
   SimMessageEvent *ev = new SimMessageEvent;
   ev->time = time;
   ev->message = message;
   obj->postEvent(ev, false);
}

// 0x498a70
void weaponFireDelayed(Weapon *w)
{
   float now = w->getManager()->getCurrentTime();
   for (int i = 0; i < w->data->shotCount; i++)
   {
      WeaponDataMuzzles *d = (WeaponDataMuzzles *)w->data;
      if (d->muzzles[i].delay == 0.0f)
         w->fireProjectile(i);
      else
         postMessageEvent(w, now + d->muzzles[i].delay, i);
   }
}
