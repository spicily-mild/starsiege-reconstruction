// Reconstruction (Starsiege-only; draft of the head of the third Tank file "file C", retail 1.000 0x432be8-0x435478; the exact runs are swapped as
// partial files tank_p4a.cpp ...). File C runs 0x432be8-0x436f40 (bounds and evidence: recon/notes/reports/tank2_2026-11-20.md, tank3_2026-11-20.md;
// the tail 0x43579c- is tank_p3*.cpp). Its first function 0x432be8 is the third copy of the Axis/Timer helper set (0x432be8-0x432cd8, not written:
// the delinker keeps it from retail). All names are GUESSES, see tank_p.h.
#include "tank_p.h"
#include "console.h"
#include <m_dot.h>

extern bool missionStarted;       // 0x6b764c (PlayerManager.cpp: set when onMissionStart has run)
extern bool unk6c5b04;            // 0x6c5b04 (tank4 GUESS 0.1)
extern int  unk6c5b14;            // 0x6c5b14 (tank4 GUESS 0.1: compared with Vehicle +0x214)
extern bool hudExtra;             // 0x74d85c (GUESS 0.2)

// 0x432cd8 (GUESS name, 0.3; the per-step server/ghost work of the vehicle, called from tick): a ghost runs the client-side steps (the recorded-control
// steps by flagBed); the server side hands the navigator its (empty) order unless the followed vehicle is the player's
void Tank::sub_432cd8()
{
   bool hold = false;
   DWORD fl;
   if (isGhost())
   {
      if (flagBed)
         sub_434bf0();
      else
         sub_434788();
   }
   else if (missionStarted && !unk6c5b04 && mode == 0)
   {
      if (nav->getManeuver() == 7 && unk214 != unk6c5b14)
      {
         NavTarget *t = nav->getTarget();
         if (!((fl = t->flags48.mask()) & 0x200) || t->unk214 != unk6c5b14)
         {
            hold = true;
            goto done;
         }
      }
      nav->sub_429e54(0, 0);
   }
done:
   if (!hold && mode == 0)
   {
      sub_4338c8();
      sub_433d9c();
   }
   else
      unk4f0 = unk4f4 = 0.0f;
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      if (hold)
      {
         sub_478eb0();
         flagCec = 1;
      }
      else
      {
         if (flagCec && nav->maneuver == 7)
            sub_478f90();
         flagCec = 0;
         sub_42e37c();
      }
   }
   else
   {
      sub_43337c();
      sub_435110();
   }
   sub_434784();
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      sub_43579c();
}

// 0x433154 (GUESS 0.3): builds the frame handed to the ground query: the two vectors at +4 and +0x10 are the unit cross products of the vector given
// at +0x10 with the vector at +0xcc8 (the second one flipped), then the vector at +0xcc8 itself is copied to +0x1c
void Tank::sub_433154(TankFrame *out)
{
   Point3F r1, a, r2;
   a.x = out->b.x;
   a.y = out->b.y;
   a.z = out->b.z;
   m_cross(a, vCc8, &r1);
   float l1 = r1.len();
   float s1 = 1.0f / l1;
   r1.x *= s1; r1.y *= s1; r1.z *= s1;
   m_cross(r1, vCc8, &r2);
   float l2 = r2.len();
   float s2 = 1.0f / l2;
   r2.x *= s2; r2.y *= s2; r2.z *= s2;
   r2.x *= -1.0f; r2.y *= -1.0f; r2.z *= -1.0f;
   out->a.x = r1.x; out->a.y = r1.y; out->a.z = r1.z;
   out->b.x = r2.x; out->b.y = r2.y; out->b.z = r2.z;
   out->setC(vCc8);
}

// 0x43329c (GUESS name, 0.2; a __stdcall function that is not a Tank member: four floats, the first is a direction, the three others are compared
// pairwise: true when the interval c..d crosses the value b the way the sign of a says)
bool __stdcall sub_43329c(float dir, float a, float b, float c)
{
   if (dir == 0.0f)
      return true;
   if (dir > 0.0f)
   {
      if (c < a && b >= a)
         return true;
      if (c > b && b >= a)
         return true;
      if (c > b && a > c)
         return true;
   }
   else if (dir < 0.0f)
   {
      if (c > a && b <= a)
         return true;
      if (c < b && b <= a)
         return true;
      if (c < b && a < c)
         return true;
   }
   return false;
}

// 0x4336e8 (GUESS 0.3): hand the vehicle transform to the SimMovement setter by value
void Tank::sub_4336e8()
{
   setPosition(xform, true);
}

