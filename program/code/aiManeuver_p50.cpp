// Reconstruction (partial file p50 of the AI pilot maneuver file, Starsiege-only): retail 0x42d078-0x42d7ec, the four former parts p24 (maneuverName
// 0x42d078), p14 (0x42d0e0), p43 (0x42d16c) and p25 (0x42d698 speedModeName, 0x42d6c8 debugDump) in address order. They had to merge: p24's
// literals end at 0x6b8fe9 inside a dword whose rest is p25's (tables/blockers.csv). Each former part's own comment follows its marker. Names are GUESSES.
#include "aiManeuver_p.h"
#include <m_random.h>
#include <m_dot.h>
#include <m_trig.h>
#include <console.h>

// ---- was aiManeuver_p24.cpp (merged 2026-12-02 by the lead: one part 0x42d078-0x42d7ec, the blockers row of p24) ----
// Reconstruction (partial file p24 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): maneuverName 0x42d078 (retail 0x42d078-0x42d0e0).
// Read aiManeuver.cpp for the file bounds. Names are GUESSES (0.4). Evidence: the jump table 0x42d08a (ids 0..7) and the strings No Maneuver (0),
// StraightIn, Snipe, Ram, Strafe, Flank, Circle, Formation (7), "?" above 7.

// 0x42d078
const char *Navigator::maneuverName()
{
   switch (man.maneuver)
   {
      case 1: return "StraightIn";
      case 2: return "Snipe";
      case 3: return "Ram";
      case 4: return "Strafe";
      case 5: return "Flank";
      case 6: return "Circle";
      case 7: return "Formation";
      case 0: return "No Maneuver";
      default: return "?";
   }
}
// ---- was aiManeuver_p14.cpp (merged 2026-12-02 by the lead: one part 0x42d078-0x42d7ec, the blockers row of p24) ----
// Reconstruction (partial file p14 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): retail 0x42d0e0-0x42d16c, 0x42d0e0. GUESS names 0.2.

extern Random aiRandom;   // retail 0x71e078 (the file's generator, default seed 0x8377; its static initialiser is 0x42d8c0, GUESS name)

// 0x42d0e0 (GUESS: pick a random delay (up to 60, or 0.3 * unk64 when that is at most 200) into unk190; false when the range is 0)
bool Navigator::sub_42d0e0()
{
   int n = (int)(goal.unk64 > 200.0f ? 60.0f : (float)(int)(goal.unk64 * 0.3f));
   if (n == 0)
      return false;
   st17c.unk190 = aiRandom.getFloat((float)n);
   return true;
}
// ---- was aiManeuver_p43.cpp (merged 2026-12-02 by the lead: one part 0x42d078-0x42d7ec, the blockers row of p24) ----
// Reconstruction (partial file p43 of the AI pilot maneuver file, Starsiege-only; retail 1.000 0x42d16c, 1324 B). Name and meaning are GUESSES (0.2).
// The steering of the ZigZag order (GUESS 0.3: 0x42d834 sets fl194.unk197 and clears st17c.f17c; avoid mode 2 / unkAc == 2 calls it): st17c.f17c is a side
// (0 none, 1 and 2 the two sides of the line to the goal), p180 the planar unit direction to the goal, p188 the point it was taken at, unk190 a distance
// set by 0x42d0e0. Called with unk04 (the turn rate) nearly 0 or a side already chosen. Picks the side from the sign of the dot product of the vehicle's
// perpendicular (-fwd.y, fwd.x) with the direction to the goal (no side when it is below 1e-6); when the vehicle has left the line by more than unk190
// the side flips and 0x42d0e0 is asked again; the turn rate is then +1 / -1 by side (0 once the heading is within 30 degrees and the side is current).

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
// ---- was aiManeuver_p25.cpp (merged 2026-12-02 by the lead: one part 0x42d078-0x42d7ec, the blockers row of p24) ----
// Reconstruction (partial file p25 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): speedModeName 0x42d698 and debugDump 0x42d6c8
// (retail 0x42d698-0x42d7ec; the 0x42d7ec-0x42d800 float literals are its constants). Read aiManeuver.cpp for the file bounds. Names are GUESSES.
// Evidence: strings Low/Medium/High/Custom/? at +0x54 (0x42d698 is a 5-way switch returning them), the format strings
// "Absolute, %s, throttle:%f, target Speed:%f, actual speed:%f" and "%s: %s, state=%c" (printf order read from the pushes: the
// maneuver name/speed name first, then the target's name string at +4, then the state letter 'A'+byte[+0xe8]); the selector is +0xac (1, 2).

// 0x42d698
const char *Navigator::speedModeName()
{
   switch (goal.unk54)
   {
      case 0: return "Low";
      case 1: return "Medium";
      case 2: return "High";
      case 3: return "Custom";
      default: return "?";
   }
}

// 0x42d6c8
void Navigator::debugDump()
{
   switch (avoid.unkAc)
   {
      case 1:
      {
         Console->printf("Absolute, %s, throttle:%f, target Speed:%f, actual speed:%f", speedModeName(), (double)unk00,
                         (double)(targetSpeed() * unk00),
                         (double)self.vehicle->getLinearVelocity().len());
         break;
      }
      case 2:
         Console->printf("%s: %s, state=%c", maneuverName(), tgt.target->getName(), (char)man.unkE8 + 0x41);
         break;
   }
}
