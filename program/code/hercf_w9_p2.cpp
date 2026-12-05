// Reconstruction (partial file of the Herc float file 1; retail 1.000 0x49e8c0, 584 B, vtable user of SimMessageEvent). Names GUESSES (0.3).
// Snap to the last received update: step times to now, transform from the update (heading from the update, or the current one when controlled
// locally), velocities cleared, then set it (or post message event 1 while inStepCc8 is set), then take over the update's aim values.
#include "hercf_w9_p.h"

void HercF9::sub_49e8c0()
{
   wv()->lastTimeBfc = wv()->netTimeB38;
   wv()->stepTime = manager->getCurrentTime();
   lastStep = wv()->stepTime;
   prevStep = wv()->stepTime;
   TMat3F *m;
   bool b;
   if (isFlagged() && !tail()->netFlag && !flag2fd)
   {
      EulerF e(0, 0, tmatHeading(m = &xform));
      m->set(e, wv()->recPos);
      wv()->vel194.set(0, 0, 0);
   }
   else
   {
      m = &xform;
      EulerF e(0, 0, wv()->h3c);
      m->set(e, wv()->recPos);
      wv()->vel194.set(0, 0, 0);
      wv()->v1b8.set(0, 0, 0);
   }
   if (tail()->inStepCc8)
   {
      SimObject *obj = this;
      SimMessageEvent *ev = new SimMessageEvent;
      ev->message = 1;
      obj->postCurrentEvent(ev);
   }
   else
      setPosition(xform, true);
   if (flags5d8.test(1))
   {
      b = flags5d8.test(0x10) || flag2fd;
      if (!b)
         return;
   }
   aimVec.x = wv()->aimX64;
   aimVec.z = wv()->aimZ68;
   wv()->rates.set(0, 0);
}
