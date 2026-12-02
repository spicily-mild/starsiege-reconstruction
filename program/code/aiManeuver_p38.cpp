// Reconstruction (partial file p38 of the AI pilot maneuver file, Starsiege-only; retail 1.000 0x427d30, 648 B). Names are GUESSES (0.2).
// Called by the steering steps 0x4270b8 / 0x42752c when the goal is blocked: fans two probe rays out to the left and right of the heading, starting at
// 0.17453292 rad (10 degrees) and widening by the same step (0x427fb0) up to 17 times each (0x11); each ray is tested by 0x427ca0 (probe 500 units
// out at that angle). A probe that hits nothing ends the search: the goal point is set from the last obstacle that side (or the first nearest hit
// when none) by 0x427948. A type-2 object hit twice, more than 48 (left) / 96 (right) time units apart, is taken at once. When all 17 pairs hit
// something the pilot stops (0x4294b8(6, false)) after copying the definition's +0x80 into goal.unk54 and clearing unk00 / unk04.
// Records: the stack holds two 0x44-byte NavProbe records (angle, ray, hit flag, type-2 flag, its time, nearest hit copied with rep movsd).
#include "aiManeuver_p.h"

void Navigator::sub_427d30()
{
   NavProbe l, r;
   NavRay out;
   NavHit h;
   l.angle = 0.17453292f;
   l.seen = false;
   l.hit = false;
   l.tSeen = 0.0f;
   l.ray.start.set(-self.unk10f * 0.5f, 0.0f, st100.unk16c);
   r.angle = -0.17453292f;
   r.seen = false;
   r.hit = false;
   r.tSeen = 0.0f;
   r.ray.start.set(self.unk10f * 0.5f, 0.0f, st100.unk16c);
   int i = 0;
   do
   {
      if (!sub_427ca0(&l.ray, &h, l.angle, &out))
      {
         sub_427948(l.hit ? l.nearest.obj : st100.ptr104->obj, &out);
         return;
      }
      if (h.obj->getType() & 2)
      {
         if (l.seen && 48.0f < h.t - l.tSeen)
         {
            sub_427948(h.obj, &out);
            return;
         }
         l.seen = true;
         l.tSeen = h.t;
      }
      l.nearest = h;
      l.hit = true;
      l.angle = 0.17453292f + l.angle;
      if (!sub_427ca0(&r.ray, &h, r.angle, &out))
      {
         sub_427948(r.hit ? r.nearest.obj : st100.ptr104->obj, &out);
         return;
      }
      if (h.obj->getType() & 2)
      {
         if (r.seen && 96.0f < h.t - r.tSeen)
         {
            sub_427948(h.obj, &out);
            return;
         }
         r.seen = true;
         r.tSeen = h.t;
      }
      r.nearest = h;
      r.hit = true;
      r.angle = r.angle - 0.17453292f;
      i++;
   } while (i < 17);
   avoid.unkC4 = ((Obj44View *)self.vehicle)->p44->f80;
   unk00 = 0;
   unk04 = 0;
   sub_4294b8(6, false);
}
