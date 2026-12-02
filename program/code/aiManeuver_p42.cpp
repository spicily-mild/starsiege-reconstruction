// Reconstruction (partial file p42 of the AI pilot maneuver file, Starsiege-only; retail 1.000 0x4294e8, 2412 B, ret 4). Names are GUESSES (0.2).
// The step of avoid mode 2 / follow-an-object (GUESS 0.3: 0x429e54 calls it when avoid.unkAc is 2, with the time since the last step in the stack parameter dt):
// 1. the goal point goal.pos44 is the target object's position (tgt.unk90 == 0), a point unk90 short of it on the line from the pilot (tgt.pos80 zero),
//    or the offset tgt.pos80 taken through the target's transform. 2. dist = distance to it, unk04 = 0, tgt.unk9d cleared (9d = "arrived / hold"), and
//    when tgt.unk9f is set and the target's type has no 0x200 bit 0x4261d0 runs. 3. maneuver 7 (Formation) with a goal mode other than 0 and 3: when the
//    target moves (+0x4f4) and the pilot's own velocity vanishes the step ends (9d set, f24 = 0); otherwise the dot products of the heading and the target's
//    velocity with the way to the goal tell whether the pilot is ahead of, behind or beside it: far (150) or not in line -> the angle to the goal
//    (acos of the unit dot) beyond 45 degrees inside goal.unk74 ends the step; in line with a moving target and unk9f clear: the closing time
//    (sin of the angle times distance) against goal.unk74 either shifts the goal along the target's velocity or ends the step with the target's heading in
//    goal.unk68 (and 0x426ca4(true, dt)); unk9f set: ends with the heading. 4. unless 9d: the speed values f24/f34 from the target's speed, the time to go
//    (dist / speed, 9999 when still) and the factors f38/f3c/f18; maneuvers 3 and 4 run at full speed (1.0).
#include "aiManeuver_p.h"
#include <m_dist.h>
#include <m_mul.h>
#include <m_trig.h>

static inline bool nearZero(float v) { return v * v < 1e-12f; }

