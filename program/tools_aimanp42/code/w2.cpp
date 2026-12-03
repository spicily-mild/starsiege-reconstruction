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
   const Point3F &vp = vt->p;
   float dist = (g -= vp).lenf();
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
      vt->getRow(1, &f);
      Point3F v = ((SimMovement *)tgt.target)->getLinearVelocity();
      bool ahead = f.x * v.x + f.y * v.y > 0.0f;
      bool front = f.x * e.x + f.y * e.y < 0.0f;
      bool side = v.x * e.x + v.y * e.y < 0.0f;
      if (dist < 150.0f && ((ahead && front) || side))
      {
         if (tgt.unk9f)
         {
            tgt.unk9d = true;
            self.f24 = 0;
            goal.unk68 = tmatHeading((TMat3F *)&((SimMovement *)tgt.target)->getTransform());
         }
         else
         {
            v.normalizef();
            float L = e.lenf();
            float m = -L;
            e.x /= m;
            e.y /= m;
            e.z /= m;
            float d = e.x * v.x + e.y * v.y;
            d = d > 0.0f ? d : -d;
            d = d < 1.0f ? d : 1.0f;
            float t = m_sin(m_acos(d)) * L;
            if (t <= goal.unk74)
            {
               tgt.unk9d = true;
               self.f24 = 0;
               goal.unk68 = tmatHeading((TMat3F *)&((SimMovement *)tgt.target)->getTransform());
               sub_426ca4(true, dt);
            }
            else
            {
               float k = 2.0f * L * d;
               v.x = k * v.x;
               v.y = k * v.y;
               v.z = k * v.z;
               goal.pos44 += v;
            }
         }
      }
      else
      {
         e.normalizef();
         float d = e.x * f.x + e.y * f.y;
         float ang = m_acos(d >= 1.0f ? 1.0f : (d <= -1.0f ? -1.0f : d));
         if (dist <= goal.unk74 && ang > 0.7853982f)
         {
            tgt.unk9d = true;
            self.f24 = 0;
         }
      }
   }
L:
   if (!tgt.unk9d)
   {
      const Point3F &lv = ((Vehicle *)tgt.target)->getLinearVelocity();
      Point2F tvel = Point2F(lv.x, lv.y);
      float spd;
      if (lv.x == 0.0f && lv.y == 0.0f)
         spd = 0.0f;
      else
         spd = tvel.len();
      float r = ttg(dist) > 0.0f ? ttg(dist) : -ttg(dist);
      if (man.maneuver == 3 || man.maneuver == 4)
         self.f24 = 1.0f;
      else if (r > 1.0f)
         self.f24 = (dist / dt) * self.f38;
      else
      {
         float a = (spd > self.f3c ? spd : self.f3c) * self.f38;
         self.f24 = (self.f18 > a ? self.f18 : a) > 1.0f ? 1.0f : (self.f18 > a ? self.f18 : a);
      }
      if (avoid.unkA4 == 0 && (!nearZero(spd) || (!fl194.unk196 && dist > goal.unk74)))
         avoid.unkA4 = 1;
      self.f24 = (1.0f < self.f24 ? 1.0f : self.f24) < 0.0f ? 0.0f : (1.0f < self.f24 ? 1.0f : self.f24);
   }
   self.f34 = -self.f24;
}
// STATE (aiman11, 2026-12-02): DRAFT, NOT swapped. 95.0% strict try_func.py (2408 B against retail 2412 B; 676 insns against 678; the 4 B are the literal-pool pad
// after ret), 95.3% funcdiff -s. Whole function worked region by region. Exact now: everything after the BitSet32 test except the Point2F copy of the target's
// velocity (see 3). Forms found (this function): the end-of-step branches nest as `if (dist < 150 && ((ahead && front) || side)) { if (unk9f) {..} else {..} } else { far case }`
// (the far case last); `m_sin(m_acos(d)) * L` and `m_acos(d >= 1 ? 1 : (d <= -1 ? -1 : d))` with the clamp as the argument expression (a named float adds
// the by-value parameter copy); `t <= goal.unk74` end block first, shift second, `goal.pos44 += v`; `e.x /= m` (fdivr); vt->getRow(1, &f) on the pointer local;
// `const Point3F &lv = target->getLinearVelocity()` first, then `Point2F tvel = Point2F(lv.x, lv.y)` and the zero test on lv.x/lv.y (retail tests the velocity,
// not the copy), `if (zero) spd = 0.0f; else spd = tvel.len()`; ttg(const float &) = `speed504 != 0 ? dist / speed504 : 9999` re-reading self.vehicle each time;
// the f24 chain `(spd > f3c ? spd : f3c) * f38`, `(f18 > a ? f18 : a) > 1 ? 1 : (...)`, final `1.0f < f24 ? 1.0f : f24` twice with `< 0 ? 0 : x` (constant-first
// operand order decides jb/jae). OPEN (stop rule reached on each; ~12 variants): (1) after the goal point retail keeps edi = &goal.pos44 for the copy and spills the
// reference to vt->p ([ebp-0x48], reloaded for each component); ours holds vt->p in edi. Tried: pointer local `vp`, `Point3F &gp`, gp declared before/after, by-value
// helper `sub3(b, a)`, `(goal.pos44 - vt->p).lenf()`, `g -= *vp`: none gives it (the helper gives 96.8% -s but 76% strict: slots move). (2) the BitSet32 type test of the
// target (0x4297a1): retail takes a pointer to the target's `type` (stored [ebp-0x4c]), reloads it, copies the word to [ebp-0x50] and tests `dh, 2`; ours tests the byte
// in memory. `type` is protected in SimObject: a pointer to it cannot be written here; getType() inline variants (named local, direct, .test) all give the memory test.
// (3) tgt.f4f4 read (0x4297df): retail loads straight from the target pointer, ours spills the pointer first (`mov [ebp-0x50], edx`).
// The frame size (0xf4 retail, 0xf4 here after the first region) matches.
