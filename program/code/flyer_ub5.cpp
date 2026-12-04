// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x43ab68: a __stdcall float helper). Names are GUESSES (see flyer_ub.h).
#include "code/flyer_ub.h"
#include <math.h>

// 0x43ab68 (GUESS name 0.2; a __stdcall function that is not a Flyer member, like tank_p4.cpp's sub_43329c: the larger magnitude of two floats,
// compared by their squares; retail calls the RTL fabs (0x6adbfc) on the winner)
float __stdcall flyerMaxAbs(float a, float b)
{
   if (b * b > a * a)
      return fabs(b);
   return fabs(a);
}