void Navigator::sub_4294e8(float dt)
{
   const TMat3F *tt = &((SimMovement *)tgt.target)->getTransform();
   const TMat3F *vt = &self.vehicle->getTransform();
   if (tgt.pos80 == Point3F(0, 0, 0))
   {
      if (tgt.unk90 != 0.0f)
      {
         Point3F d = vt->p;
         d -= tt->p;
         d.normalizef();
         float s = tgt.unk90;
         d.x = s * d.x;
         d.y = s * d.y;
         d.z = s * d.z;
         goal.pos44 = tt->p;
         goal.pos44 += d;
      }
      else
         goal.pos44 = tt->p;
   }
   else
      m_mul(tgt.pos80, *tt, &goal.pos44);
   Point3F g = goal.pos44;
   float dist = (g -= vt->p).lenf();
   tgt.unk9d = false;
   unk04 = 0;
   if (tgt.unk9f)
   {
      BitSet32 ty = ((SimMovement *)tgt.target)->getType();
      if (!(ty & 0x200))
         sub_4261d0();
   }
   if (avoid.unkA4 != 0 && man.maneuver == 7 && avoid.unkA4 != 3)
   {
      NavShapeObj *ts = (NavShapeObj *)tgt.target;
      if (!nearZero(ts->f4f4) && nearZero(((SimMovement *)tgt.target)->getLinearVelocity().lenf()))
      {
         tgt.unk9d = true;
         self.f24 = 0;
         goto L;
      }
      Point3F e = goal.pos44;
      e -= vt->p;
      Point3F f;
      self.vehicle->getTransform().getRow(1, &f);
      Point3F v = ((SimMovement *)tgt.target)->getLinearVelocity();
      bool ahead = f.x * v.x + f.y * v.y > 0.0f;
      bool front = f.x * e.x + f.y * e.y < 0.0f;
      bool side = v.x * e.x + v.y * e.y < 0.0f;
      if (dist >= 150.0f || ((!ahead || !front) && !side))
      {
         e.normalizef();
         float d = e.x * f.x + e.y * f.y;
         d = d >= 1.0f ? 1.0f : (d <= -1.0f ? -1.0f : d);
         float ang = m_acos(d);
         if (dist <= goal.unk74 && ang > 0.7853982f)
         {
            tgt.unk9d = true;
            self.f24 = 0;
         }
      }
      else if (!tgt.unk9f)
      {
         v.normalizef();
         float L = e.lenf();
         float m = -L;
         e.x = e.x / m;
         e.y = e.y / m;
         e.z = e.z / m;
         float d = e.x * v.x + e.y * v.y;
         d = d > 0.0f ? d : -d;
         d = d < 1.0f ? d : 1.0f;
         float ang = m_acos(d);
         float t = m_sin(ang) * L;
         if (goal.unk74 < t)
         {
            float k = 2.0f * L * d;
            v.x = k * v.x;
            v.y = k * v.y;
            v.z = k * v.z;
            goal.pos44.x = v.x + goal.pos44.x;
            goal.pos44.y = v.y + goal.pos44.y;
            goal.pos44.z = v.z + goal.pos44.z;
         }
         else
         {
            tgt.unk9d = true;
            self.f24 = 0;
            goal.unk68 = tmatHeading((TMat3F *)&((SimMovement *)tgt.target)->getTransform());
            sub_426ca4(true, dt);
         }
      }
      else
      {
         tgt.unk9d = true;
         self.f24 = 0;
         goal.unk68 = tmatHeading((TMat3F *)&((SimMovement *)tgt.target)->getTransform());
      }
   }
L:
   if (!tgt.unk9d)
   {
      Point2F tvel = ((Vehicle *)tgt.target)->vel2();
      float spd = tvel.isZero() ? 0.0f : tvel.len();
      float r = ttg(dist) > 0.0f ? ttg(dist) : -ttg(dist);
      if (man.maneuver == 3 || man.maneuver == 4)
         self.f24 = 1.0f;
      else if (r <= 1.0f)
      {
         float a = spd <= self.f3c ? self.f3c : spd;
         a = a * self.f38;
         float b = self.f18 <= a ? a : self.f18;
         if (b <= 1.0f)
         {
            if (a < self.f18)
               a = self.f18;
         }
         else
            a = 1.0f;
         self.f24 = a;
      }
      else
         self.f24 = (dist / dt) * self.f38;
      if (avoid.unkA4 == 0 && (!nearZero(spd) || (!fl194.unk196 && goal.unk74 < dist)))
         avoid.unkA4 = 1;
      float c = self.f24 <= 1.0f ? self.f24 : 1.0f;
      if (0.0f <= c)
         c = self.f24 <= 1.0f ? self.f24 : 1.0f;
      else
         c = 0.0f;
      self.f24 = c;
   }
   self.f34 = -self.f24;
}
// STATE (aiman10, 2026-12-02): DRAFT, NOT swapped. 50.9% strict try_func.py (2620 B against retail 2412 B, 710 insns against 678), 69.7% funcdiff -s. Matched so far: the pointer locals
// `tt` / `vt` (retail keeps the target's transform in [ebp-4] and the pilot's in esi), the `unk90 != 0` branch order (the unk90 == 0 copy is placed last), the
// `(g -= vt->p).lenf()` chain. Open: (1) retail spills the reference to vt->p ([ebp-0x48]) and keeps edi = &goal.pos44 for the copy; ours holds the reference in edi;
// (2) the BitSet32 type test of the target: retail copies through a pointer local and a value local and tests `test dh, 2` on a register, ours tests the byte in memory
// (`!(ty & 0x200)`, `!ty.test(0x200)`, `(ty & 0x200) == 0` all the same); (3) the first part of the function was not compared beyond the first hunks: the later hunks (the
// dot-product booleans stored as bytes [ebp-0x59..-0x5b], the acos/sin sections, the f24 clamp chain) were not iterated: NOT WORKED beyond the first 0x300 bytes.
