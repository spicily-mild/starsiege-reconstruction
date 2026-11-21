// Reconstruction (partial file of the middle of the Tank sources, Starsiege-only; retail 1.000 0x430eac-0x431064: sub_430eac and sub_430f70 (the turret controls)). A contiguous run of the exact
// functions of tank_p2.cpp (read that file for the bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"
#include <string.h>

// 0x430eac (GUESS 0.2): the turn that eases the turret back when the turn control is released (the degree-size test ends the easing)
float Tank::sub_430eac()
{
   if ((unkC88 > 0.0f ? unkC88 : -unkC88) < 0.017453292f)
   {
      flagC3c = 0;
      return 0.0f;
   }
   float rate = -unkC88 / stepDelta;
   float lim = def->aimRate;
   if ((rate > 0.0f ? rate : -rate) > lim)
   {
      if (unkC88 > 0.0f)
         return -lim * stepDelta;
      return lim * stepDelta;
   }
   return -unkC88;
}

// 0x430f70 (GUESS 0.2): the turret controls: the pitch target from the pitch axis, the turn target from the turn axis (wrapped to +-pi)
void Tank::sub_430f70()
{
   Axis *a = axisD;
   unkCb0 = a->get() * a->scale * v450.x;
   Axis *b = axisC;
   float d = b->get() * b->scale;
   if (flagC3c)
   {
      if (d == unkC44)
         d = sub_430eac();
      else
         flagC3c = 0;
   }
   if (d != 0.0f)
   {
      axisC->clear();
      float c = unkC88 + d;
      if (c > 3.14159265358979323846)
         c -= 6.2831855f;
      else if (c < -3.14159265358979323846)
         c = 6.2831855f + c;
      unkCb4 = c;
      flagCac = 1;
   }
}
