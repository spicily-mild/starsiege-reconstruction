// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x444824 unpackUpdate (1108 B), slot 26; DIFF at the stop rule: retail reads the fourth fired-bit flag with a different register shape and keeps one more 4 B local, and ends with a load/test of [this+0x44] the source shows nothing for; packUpdate 0x444538 is exact and sits in turret_w7_p3.cpp). Names are GUESSES (turret_w7_p.h).
// Twin of the Flyer/Herc net code (flyer_vi3.cpp / flyer_vi4.cpp for the 16 bit turn fractions). Mask bits: 0x2000000 (a flag the receiver uses to clear the weapon
// array), 0x80000000 (initial: the definition id, and the mask 0x1f00000 is set), 0x100000 weapon ids, 0x1000000 ammo, 0x200000 fired bits (4), 0x400000 two angles, 0x800000 a byte at +0xfe0.
#include "turret_w7_p.h"
#include "bitstream.h"
#include "streamio.h"

// 0x444824
void Turret::unpackUpdate(Net::GhostManager *gm, BitStream *stream)
{
   bool clear = false;
   if (stream->readFlag())
   {
      if (weapons)
         weapons->clearAll();
      clear = true;
   }
   StaticShape::unpackUpdate(gm, stream);
   if (stream->readFlag())
      ((StreamIO *)stream)->read(4, &defId);
   if (clear)
      sub_4431b0();
   if (stream->readFlag())
      weapons->readIds(stream);
   if (stream->readFlag())
      weapons->readAmmo(stream);
   if (stream->readFlag())
   {
      firedMask = 0;
      if (stream->readFlag())
         firedMask |= 1;
      if (stream->readFlag())
         firedMask |= 2;
      if (stream->readFlag())
         firedMask |= 4;
      if (stream->readFlag())
         firedMask |= 8;
   }
   if (stream->readFlag())
   {
      int i = stream->readInt(16);
      angA = (float)((double)(1.0L / 65534.0L * i) * 6.283185307179586 - 3.14159265358979323846);
      i = stream->readInt(16);
      angB = (float)((double)(1.0L / 65534.0L * i) * 6.283185307179586 - 3.14159265358979323846);
   }
   if (stream->readFlag())
   {
      bool b = 0;
      stream->readBits(8, &b);
      if (b != flagFE0)
      {
         orderFlags.set(0x10, b);
         orderFlags.set(0x20, !b);
         flagFE0 = b;
      }
   }
}
