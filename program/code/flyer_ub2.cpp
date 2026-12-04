// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x4391ac: vtable slot 63). Names are GUESSES (see flyer_rb.h).
#include "code/flyer_ub.h"

// 0x4391ac (slot 63, GUESS name vfunc63 as vehicle_p.h, 0.3): returns the address of a local (0, 0, 1) vector: retail builds it on the stack and
// returns the stack pointer (a defect of the 1999 code; the caller vehicle_p2k.cpp reads ->z at once, 1.0)
void *Flyer::vfunc63()
{
   Point3F up(0.0f, 0.0f, 1.0f);
   return &up;
}
