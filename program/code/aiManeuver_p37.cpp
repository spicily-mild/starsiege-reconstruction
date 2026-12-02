// Reconstruction (partial file p37 of the AI pilot maneuver file, Starsiege-only; retail 1.000 0x427948, 856 B, plain ret, no ebp frame). Names are GUESSES (0.2).
// Called by 0x427d30 for each probe ray (NavRay: start, end p) and the object it hits (a SimContainer: type at +0x48, bounding box fMin/fMax at +0x70/+0x7c):
// picks the goal point on the ray, goal.pos58 (a type-2 object: 40 units along the ray; any other: the point of the ray nearest the box centre, moved on
// by the box radius), switches to goal mode (goal.unk50 = true, avoid.unkB5 = true) and then, depending on whether the goal lies ahead of the
// vehicle's forward vector (negated when reversing), calls 0x4294b8(1 or 2, true) and 0x4267e8 in the order retail has.
// Read aiManeuver.cpp for the file bounds and the evidence.
// STATE (aiman7, 2026-12-02): 93.7% strict try_func.py (852 B, 254 insns, same size), 99.6% -S. ONLY difference: the register of the two parameters,
// retail esi = obj (edx) and edi = ray (ecx), ours the other way round (the allocator ranks ray above obj; all slots, call targets and operand
// orders agree). Tried: permuter (37+104+109 candidates, none moves it), `d *= s` as an inline with a by-value parameter (60%: extra slot; open
// `d.x = s * d.x` is retail's), `(goal.pos58 = d) += ray->start` (same). Counts as `functional` only if the lead's rule accepts a prologue-order difference.
#include "aiManeuver_p.h"
#include <m_dist.h>

void Navigator::sub_427948(SimContainer *obj, NavRay *ray)
{
   Point3F d;
   if (obj->getType() & 2)
   {
      d = ray->p;
      d -= ray->start;
      d.normalizef();
      d *= 40.0f;
   }
   else
   {
      Point3F center = obj->getBoxCenter();
      Point3F e = obj->getBoundingBox().fMax;
      e -= obj->getBoundingBox().fMin;
      float r = e.len() * 0.5f;
      Point3F f = center;
      f -= ray->start;
      Point3F g = ray->p;
      g -= ray->start;
      float L = g.len();
      float t = m_dot(g, f) / L + r;
      d = g;
      float s = t / L;
      d.x = s * d.x;
      d.y = s * d.y;
      d.z = s * d.z;
   }
   (goal.pos58 = d) += ray->start;
   Point3F a;
   self.vehicle->getTransform().getRow(1, &a);
   if (avoid.unkBC)
   {
      a.x = -1.0f * a.x;
      a.y = -1.0f * a.y;
      a.z = -1.0f * a.z;
   }
   avoid.unkB5 = true;
   if (goal.unk50 || m_dot(d, a) < 0.0f)
   {
      goal.unk50 = true;
      sub_4267e8();
      sub_4294b8(1, true);
   }
   else
   {
      goal.unk50 = true;
      sub_4294b8(2, true);
      sub_4267e8();
   }
}