// 0x43372c (GUESS 0.3; called from the camera-follow step 0x4338c8): turn the turret target towards the heading unkC50: the heading difference is wrapped to
// +-pi, the turn rate comes from the turn input and the definition (capped at 100 degrees per second), and is limited to what the difference allows in one
// step; sets the new target angle and returns the rate
float Tank::sub_43372c()
{
   float diff = unkC50 - tmatHeading(&xform);
   if ((diff > 0.0f ? diff : -diff) < 0.017453292f)
   {
      flagC48 = 0;
      return 0.0f;
   }
   if (diff > 3.14159265358979323846)
      diff -= 6.2831855f;
   else if (diff < -3.14159265358979323846)
      diff = 6.2831855f + diff;
   float rate = ((unk504 > 0.0f ? unk504 : -unk504) / getDef()->turn7c * def->turn8c + def->turn88) * unk388;
   float lim = rate < 1.7453293f ? rate : 1.7453293f;
   float step = lim * stepDelta;
   float r;
   if (diff > 0.0f)
   {
      if (diff > step)
         r = lim;
      else
         r = step / stepDelta;
   }
   else if (-step > diff)
      r = -lim;
   else
      r = -step / stepDelta;
   unkCb4 = unkC88 - r * stepDelta;
   flagCac = 1;
   return r;
}

// 0x434784 (GUESS): an empty step
void Tank::sub_434784()
{
}

// 0x434788 (GUESS 0.3; ghost step, called from sub_432cd8 when the recorded-control flag is off): moves the velocities (linear, the turn and the two floats
// at 0x4f0/0x4f4) from the values the server sent towards the last net correction: a blend by the part of the step the correction covers, or the
// correction itself when it is not newer than the previous step
void Tank::sub_434788()
{
   if (lastStep > netTime && (!hudExtra || flag2fd))
   {
      if (prevStep < netTime)
      {
         float k = 1.0f / stepDelta;
         float w1 = (netTime - prevStep) * k;
         float w2 = (lastStep - netTime) * k;
         if (isGhost())
         {
            lVelocity.x = lVelocity.x * w1 + netVel.x * w2;
            lVelocity.y = lVelocity.y * w1 + netVel.y * w2;
            lVelocity.z = lVelocity.z * w1 + netVel.z * w2;
            unk4f0 = unk4f0 * w1 + net4f0 * w2;
            unkC8c = 0.0f;
         }
         if (!isFlagged() || ((signed char)netFlag | (signed char)flag2fd))
         {
            aVelocity.z = aVelocity.z * w1 + netAngZ * w2;
            unk4f4 = unk4f4 * w1 + net4f4 * w2;
            unk4f8 = 0.0f;
         }
      }
      else
      {
         if (isGhost())
         {
            lVelocity.x = netVel.x;
            lVelocity.y = netVel.y;
            lVelocity.z = netVel.z;
            unk4f0 = net4f0;
            unkC8c = 0.0f;
         }
         if (!isFlagged() || ((signed char)netFlag | (signed char)flag2fd))
         {
            aVelocity.z = netAngZ;
            unk4f4 = net4f4;
            unk4f8 = 0.0f;
         }
      }
   }
}

// 0x4349a8 (GUESS 0.3; the event handler of a ghost 0x4349a8, a "vtable user" in blockmap only by its SimMessageEvent construction): put the vehicle at the
// recorded state: the time, the transform from the recorded heading and position (the heading comes from the transform itself while the vehicle is a
// remote-controlled one), the velocities cleared, the aim and turn angles from the recorded values
void Tank::sub_4349a8()
{
   netBf8 = rec.time34;
   netTime = manager->getCurrentTime();
   lastStep = netTime;
   prevStep = netTime;
   if (isFlagged() && !(netFlag | flag2fd))
   {
      float h = tmatHeading(&xform);
      EulerF e(0, 0, h);
      xform.set(e, *(Point3F *)&rec.pos40);
      lVelocity.set(0, 0, 0);
   }
   else
   {
      float h = rec.heading;
      EulerF e(0, 0, h);
      xform.set(e, *(Point3F *)&rec.pos40);
      lVelocity.set(0, 0, 0);
      aVelocity.set(0, 0, 0);
   }
   if (inStepC38)
   {
      SimMessageEvent *ev = new SimMessageEvent;
      ev->message = 1;
      postCurrentEvent(ev);
   }
   else
      setPosition(xform, true);
   if (!isFlagged() || isFlag10() || flag2fd)
   {
      aimVec.x = rec.b60;
      netC1c = 0.0f;
      unkC88 = rec.b64;
      netC24 = 0.0f;
   }
}
