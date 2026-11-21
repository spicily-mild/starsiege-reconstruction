// Reconstruction (partial file of the tail of the third Tank file, Starsiege-only; retail 1.000 0x4369e8-0x4369f0: slot 5 getClass). A contiguous run of the functions of
// tank_p3.cpp (read that file for the bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"
#include "bitstream.h"
#include "streamio.h"
#include "console.h"
#include <lzhstrm.h>
#include <stdlib.h>

// 0x4369e8 (slot 5, getClass): the macro IMPLEMENT_PERSISTENT_TAGS(Tank, ...) defines it and the object Tank::t; here the object is in the last part (tank_p3e.cpp)
Persistent::AbstractTaggedClass *Tank::getClass()
{
   return &Tank::t;
}
