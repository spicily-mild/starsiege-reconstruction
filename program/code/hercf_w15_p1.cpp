// Reconstruction (partial file of the Herc float file 1 head; retail 1.000 0x49ab04, 668 B). Names GUESSES (0.3).
// Herc::reset: clear the state (called by both constructors; the last step is recalcMass). The Tank twin is Tank::reset (tank_p1.cpp 0x42ea8c);
// differences: the five memsets (+0xcec, +0xbf0, +0xb38, +0xb6c, +0x220), the int -1 at +0xd18 and the byte at +0xc30 (padding in herc_p.h, seen
// through the views of hercf_w15_p.h), the state block +0xc50 (0x7c bytes) cleared after setTransform.
#include "hercf_w15_p.h"
#include <string.h>

void Herc::reset()
{
   unk4f0 = unk4f4 = unkCd8 = unk500 = unk9b4 = 0.0f;
   unkCcc = unk4f8 = 0.0f;
   unkCc4 = 0;
   if (axisB)
      ((CamAxis *)axisB)->sub_4843b0(0.0f, 0.25f);
   if (axisA)
      ((CamAxis *)axisA)->sub_4843b0(0.0f, 0.25f);
   unkCe4 = 0;
   unk504 = 0;
   memset(((HercF15 *)this)->zv()->zCec, 0, 0x30);
   memset(((HercF15 *)this)->zv()->zBf0, 0, 0x40);
   memset(((HercF15 *)this)->zv()->zB38, 0, 0x34);
   memset(((HercF15 *)this)->zv()->zB6c, 0, 0x54);
   memset(((HercF15 *)this)->zv()->z220, 0, 0x14);
   ((HercF15 *)this)->dv()->dustKind = -1;
   ((HercF15 *)this)->rv()->flagC30 = 0;
   part69c = 0;
   unk4f0 = 0;
   unkCd4 = 0;
   unk4f4 = 0;
   TMat3F tm;
   tm.identity();
   setTransform(tm);
   memset(((HercF15 *)this)->zv()->zC50, 0, 0x7c);
   unkC50 = unkC54 = unkC58 = 2;
   stepDelta = 0;
   unkCd8 = unk500 = unk9b4 = ((HercF15 *)this)->rv()->fCe4 = 0.0f;
   ((HercF15 *)this)->rv()->fCdc = ((HercF15 *)this)->rv()->fCe0 = ((HercF15 *)this)->rv()->fCd0 = 0.0f;
   unk9b0 = unk9ac = 1.0f;
   weapons = new WeaponArray;
   if (def)
   {
      WeaponList wl;
      wl.count = def->numBytes;
      unsigned char *d;
      unsigned char *sp;
      int i;
      for (i = 0, d = wl.ids, sp = def->bytes; i < wl.count; i++, d++, sp++)
         *d = *sp;
      weapons->setSelection(&wl);
      short *q = slotCopy;
      for (int i = 0; i < def->numSlots; i++)
         *q++ = def->slots[i];
   }
   watchA.reset();
   watchB.reset();
   recalcMass();
}
