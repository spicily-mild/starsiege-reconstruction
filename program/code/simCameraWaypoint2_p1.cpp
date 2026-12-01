// Reconstruction (partial file p1 of the PosCode file, Starsiege-only; retail 1.000 0x490564-0x49061c: PosCode::sub_490564 only, cut from the
// draft simCameraWaypoint2.cpp, 140th). The rest of the file (ctor 0x490884, 0x4908ac, 0x49045c, 0x49061c) is DIFF; see the draft and
// recon/notes/reports/camerawaypoi_2026-12-01.md. Names are GUESSES (posCode_p.h).
#include "simCameraWaypoint2_p.h"

// 0x490564 (GUESS name 0.3): writes x, y (22 bits when full, else the low 14) and z (sign flag + 16 bits, or the escape 0x1ffff + 32 bits)
void PosCode::sub_490564(BitStream *stream, bool full)
{
   int *last = (int *)this;
   if (stream->writeFlag(full))
   {
      stream->writeInt(last[0], 0x16);
      stream->writeInt(last[1], 0x16);
   }
   else
   {
      stream->writeInt(last[0], 0xe);
      stream->writeInt(last[1], 0xe);
   }
   int bits;
   if (!(last[2] < 0x10000 && -last[2] < 0x8000))
   {
      stream->writeInt(0x1ffff, 0x11);
      bits = 0x20;
   }
   else
      bits = 0x10;
   if (stream->writeFlag(last[2] < 0))
      stream->writeInt(-last[2], bits);
   else
      stream->writeInt(last[2], bits);
}
