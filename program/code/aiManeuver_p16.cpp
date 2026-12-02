// Reconstruction (partial file p16 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): retail 0x42686c-0x426ca4 (exact run of three functions). GUESS names 0.2.
// Read aiManeuver.cpp for the file bounds and the evidence.
#include "aiManeuver_p.h"
#include <m_trig.h>

// 0x42686c (GUESS: *fwd = the vehicle's forward direction in the plane, *toGoal = direction to the goal; returns the angle between them, 0 when the goal is on top of the vehicle)
float Navigator::sub_42686c(Point2F *fwd, Point2F *toGoal)
{
   Point3F row;
   self.vehicle->getTransform().getRow(1, &row);
   fwd->set(row.x, row.y);
   fwd->normalize();
   const Point3F *p = &self.vehicle->getTransform().p;
   Point3F *g = goal.unk50 ? &goal.pos58 : &goal.pos44;
   toGoal->x = g->x - p->x;
   toGoal->y = g->y - p->y;
   if (IsZero(toGoal->len()))
      return 0.0f;
   toGoal->normalize();
   float d = m_dot(*fwd, *toGoal);
   d = d >= 1.0f ? 1.0f : (d <= -1.0f ? -1.0f : d);
   float ang = m_acos(d);
   return ang;
}

// 0x426a54 (GUESS: which side b lies on relative to a: 0 same direction, -1 / 1 left/right, 1 opposite)
float Navigator::sub_426a54(Point2F *a, Point2F *b)
{
   Point2F perp(-b->y, b->x);
   float d = m_dot(perp, *a);
   if (d == 0.0f)
      return (*b == *a) ? 0.0f : 1.0f;
   return d > 0.0f ? -1.0f : 1.0f;
}

// 0x426b60 (GUESS: steering toward the goal: *angle = angle to it (folded behind 100 degrees for a navigator that may reverse),
// *turn = signed turn rate (angle / v, limited to +-lim), *t = time to turn (angle / turn, or v); true when done or limited by v)
// Stack parameters in retail order: v at +0x10, lim at +0xc, angle at +8 (ret 0xc).
bool Navigator::sub_426b60(float *t, float *turn, float v, float lim, float *angle)
{
   Point2F fwd, toGoal;
   *angle = sub_42686c(&fwd, &toGoal);
   if (*angle > 1.7453293f && (self.unk14 || sub_42a30c()))
   {
      avoid.unkBC = true;
      *angle -= 3.1415927f;
   }
   else
      avoid.unkBC = false;
   if ((*angle > 0.0f ? *angle : -*angle) <= 0.017453292f)
   {
      *t = 0.0f;
      *turn = 0.0f;
      return true;
   }
   *turn = sub_426a54(&fwd, &toGoal) * (*angle / v);
   if ((*turn > 0.0f ? *turn : -*turn) > lim)
   {
      float r = *turn;
      *turn = r >= lim ? lim : (-lim >= r ? -lim : r);
      *t = *angle / *turn;
      *t = *t > 0.0f ? *t : -*t;
      return false;
   }
   *t = v;
   return true;
}
