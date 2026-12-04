// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x44181c: writePacketControlled, 1,256 B). Twin of Herc::writePacketControlled (herc_p2f.cpp):
// the Vehicle part, the aim (x and y) as 10 bit values with a "changed" flag, then (when the flag at +0xd5c is clear) the heading euler angles and the
// angular velocity as six 16 bit fractions of a turn, then (when the weapon array fired) the position as three raw floats. Names GUESSES (0.2-0.3).
#include "code/flyer_vi.h"
#include "bitstream.h"
#include "streamio.h"
#include "Weapon.h"

// 0x44181c (vtable slot 73, GUESS name 0.4; twin of readPacketControlled 0x441d04)
void Flyer::writePacketControlled(BitStream *stream)
{
   bool fired = weapons->firedMask;
   Vehicle::writePacketControlled(stream);
   if (flags5d8.test(0x10))
      stream->writeFlag(false);
   else
   {
      IntPair p;
      p.x = (int)((aimVec.x + v450.x) / (2.0f * v450.x) * 1022.0f + 0.5f);
      p.y = (int)((aimVec.y + v450.y) / (2.0f * v450.y) * 1022.0f + 0.5f);
      if (stream->writeFlag(!(p.x == ctl.lastAim.x && p.y == ctl.lastAim.y)))
      {
         ctl.lastAim = p;
         stream->writeInt(p.x, 10);
         stream->writeInt(p.y, 10);
      }
   }
   if (stream->writeFlag(!flagD5c))
   {
      EulerF e;
      e.set(xform);
      float f1 = (e.x + 3.14159265358979323846) * (1.0L / 6.283185307179586);
      stream->writeInt((int)((f1 > 1.0f ? f1 - (int)f1 : f1 < -1.0f ? f1 - ((int)f1 - 1) : f1) * 65534.0f + 0.5f), 16);
      float f2 = (e.y + 3.14159265358979323846) * (1.0L / 6.283185307179586);
      stream->writeInt((int)((f2 > 1.0f ? f2 - (int)f2 : f2 < -1.0f ? f2 - ((int)f2 - 1) : f2) * 65534.0f + 0.5f), 16);
      float f3 = (e.z + 3.14159265358979323846) * (1.0L / 6.283185307179586);
      stream->writeInt((int)((f3 > 1.0f ? f3 - (int)f3 : f3 < -1.0f ? f3 - ((int)f3 - 1) : f3) * 65534.0f + 0.5f), 16);
      float f4 = (aVelocity.x + 3.14159265358979323846) * (1.0L / 6.283185307179586);
      stream->writeInt((int)((f4 > 1.0f ? f4 - (int)f4 : f4 < -1.0f ? f4 - ((int)f4 - 1) : f4) * 65534.0f + 0.5f), 16);
      float f5 = (aVelocity.y + 3.14159265358979323846) * (1.0L / 6.283185307179586);
      stream->writeInt((int)((f5 > 1.0f ? f5 - (int)f5 : f5 < -1.0f ? f5 - ((int)f5 - 1) : f5) * 65534.0f + 0.5f), 16);
      float f6 = (aVelocity.z + 3.14159265358979323846) * (1.0L / 6.283185307179586);
      stream->writeInt((int)((f6 > 1.0f ? f6 - (int)f6 : f6 < -1.0f ? f6 - ((int)f6 - 1) : f6) * 65534.0f + 0.5f), 16);
   }
   if (stream->writeFlag(fired))
   {
      float x = xform.p.x;
      ((StreamIO *)stream)->write(4, &x);
      float y = xform.p.y;
      ((StreamIO *)stream)->write(4, &y);
      float z = xform.p.z;
      ((StreamIO *)stream)->write(4, &z);
   }
}
