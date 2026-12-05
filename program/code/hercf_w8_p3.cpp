// Reconstruction (partial file of the Herc float file; retail 1.000 0x49c82c, 708 B; twin: the Tank draft tank_vj2.cpp, Tank 0x43337c). Names GUESSES (0.3).
// While the step timer is under 2 s: set the time slice, hold the turn unless controlled, integrate (updateMovement), put the vehicle there (or post the
// message event 1 while inStepCc8), update the speed, then ease the two aim values (aimVec.x and .z) towards their targets. No sound update, no
// frame adjust (Tank has them).
#include "hercf_w8_p.h"
#include <m_dot.h>

void HercF8::sub_49c82c()
{
   float z;
   SimObject *obj;
   float q[4];
   Point3F w;
   TMat3F tm;
   Point3F fwd;
   if (watchA.getElapsed() <= 2.0f)
   {
      setTimeSlice(stepDelta);
      if (!tail()->netFlag && !flag2fd)
      {
         z = unk9b4;
         w.x = 0; w.y = 0; w.z = z;
         setAngulerVelocity(w);
      }
      updateMovement(&tm);
      if (tail()->inStepCc8)
      {
         obj = this;
         SimMessageEvent *ev = new SimMessageEvent;
         ev->message = 1;
         obj->postCurrentEvent(ev);
         xform = tm;
      }
      else
      {
         setPosition(tm, true);
         xform = getTransform();
      }
      const TMat3F &mt = getTransform();
      fwd.x = mt.m[1][0]; fwd.y = mt.m[1][1]; fwd.z = mt.m[1][2];
      tail()->f504 = m_dot(fwd, lVelocity);
      unk500 = tail()->f504;
      tail()->fCd0 = unk500;
      if (flags5d8.test(1))
      {
         bool b = flags5d8.test(0x10) || flag2fd;
         if (!b)
            return;
      }
      aimVec.x = stepDelta * tail()->rate24 + aimVec.x;
      if ((tail()->rate24 > 0.0f && aimVec.x >= tail()->tgt1c) || (tail()->rate24 < 0.0f && aimVec.x <= tail()->tgt1c))
      {
         aimVec.x = tail()->tgt1c;
         tail()->rate24 = 0;
      }
      aimVec.z = stepDelta * tail()->rate28 + aimVec.z;
      if ((tail()->rate28 > 0.0f && aimVec.z >= tail()->tgt20) || (tail()->rate28 < 0.0f && aimVec.z <= tail()->tgt20))
      {
         aimVec.z = tail()->tgt20;
         tail()->rate28 = 0;
      }
   }
}
