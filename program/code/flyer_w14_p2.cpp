// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x43ec28: 2,252 B, no vtable slot, no name). FIRST DRAFT. A three-state controller (+0xd34) that
// steers the vehicle toward a planar velocity p (the stack argument, two floats): state 0 (approach) picks +-0.05 of the tilt scale from the sign of the current planar
// velocity at +0x194 once it is slow enough, state 1 (brake) and state 2 (hover; it also damps the planar velocity itself and calls setLinearVelocity) tilt toward p.
// Like its sibling 0x43f4f4 (flyer_uc2.cpp) it then builds the small rotation (pitch, roll) * step, conjugates it with the vehicle rotation and stores the resulting
// angles per second at +0xd40 (the steering inputs of 0x43fa3c). Returns true while the vehicle may keep this mode. Names GUESSES (0.1-0.3), see flyer_w14_p.h.
// The planar velocity at +0x194 is lVelocity of SimMovement (checked by the relink diff, not by a name in retail).
#include <grdBlock.h>
#include <grdFile.h>
#include "flyer_w14_p.h"
#include <m_mul.h>
#include <m_dot.h>
#include <math.h>

// 0x43ec28 (GUESS 0.2)
bool Flyer::sub_43ec28(const Point2F &p)
{
   float tx, ty;
   Point2F v = *(Point2F *)&lVelocity;
   float d = m_dot(v, v);
   Point3F row;
   getTransform().getRow(2, &row);
   float k = (speedD30 / ((FlyerDef *)def)->f238) * 30.0f + 1.0f;
   if (stateD34 == 0 && d < k * k)
      stateD34 = 1;
   if (stateD34 == 1 && speedD30 < 25.0f)
      stateD34 = 2;
   if (stateD34 == 2 && thrustCac < 0.75f)
      stateD34 = 1;
   switch (stateD34)
   {
   case 0:
   {
      float s = m_sqrtf(d);
      float inv = 1.0f / s;
      float ax, ay;
      if (2.0f * k > s)
      {
         ax = ay = 0.0f;
      }
      else
      {
         ax = (v.x > 0.0f ? -0.05f : 0.05f) * ((FlyerDef *)def)->f230;
         ay = (v.y > 0.0f ? -0.05f : 0.05f) * ((FlyerDef *)def)->f230;
      }
      ty = (row.y - ay) * 2.0f;
      tx = (ax - row.x) * 2.0f;
      break;
   }
   case 1:
   {
      float inv = speedD30 < 0.01f ? 0.0f : 1.0f / speedD30;
      float q = (0.75f * speedD30) / ((FlyerDef *)def)->f238;
      if (q > 1.0f)
         q = 1.0f;
      Point2F dv = p - *(Point2F *)&lVelocity;
      float ux = dv.x * inv * q * ((FlyerDef *)def)->f230;
      float uy = dv.y * inv * q * ((FlyerDef *)def)->f230;
      ty = (row.y - uy) * 3.0f;
      tx = (ux - row.x) * 3.0f;
      break;
   }
   case 2:
   {
      Point2F w = p;
      w.x = 0.6f * w.x;
      w.y = 0.6f * w.y;
      float sp = (float)(0.05L * (speedD30 * 15.0f));
      if (d < 0.25f && sp < 0.5f)
      {
         lVelocity.x = lVelocity.y = 0.0f;
      }
      else
      {
         lVelocity.x = 0.95f * lVelocity.x;
         lVelocity.x = 0.05f * w.x + lVelocity.x;
         lVelocity.y = 0.95f * lVelocity.y;
         lVelocity.y = 0.05f * w.y + lVelocity.y;
      }
      setLinearVelocity(lVelocity);
      notifyCE4.flag05 = 1;
      float inv = speedD30 <= 0.01f ? 0.0f : 1.0f / speedD30;
      float q = speedD30 / ((FlyerDef *)def)->f238;
      if (q > 1.0f)
         q = 1.0f;
      ty = (row.y - p.y * inv * q * ((FlyerDef *)def)->f230) * 3.0f;
      tx = (p.x * inv * q * ((FlyerDef *)def)->f230 - row.x) * 3.0f;
      break;
   }
   }
   EulerF e;
   EulerF out;
   RMat3F rm, t2, t1;
   e.x = ty * stepDelta;
   e.y = tx * stepDelta;
   e.z = 0;
   RMat3F inv2(getTransform());
   inv2.inverse();
   e.makeMatrix(&rm);
   m_mul(getTransform(), rm, &t1);
   m_mul(t1, inv2, &t2);
   t2.angles(&out);
   vD40.x = out.x / stepDelta;
   vD40.y = out.y / stepDelta;
   vD40.z = out.z / stepDelta;
   if (!(thrustCac < 0.75f))
   {
      if (25.0f <= speedD30 || 15.0f <= d)
         return false;
      return true;
   }
   return true;
}
