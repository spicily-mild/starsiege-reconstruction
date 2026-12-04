// Reconstruction (Starsiege-only, draft; retail 1.000 0x43337c-0x4336e8, 876 B): the ghost's motion step of Tank (GUESS name sub_43337c, 0.3; declared
// in tank_p.h). While the step timer is under 2 s: set the time slice, hold the turn (angular z kept at +0x9b4) unless controlled, integrate
// (updateMovement), put the vehicle there (or post the message event 1 while inStepC38), update sounds and the speed, then ease the two aim
// angles (aimVec.x and unkC88, the latter wrapped to +-pi) towards the targets at +0xc18 and +0xc20 (declared as pad in tank_p.h: seen through a local view;
// REQUEST: tank_p.h names them netTarget18/netTarget20).
#include "tank_p.h"
#include <m_dot.h>

bool __stdcall sub_43329c(float dir, float a, float b, float c);   // 0x43329c (tank_p4a.cpp)
inline SimMessageEvent *newMessage(int m)
{
   SimMessageEvent *ev = new SimMessageEvent;
   ev->message = m;
   return ev;
}
struct TankTailV { char pad[0xc18]; float t18; char pad1c[4]; float t20; };   // +0xc18, +0xc20 (GUESS 0.2)

void Tank::sub_43337c()
{
   float z;
   float step;
   float old;
   TMat3F tm;
   Point3F w;
   Point3F fwd;
   if (watchA.getElapsed() > 2.0f)
      return;
   setTimeSlice(stepDelta);
   if (!(netFlag | flag2fd))
   {
      z = unk9b4;
      w.x = 0; w.y = 0; w.z = z;
      setAngulerVelocity(w);
   }
   updateMovement(&tm);
   sub_432e54((Point3F *)&tm.p, 1);
   sub_433154((TankFrame *)&tm);
   if (inStepC38)
   {
      SimMessageEvent *ev = new SimMessageEvent;
      ev->message = 1;
      postCurrentEvent(ev);
      xform = tm;
   }
   else
   {
      setPosition(tm, true);
      xform = getTransform();
   }
   soundUpdate(&xform, lVelocity);
   const TMat3F &mt = getTransform();
   fwd.x = mt.m[1][0]; fwd.y = mt.m[1][1]; fwd.z = mt.m[1][2];
   unk504 = m_dot(fwd, lVelocity);
   unk500 = unk504;
   unkC90 = unk500;
   if (isFlagged())
   {
      bool b = isFlag10() || flag2fd;
      if (!b)
         return;
   }
   TankTailV *t = (TankTailV *)this;
   aimVec.x = stepDelta * netC1c + aimVec.x;
   if (aimVec.x > t->t18 && netC1c > 0.0f)
      aimVec.x = t->t18;
   else if (aimVec.x < t->t18 && netC1c < 0.0f)
      aimVec.x = t->t18;
   step = stepDelta * netC24;
   while (step > 3.14159265358979323846)
      step -= 6.2831855f;
   while (step < -3.14159265358979323846)
      step += 6.2831855f;
   old = unkC88;
   unkC88 = step + unkC88;
   if (unkC88 > 3.14159265358979323846)
      unkC88 -= 6.2831855f;
   if (unkC88 < -3.14159265358979323846)
      unkC88 += 6.2831855f;
   if (::sub_43329c(netC24, t->t20, unkC88, old))
   {
      unkC88 = t->t20;
      netC24 = 0.0f;
   }
}
