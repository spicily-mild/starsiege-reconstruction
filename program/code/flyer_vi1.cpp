// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x4409dc: packUpdate, 852 B). Copy of the Tank twin (tank_p3.cpp packUpdate 0x435b7c)
// with the Flyer's six 16-bit values and the flag at +0xd5c. Names GUESSES (0.2-0.3), see flyer_vi.h.
#include "code/flyer_vi.h"
#include "bitstream.h"

// 0x4409dc (vtable slot 25, retail name packUpdate)
DWORD Flyer::packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream)
{
   DWORD ret = Vehicle::packUpdate(gm, mask, stream);
   if ((mask & 1) && isFlag4())
   {
      stream->writeInt(curA.x, 16);
      stream->writeInt(curA.y, 16);
      stream->writeInt(curA.z, 16);
   }
   if (isFlag4())
   {
      stream->writeFlag(hasNavTarget());
      stream->writeFlag(flagD5c);
      if ((hasNavTarget() || flagD5c) && stream->writeFlag((mask & 0x1000) != 0))
      {
         stream->writeInt(curA.x, 16);
         stream->writeInt(curA.y, 16);
         stream->writeInt(curA.z, 16);
         stream->writeInt(curB.x, 16);
         stream->writeInt(curB.y, 16);
         stream->writeInt(curB.z, 16);
      }
      if (stream->writeFlag(flags5d8.test(0x10)) && stream->writeFlag((mask & 0x20) != 0))
      {
         stream->writeInt(curBd4, 5);
         stream->writeInt(curBd8, 5);
      }
   }
   else
   {
      if (stream->writeFlag((mask & 0x20) != 0))
      {
         stream->writeInt(curBd4, 5);
         stream->writeInt(curBd8, 5);
      }
      if (stream->writeFlag((mask & 0x1000) != 0))
      {
         stream->writeInt(curA.x, 16);
         stream->writeInt(curA.y, 16);
         stream->writeInt(curA.z, 16);
         stream->writeInt(curB.x, 16);
         stream->writeInt(curB.y, 16);
         stream->writeInt(curB.z, 16);
      }
   }
   if (stream->writeFlag((mask & 0x400) != 0))
      pos5dc.sub_490564(stream, (mask & 0x801) != 0);
   if (stream->writeFlag((mask & 0x2000) != 0))
   {
      stream->writeInt(curVel.x, 12);
      stream->writeInt(curVel.y, 12);
      stream->writeInt(curVel.z, 12);
   }
   stream->writeInt(curBac, 10);
   stream->writeInt(mode, 2);
   stream->writeFlag(flagD68);
   flags5d8.clear(2);
   flags5d8.clear(4);
   return ret;
}
