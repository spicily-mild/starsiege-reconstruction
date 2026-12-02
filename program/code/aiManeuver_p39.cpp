// Reconstruction (partial file p39 of the AI pilot maneuver file, Starsiege-only; retail 1.000 0x427fb8, 1712 B, register call: eax = vehicle a, edx = vehicle b,
// no Navigator this). Name and meaning are GUESSES (0.2): "will vehicle a's path meet vehicle b's within reach", a planar (x, y) prediction.
// Called once, by 0x428668 (the probe test), with the pilot's own vehicle and the vehicle a probe ray hit. Reads both vehicles' planar position
// (transform p, +0xbc/+0xc0) and planar velocity (+0x194/+0x198). When the velocities are nearly parallel (dot of the two small, product under 1e-12) the answer is no.
// Moving apart-or-along (dot of the two velocities > 0 and above the unit-length test): time t = distance / |va|, vb - va times t, and yes when the
// predicted gap is under twice the definition's +0x54 (a radius, GUESS). Otherwise the angle between the headings (acos of the clamped dot of the unit vectors,
// negated) decides: under 20 degrees (0.349066) yes; else a closing-distance estimate with sin of that angle.
// STATE (aiman8, 2026-12-02): 88.7% strict funcdiff -s (1796 B against retail 1712 B), 93.7% -S; NOT swapped. Matches: the four copies through return temporaries
// (Vehicle::pos2 / vel2 members, direct [ebx+0xbc] loads), `nearZero(c)` (setb/and/test), the m_dot argument order, `fst / fstp st(0)` of `Point2F r = a; return r -= b;`,
// `r.angle -= c` const-first forms. Open: retail copies a Point2F-returning temp ONCE into m_hyp's by-value parameters ([0x48] -> [0x50], then fmul [0x50]) while ours
// copies twice (return temp, then parameters); the chain (vb - va) * t + pb - pa is retail's by-value copy [0x70] of e with t at [0x78] (d.x = s * d.x, then pb.x + d.x in place)
// and ours does not reproduce its frame; the `t*t < 1e-12` test is a direct jb in retail (ours jae over a return block). Tried: named d, sub2 helper in three spellings, lerp2 helper.
#include "aiManeuver_p.h"
#include <m_dist.h>
#include <m_dot.h>
#include <m_trig.h>

static inline bool nearZero(float v) { return v * v < 1e-12f; }

static inline Point2F sub2(const Point2F &a, const Point2F &b) { Point2F r = a; return r -= b; }

// GUESS: retail runs e * t + pb on a by-value copy of e (constant-first multiplies) and hands the copy on by reference
static inline Point2F lerp2(Point2F d, float s, const Point2F &b) { d.x = s * d.x; d.y = s * d.y; d.x = b.x + d.x; d.y = b.y + d.y; return d; }

bool sub_427fb8(Vehicle *a, Vehicle *b)
{
   Point2F pa = a->pos2();
   Point2F pb = b->pos2();
   Point2F va = a->vel2();
   Point2F vb = b->vel2();
   float c = m_dot(va, vb);
   if (nearZero(c))
      return false;
   if (c > 0.0f)
   {
      float t = sub2(pa, pb).len() / va.len();
      if (t * t < 1e-12f)
         return false;
      Point2F e = vb;
      e -= va;
      return sub2(lerp2(e, t, pb), pa).len() < 2.0f * a->def->unk54;
   }
   Point2F na = va;
   na.normalize();
   Point2F nb = vb;
   nb.normalize();
   float x = m_dot(na, nb);
   x = -(x >= 1.0f ? 1.0f : (x <= -1.0f ? -1.0f : x));
   float ang = m_acos(x);
   if (ang < 0.349066f)
      return true;
   float s = 2.0f * a->def->unk54 / m_sin(ang);
   float tt = s / x;
   Point2F f = pa;
   f -= pb;
   float k = (f.len() - s) / va.len();
   Point2F g = vb;
   g *= k;
   return g.len() < tt;
}
