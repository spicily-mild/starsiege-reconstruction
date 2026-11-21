// Reconstruction (partial file of the tail of the third Tank file, Starsiege-only; retail 1.000 0x436804-0x436914: slot 73 writePacketControlled). A contiguous run of the functions of
// tank_p3.cpp (read that file for the bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"
#include "bitstream.h"
#include "streamio.h"
#include "console.h"
#include <lzhstrm.h>
#include <stdlib.h>

// 0x436804 (vtable slot 73, GUESS name 0.4: the twin of readPacketControlled): writes the controlled-vehicle packet data. After the Vehicle part,
// the aim (x) and turn (z) angles are quantised to 10 bits; a flag says whether they differ from the values sent last.
void Tank::writePacketControlled(BitStream *stream)
{
   Vehicle::writePacketControlled(stream);
   if (flags5d8.test(0x10))
      stream->writeFlag(false);
   else
   {
      IntPair p;
      p.x = (int)((aimVec.x + v450.x) / (2.0f * v450.x) * 1022.0f + 0.5f);
      p.y = (int)((unkC88 + 3.14159265358979323846) * (1.0L / 6.283185307179586) * 1022.0f + 0.5f);
      if (stream->writeFlag(!(p.x == ctl.lastAim.x && p.y == ctl.lastAim.y)))
      {
         ctl.lastAim = p;
         stream->writeInt(p.x, 10);
         stream->writeInt(p.y, 10);
      }
   }
}

