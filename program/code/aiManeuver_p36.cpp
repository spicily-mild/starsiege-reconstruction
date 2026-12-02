// Reconstruction (partial file p36 of the AI pilot maneuver file, Starsiege-only; retail 1.000 0x42752c, 1052 B, ret 4). Names are GUESSES (0.2).
// The step of avoid mode 3 (GUESS; sibling of 0x4270b8 / p35, same first half up to the call of 0x428d34): after the same pause, forward-vector and
// stop tests, when 0x428d34(t) says the goal is blocked and st100 bit 4 is clear, the turn rate unk04 comes from (t + 10) / ptr104->f10, clamped to 1,
// signed by st100 bits 1 / 2 or, with neither, by which side the goal lies on (the planar goal vector multiplied by the inverse rotation); unk00 is
// then 1/r or -1/r (reversing) kept inside the speed table +0x18 / +0x28 and clamped to -1..1. When 0x428d34 says no, unk04 = 0 and the step
// stops (0x4294b8(2, true)) if the forward vector (negated when reversing) points away from ptr104->p14, else unk00 = the speed table entry.
// Read aiManeuver.cpp for the file bounds and the evidence.
#include "aiManeuver_p.h"
#include <m_dist.h>
#include <m_mul.h>

static inline bool nearZero(float v) { return v * v < 1e-12f; }

void Navigator::sub_42752c(float dt)
{
   avoid.unkB6 = false;
   if (avoid.unkB4)
   {
      if (self.vehicle->getManager()->getCurrentTime() - avoid.unkC8 >= 2.0f)
         avoid.unkB4 = false;
      else
      {
         unk00 = 0;
         unk04 = 0;
         return;
      }
   }
   if (goal.unk50)
   {
      Point3F a;
      self.vehicle->getTransform().getRow(1, &a);
      if (avoid.unkBC)
      {
         a.x = -1.0f * a.x;
         a.y = -1.0f * a.y;
         a.z = -1.0f * a.z;
      }
      Point3F d = goal.pos58;
      d -= self.vehicle->getTransform().p;
      if (m_dot(a, d) <= 0.0f)
      {
         goal.unk50 = false;
         sub_4267e8();
      }
   }
   float len, t;
   sub_426710(&len, &t);
   if (goal.unk50 || (goal.unk64 > t && goal.unk64 > goal.unk74))
      goto L;
   if (avoid.unkAc != 2 || nearZero(((SimMovement *)tgt.target)->getLinearVelocity().lenf()))
   {
      st170.f170 = goal.unk64;
      st170.unk174 = unk00;
      sub_4294b8(4, true);
      return;
   }
L:
   if (sub_428d34(t))
   {
      if (st100.unk100.test(4))
      {
         sub_427d30();
         return;
      }
      float r = (t + 10.0f) / st100.ptr104->f10;
      r = r < 1.0f ? r : 1.0f;
      if (st100.unk100.test(1))
         unk04 = -r;
      else if (st100.unk100.test(2))
         unk04 = r;
      else
      {
         Point3F out;
         m_mul(*(Point3F *)st100.f12c, RMat3F(self.vehicle->getInvRotation()), &out);
         unk04 = out.x <= 0.0f ? r : -r;
      }
      float v = unk04;
      unk04 = v >= 1.0f ? 1.0f : (v <= -1.0f ? -1.0f : v);
      if (avoid.unkBC)
      {
         unk00 = -1.0f / r;
         unk00 = unk00 > (&self.f28)[goal.unk54] ? unk00 : (&self.f28)[goal.unk54];
      }
      else
      {
         unk00 = 1.0f / r;
         unk00 = unk00 < (&self.f18)[goal.unk54] ? unk00 : (&self.f18)[goal.unk54];
      }
      float w = unk00;
      unk00 = w >= 1.0f ? 1.0f : (w <= -1.0f ? -1.0f : w);
      return;
   }
   unk04 = 0;
   Point3F a;
   self.vehicle->getTransform().getRow(1, &a);
   if (avoid.unkBC)
   {
      a.x = -1.0f * a.x;
      a.y = -1.0f * a.y;
      a.z = -1.0f * a.z;
   }
   Point3F d = st100.ptr104->p14;
   d -= self.vehicle->getTransform().p;
   if (m_dot(a, d) < 0.0f)
   {
      sub_4294b8(2, true);
      return;
   }
   int mode = goal.unk54;
   if (avoid.unkBC)
      mode += 4;
   unk00 = (&self.f18)[mode];
}
