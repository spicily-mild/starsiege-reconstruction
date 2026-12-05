// Reconstruction (partial file of the Herc float file 1; retail 1.000 0x49cd10, 1,192 B). Names GUESSES (0.3).
// The Herc twin of Tank::sub_42e37c (tank_w7_p4.cpp): while the last ghost correction is younger than 0.2 s and the last one before it older
// than 0.5 s the slope-limited acceleration (sub_49caf0) is applied to the linear velocity minus the part along the ground normal (+0xd04);
// then time slice, angular velocity about z (+0x9b4), updateMovement, stepPosition / setPosition, else after 2 s without a move the damage
// object is zeroed and a damage event applied; transform kept, forward speed stored, out of the +-11000 square -> drop point.
// Differs from the Tank: no sub_433154 frame fix, the +0xcf0 age test sits in the outer if, no w.set(0,0,0) branch, no slope-boost factor on the correction.
#include "hercf_w9_p.h"

void HercF9::sub_49cd10()
{
   Point3F dv;
   float now = manager->getCurrentTime();
   if (now - xv()->tCf4 < 0.2f && 0.5f < now - xv()->tCf0)
   {
      float acc = (sub_49caf0() - unk504) / stepDelta;
      Point3F v;
      v.x = 0; v.y = acc; v.z = 0;
      RMat3F rm = (RMat3F &)getTransform();
      m_mul(v, rm, &dv);
      float dt = stepDelta;
      dv.x *= dt; dv.y *= dt; dv.z *= dt;
      Point3F w;
      float sp = unk500;
      Point3F v2;
      v2.x = 0; v2.y = sp; v2.z = 0;
      RMat3F rm2 = (RMat3F &)getTransform();
      m_mul(v2, rm2, &w);
      Point3F t = w;
      t -= vCf8;
      vCf8 = w;
      if (m_dot(t, dv) > 0.0f)
      {
         dv += t;
      }
      float len = dv.lenf();
      Point3F tmp;
      m_cross(dv, unkD04, &tmp);
      m_cross(tmp, unkD04, &dv);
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
   if (stepPosition(tm, 0.1f, 5.0f))
      xv()->t310 = manager->getCurrentTime();
   else if (setPosition(tm, false))
      xv()->t310 = manager->getCurrentTime();
   else if (manager->getCurrentTime() - xv()->t310 > 2.0f)
   {
      obj234.adjustAll(false, -99999.9f);
      sub_4740c8(0);
   }
   xform = getTransform();
   Point3F fwd;
   const TMat3F *tp = &getTransform();
   fwd.x = tp->m[1][0]; fwd.y = tp->m[1][1]; fwd.z = tp->m[1][2];
   unk504 = m_dot(fwd, lVelocity);
   if (xform.p.x < -11000.0f || xform.p.x > 11000.0f || xform.p.y < -11000.0f || xform.p.y > 11000.0f)
   {
      unk42c = -2;
      placeAtDropPointCaller();
   }
}
