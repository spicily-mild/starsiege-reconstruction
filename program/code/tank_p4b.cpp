// Reconstruction (partial file of the head of the third Tank file, Starsiege-only; retail 1.000 0x4336e8-0x43372c: sub_4336e8). A contiguous run of the exact functions of
// tank_p4.cpp (read that file for the bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"

// 0x4336e8 (GUESS 0.3): hand the vehicle transform to the SimMovement setter by value
void Tank::sub_4336e8()
{
   sub_586878(xform, true);
}
