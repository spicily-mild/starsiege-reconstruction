// Reconstruction (partial file p35 of the AI pilot maneuver file, Starsiege-only; retail 1.000 0x4270b8, 1140 B, ret 4). Names are GUESSES (0.2).
// The step of avoid mode 2 (GUESS; the mode's switch is in 0x429e54): steers toward the goal with the vehicle's turn limit. In order: a pause of
// 2 s after a stop (avoid.unkB4 / unkC8); the goal counts as reached when the forward vector (negated when reversing) no longer points to it;
// 0x426710 gives distance and time; when it is time to stop (goal.unk50, or short of the goal and moving fast enough) or the goal is blocked
// (0x428d34) the step hands over (0x4294b8 or 0x427d30); otherwise 0x426b60 gives the turn rate, which is clamped to -1..1 into unk04, the
// speed limits self.f24/f34 are scaled down in a sharp turn, and unk00 picks one of the speed values at +0x18..+0x2c (index 0..3, +4 in reverse).
// Read aiManeuver.cpp for the file bounds and the evidence.
// STATE (aiman7, 2026-12-02): 99.7% strict try_func.py (1138 of 1138 B, 366 insns), -S 99.7%: ONE difference left, the open point of 0x426ca4/p17:
// retail loads Vehicle::def twice AFTER the |speed| test (eax for the divide by maxForPosVel, ecx for maxRVDelta/maxRVSlow); the pointer variable `d` gives the second load but is
// loaded BEFORE the test. Tried: assignment inside the expression `(d = veh->def)->maxRVDelta` (90.0%, d spills, frame +4), a member inline
// `def->turnRate(|speed|)` (83.2%, by-value parameter slot, no esi), d for maxForPosVel and veh->def for the rest (98.2%). The long double literal at 0x427520
// is 1/1.3089969f folded in extended precision: `* (1.0L / 1.3089969f)` (a double `1.0 / ...` gives an fmul qword).
#include "aiManeuver_p.h"
#include <m_dist.h>

static inline bool nearZero(float v) { return v * v < 1e-12f; }
static inline float minf(float a, float b) { return a < b ? a : b; }   // GUESS: retail keeps the by-value copy of its first argument in the frame

void Navigator::sub_4270b8(float dt)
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
   if (!avoid.unkB5 && sub_428d34(t))
   {
      if (st100.unk100.test(4))
         sub_427d30();
      else
         sub_4294b8(3, true);
      return;
   }
   float ratio = len == 0.0f ? 1e31f : goal.unk64 / len;
   int mode = goal.unk54;
   if (!tgt.unk9d)
   {
      float turn, tt, angle;
      Vehicle *veh = self.vehicle;
      VehicleDefinition *d = veh->def;   // a pointer VARIABLE gives retail's second load of def; ours loads it before the |speed| test, retail after (as p17)
      float lim = minf(((veh->speed504 > 0.0f ? veh->speed504 : -veh->speed504) / veh->def->maxForPosVel * d->maxRVDelta + d->maxRVSlow) * veh->part374.f14, 1.7453293f);
      bool ok = sub_426b60(&tt, &turn, dt, lim, &angle);
      if (!goal.unk50)
      {
         if (((angle > 0.0f ? angle : -angle) > 0.7853982f || (ratio < 2.0f && !ok)) && avoid.unkAc != 2 && fl194.unk194)
         {
            sub_4294b8(1, true);
            return;
         }
      }
      unk04 = turn / lim;
      float v = unk04;
      unk04 = v >= 1.0f ? 1.0f : (v <= -1.0f ? -1.0f : v);
      if (avoid.unkAc == 2)
      {
         if (goal.unk64 > goal.unk74 && st17c.f17c == 0)
         {
            float f = ((angle > 0.0f ? angle : -angle) - 0.2617994f) * (1.0L / 1.3089969f);
            f = 1.0f - ((0.0f > f ? 0.0f : f) > 1.0f ? 1.0f : (0.0f > f ? 0.0f : f));
            self.f24 = f * self.f24;
            self.f24 = self.f24 > self.f40 ? self.f24 : self.f40;
            self.f34 = -self.f24;
         }
      }
      else if ((angle > 0.0f ? angle : -angle) < tt && !fl194.unk197)
         mode = 0;
   }
   if (avoid.unkBC)
      mode += 4;
   unk00 = (&self.f18)[mode];
   if (fl194.unk197)
      sub_42d16c();
}
