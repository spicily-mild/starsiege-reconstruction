// Reconstruction (partial file of the Herc sources after the constructor file, Starsiege-only; retail 1.000 0x4a2cf4). A contiguous run of the exact
// functions of herc_p2.cpp (read that file for the bounds and the evidence; all names are GUESSES, see herc_p.h).
#include "herc_p.h"
#include <string.h>
#include <m_mul.h>
#include "console.h"
#include "bitstream.h"
#include "streamio.h"
#include <lzhstrm.h>
#include <stdlib.h>

// 0x4a2cf4 (SimMovement vtable slot 53, addForce; Tank twin 0x432a88): forces of kind 1 are strengthened by 2.5
bool Herc::addForce(int ftype, const Point3F &vector, bool ignoreMass)
{
   Point3F v = vector;
   if (ftype == 1)
   {
      v.x = 2.5f * v.x;
      v.y = 2.5f * v.y;
      v.z = 2.5f * v.z;
   }
   return SimMovement::addForce(ftype, v, ignoreMass);
}
