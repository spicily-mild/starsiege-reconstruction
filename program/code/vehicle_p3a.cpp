// Reconstruction (partial file of the Vehicle net/persist file, Starsiege-only; retail 1.000 0x47f204-0x47f4b0: the two control-axis packet functions). A contiguous run of the functions of
// vehicle_p3.cpp (read that file for the bounds and the evidence; all names are GUESSES, see vehicle_p.h). No literals: the constants 0.5 and 0 sit in the code.
#include "vehicle_p.h"
#include "bitstream.h"
#include "netCSDelegate.h"
#include "netGhostManager.h"
#include <math.h>

// 0x47f204 (GUESS name 0.3: writes the three control axes: for each, a flag "|axis| >= 0.5" and, when set, the sign)
void Vehicle::sub_47f204(BitStream *stream)
{
   if (stream->writeFlag(fabs(v648.x) >= 0.5f))
      stream->writeFlag(v648.x > 0.0f);
   if (stream->writeFlag(fabs(v648.y) >= 0.5f))
      stream->writeFlag(v648.y > 0.0f);
   if (stream->writeFlag(fabs(v648.z) >= 0.5f))
      stream->writeFlag(v648.z > 0.0f);
}

// 0x47f2f4 (GUESS name 0.3: the reader of the packet above; each axis is 0, 1 or -1)
void Vehicle::sub_47f2f4(BitStream *stream)
{
   v648.set(0, 0, 0);
   if (stream->readFlag())
      v648.x = (float)(stream->readFlag() ? 1 : -1);
   if (stream->readFlag())
      v648.y = (float)(stream->readFlag() ? 1 : -1);
   if (stream->readFlag())
      v648.z = (float)(stream->readFlag() ? 1 : -1);
}
