// Reconstruction (partial file of the Herc sources after the constructor file, Starsiege-only; retail 1.000 0x4a464c). A contiguous run of the exact
// functions of herc_p2.cpp (read that file for the bounds and the evidence; all names are GUESSES, see herc_p.h).
#include "herc_p.h"
#include <string.h>
#include <m_mul.h>
#include "console.h"
#include "bitstream.h"
#include "streamio.h"
#include <lzhstrm.h>
#include <stdlib.h>

// 0x4a464c (vtable slot 73, GUESS name 0.4; Tank twin 0x436804): writes the controlled-vehicle packet data: after the Vehicle part the aim
// (x and z) is quantised to 10 bits each; a flag says whether it differs from the values sent last
void Herc::writePacketControlled(BitStream *stream)
{
   Vehicle::writePacketControlled(stream);
   IntPair p;
   p.x = (int)((aimVec.x + v450.x) / (2.0f * v450.x) * 1022.0f + 0.5f);
   p.y = (int)((aimVec.z + v450.z) / (2.0f * v450.z) * 1022.0f + 0.5f);
   if (stream->writeFlag(!(p.x == ctl.lastAim.x && p.y == ctl.lastAim.y)))
   {
      ctl.lastAim = p;
      stream->writeInt(p.x, 10);
      stream->writeInt(p.y, 10);
   }
}
