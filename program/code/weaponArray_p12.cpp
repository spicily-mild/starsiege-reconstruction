// Reconstruction (partial file p12 of weaponArray.cpp, weaparr run 2026-11-26). Retail 1.000 0x498a70 (228 B + the 4-byte constant 0.0f at 0x498b50):
// the shots of a multi-barrel weapon: a barrel without delay fires at once (Weapon::fireProjectile), the others get a message event (0x401, message = the
// barrel number) posted to the weapon for now + delay; Weapon::processEvent -> handleMessage -> fireProjectile fires them later. A Weapon member in the
// 1999 source (declared in Weapon.h since 2026-11-26; was the free function weaponFireDelayed(Weapon *), GUESS name 0.3).
#include "weaponArray_p.h"


// retail keeps (object, time, message) in the frame: an inline helper (GUESS 0.2)
static inline void postMessageEvent(Weapon *obj, float time, int message)
{
   SimMessageEvent *ev = new SimMessageEvent;
   ev->time = time;
   ev->message = message;
   obj->postEvent(ev, false);
}

// 0x498a70
void Weapon::fireDelayed()
{
   float now = manager->getCurrentTime();
   for (int i = 0; i < data->shotCount; i++)
   {
      if (data->shots[i].fireTime == 0.0f)
         fireProjectile(i);
      else
         postMessageEvent(this, now + data->shots[i].fireTime, i);
   }
}
