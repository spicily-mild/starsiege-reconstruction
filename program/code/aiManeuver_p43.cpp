// Reconstruction (partial file p43 of the AI pilot maneuver file, Starsiege-only; retail 1.000 0x42d16c, 1324 B). Name and meaning are GUESSES (0.2).
// The steering of the ZigZag order (GUESS 0.3: 0x42d834 sets fl194.unk197 and clears st17c.f17c; avoid mode 2 / unkAc == 2 calls it): st17c.f17c is a side
// (0 none, 1 and 2 the two sides of the line to the goal), p180 the planar unit direction to the goal, p188 the point it was taken at, unk190 a distance
// set by 0x42d0e0. Called with unk04 (the turn rate) nearly 0 or a side already chosen. Picks the side from the sign of the dot product of the vehicle's
// perpendicular (-fwd.y, fwd.x) with the direction to the goal (no side when it is below 1e-6); when the vehicle has left the line by more than unk190
// the side flips and 0x42d0e0 is asked again; the turn rate is then +1 / -1 by side (0 once the heading is within 30 degrees and the side is current).
#include "aiManeuver_p.h"
#include <m_dot.h>
#include <m_trig.h>

// GUESS: the planar part of a Point3F, returned by value (retail copies the pair through a return temporary at every use)
static inline Point2F xy(const Point3F &p) { return Point2F(p.x, p.y); }
static inline Point2F &sub2(const Point2F &b, Point2F a) { return a -= b; }   // GUESS shape: retail evaluates the reference first, copies the by-value operand, then the length reads the result
static inline float clampUnit(float v) { return v >= 1.0f ? 1.0f : (v <= -1.0f ? -1.0f : v); }   // GUESS (m_clamp-like inline)
static inline bool nearZero(float v) { return v * v < 1e-12f; }

void Navigator::sub_42d16c()
{
   if (st17c.f17c == 0)
   {
      if ((unk04 > 0.0f ? unk04 : -unk04) > 0.1f)
         return;
   }
   if (goal.unk64 < 1.0f)
   {
      st17c.f17c = 0;
      return;
   }
   Point2F pos = xy(self.vehicle->getTransform().p);
   Point3F r;
   self.vehicle->getTransform().getRow(1, &r);
   Point2F fwd = xy(r);
   Point2F g = goalXY();
   g -= pos;
   g.normalize();
   if (st17c.f17c == 0)
   {
      st17c.p188 = pos;
      st17c.p180 = g;
      st17c.f17c = 1;
      if (!sub_42d0e0())
      {
         st17c.f17c = 0;
         return;
      }
   }
   else if (avoid.unkAc == 2)
   {
      st17c.p180(goal.pos44.x, goal.pos44.y);
      st17c.p180 -= st17c.p188;
      st17c.p180.normalize();
   }
   Point2F perp = Point2F(-fwd.y, fwd.x);
   float d = m_dot(perp, st17c.p180);
   int side;
   if (nearZero(d))
      side = 0;
   else
   {
      side = 1;
      if (d >= 0.0f)
         side++;
   }
   if (side == st17c.f17c)
   {
      float c = clampUnit(m_dot(fwd, st17c.p180));
      float dist = sub2(st17c.p188, pos).len() * c;
      if (dist >= st17c.unk190)
      {
         st17c.f17c = st17c.f17c == 1 ? 2 : 1;
         st17c.p188 = pos;
         st17c.p180 = g;
         if (!sub_42d0e0())
         {
            st17c.f17c = 0;
            return;
         }
      }
   }
   float c = clampUnit(m_dot(g, fwd));
   if (c <= 0.0f)
   {
      st17c.f17c = 0;
      unk04 = 0;
      return;
   }
   if (m_acos(c) < 0.5235988f || side != st17c.f17c)
      unk04 = st17c.f17c == 1 ? 1.0f : -1.0f;
   else
      unk04 = 0;
}
// STATE (aiman10, 2026-12-02): EXACT, strict try_func.py SAME-SHAPE 1324 B (swap_preflight PASS). Forms that decided it (all GUESS spellings of one 1999 inline set):
// positions are copied through Point2F-returning inlines (xy(Point3F&), Navigator::goalXY()); `st17c.p180(x, y)` (Point2F::operator()(float, float)) stores the goal
// without the second temporary that `p180 = goalXY()` gives; clampUnit(m_dot(..)) puts the dot in [esp+0x7c] and the clamped value in [esp+0x74]; the distance
// is `sub2(b, a)` = a function taking the reference FIRST and the by-value operand second and returning `a -= b` as a reference (the compiler evaluates the
// reference first, as retail, and `.len()` then reads the result through m_hyp's own by-value parameters: one copy, not two); 0.5235988f (30 degrees) is
// retail's 3f060a92. No variant was spent on the turn rate: this function has no turnLimit() site.
