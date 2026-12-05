// Reconstruction (Starsiege-only; retail 1.000 0x42e37c, 1300 B): Tank's physics step (Tank::sub_42e37c, called by tick via tank_p4.cpp). Reads:
// while the last ghost correction is younger than 0.2 s it applies the slope-limited acceleration (setupFriction, 0x42e15c: the new speed minus
// the old one over the step time, as a forward vector rotated by the hull) to the linear velocity, minus the part along the ground normal (two cross
// products with vCc8, then rescaled to its length); then it sets the time slice, the angular velocity (about z, unk9b4), runs updateMovement into a
// frame, lets sub_433154 adjust it, and moves the tank by stepPosition (5.0, 0.1), else setPosition, else - after 2 s without a move - kills it
// through the damage object (adjustAll) and a damage event. At the end the transform is kept (xform), the forward speed stored (unk504) and a tank
// that left the +-11000 map square is sent back to its drop point. Names GUESSES (0.2-0.3).
#include "tank_w7_p.h"

struct DefW7 { char pad00[0x19c]; float slopeBoost; };   // VehicleDef +0x19c (a float inside the old slotsTail short array; GUESS 0.2)

void Tank::sub_42e37c()
{
   Point3F dv;
   float now = manager->getCurrentTime();
   if (now - padCd4 < 0.2f)
   {
      float acc = (((W7Tank *)this)->setupFriction() - unk504) / stepDelta;
      Point3F v;
      v.x = 0; v.y = acc; v.z = 0;
      RMat3F rm = (RMat3F &)getTransform();
      m_mul(v, rm, &dv);
      float dt = stepDelta;
      dv.x *= dt; dv.y *= dt; dv.z *= dt;
      Point3F w;
      if (now - unkCd8 > 0.5f)
      {
         float sp = unk500;
         Point3F v2;
         v2.x = 0; v2.y = sp; v2.z = 0;
         RMat3F rm2 = (RMat3F &)getTransform();
         m_mul(v2, rm2, &w);
      }
      else
         w.set(0, 0, 0);
      Point3F t = w;
      t -= vCbc;
      vCbc = w;
      if (m_dot(t, dv) > 0.0f)
      {
         float k = ((DefW7 *)def)->slopeBoost;
         t.x *= k; t.y *= k; t.z *= k;
         dv += t;
      }
      float len = dv.lenf();
      Point3F tmp;
      m_cross(dv, vCc8, &tmp);
      m_cross(tmp, vCc8, &dv);
      dv.normalizef();
      float l2 = len;
      dv.x *= l2; dv.y *= l2; dv.z *= l2;
      lVelocity.x -= dv.x;
      lVelocity.y -= dv.y;
      lVelocity.z -= dv.z;
   }
   setTimeSlice(stepDelta);
   Point3F av(0, 0, unk9b4);
   setAngulerVelocity(av);
   TMat3F tm;
   updateMovement(&tm);
   sub_433154((TankFrame *)&tm);
   if (stepPosition(tm, 5.0f, 0.1f))
      *(float *)(pad2fe + 0x310 - 0x2fe) = manager->getCurrentTime();
   else if (setPosition(tm, false))
      *(float *)(pad2fe + 0x310 - 0x2fe) = manager->getCurrentTime();
   else if (manager->getCurrentTime() - *(float *)(pad2fe + 0x310 - 0x2fe) > 2.0f)
   {
      ((W7Tank *)this)->adjustAllW7(false, -99999.0f);
      ((W7Tank *)this)->sub_4740c8(0);
   }
   xform = getTransform();
   ((W7Tank *)this)->emptyHook();
   Point3F fwd;
   const TMat3F *tp = &getTransform();
   fwd.x = tp->m[1][0]; fwd.y = tp->m[1][1]; fwd.z = tp->m[1][2];
   unk504 = m_dot(fwd, lVelocity);
   if (xform.p.x < -11000.0f || xform.p.x > 11000.0f || xform.p.y < -11000.0f || xform.p.y > 11000.0f)
   {
      unk42c = -2;
      ((W7Tank *)this)->placeAtDropPointCaller();
   }
}
