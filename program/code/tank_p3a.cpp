// Reconstruction (partial file of the tail of the third Tank file, Starsiege-only; retail 1.000 0x43579c-0x435b7c: sub_43579c, the net-state update). A contiguous run of the functions of
// tank_p3.cpp (read that file for the bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"
#include "bitstream.h"
#include "streamio.h"
#include "console.h"
#include <lzhstrm.h>
#include <stdlib.h>

// 0x43579c (GUESS name updateNetState, 0.4; called from the step functions): when the step time has moved on by 1/60 s the controlled values are
// quantised (the heading and the velocity z into 16 bits as fractions of a turn, the aim, the throttle, the velocity into a few bits) and compared with
// the values last sent; the changed groups are collected in a mask for the net layer. 0x20 aim (setMaskBits at once), 0x400/0x800 position code,
// 0x1000 heading, 0x2000 velocity, 0x8000 throttle, 0x10000 aim bits (the masks are read from packUpdate).
void Tank::sub_43579c()
{
   if (lastStep - emptyB68.v >= 0.0167f)
   {
      emptyB68.v = lastStep;
      DWORD mask = 0;
      curB94 = (int)(lastStep * 256.0f);
      float f1 = (tmatHeading(&xform) + 3.14159265358979323846) * (1.0L / 6.283185307179586);
      curB98 = (int)((f1 > 1.0f ? f1 - (int)f1 : f1 < -1.0f ? f1 - ((int)f1 - 1) : f1) * 65534.0f + 0.5f);
      float f2 = (aVelocity.z + 3.14159265358979323846) * (1.0L / 6.283185307179586);
      curB9c = (int)((f2 > 1.0f ? f2 - (int)f2 : f2 < -1.0f ? f2 - ((int)f2 - 1) : f2) * 65534.0f + 0.5f);
      if (curB98 != sentB70 || curB9c != sentB74)
      {
         sentB70 = curB98;
         mask |= 0x1000;
         sentB74 = curB9c;
      }
      curBb0 = (int)((1.0f + unk4f4) * 0.5f * 62.0f + 0.5f);
      if (curBb0 != sentB88)
      {
         sentB88 = curBb0;
         mask |= 0x10000;
      }
      curBb4 = (int)((aimVec.x + v450.x) / (2.0f * v450.x) * 30.0f + 0.5f);
      curBb8 = (int)((unkC88 + 3.14159265358979323846) * (1.0L / 6.283185307179586) * 254.0f + 0.5f);
      if (curBb4 != sentB8c || curBb8 != sentB90)
      {
         sentB8c = curBb4;
         sentB90 = curBb8;
         setMaskBits(0x20);
      }
      char moved, zoneChanged;
      pos5dc.sub_49045c(&xform.p, &moved, &zoneChanged);
      if (moved)
      {
         mask |= 0x400;
         if (zoneChanged)
            mask |= 0x800;
      }
      curVel.x = (int)((lVelocity.x + 64.0f) * 32.0f);
      curVel.y = (int)((lVelocity.y + 64.0f) * 32.0f);
      curVel.z = (int)((lVelocity.z + 64.0f) * 32.0f);
      if (curVel != sentVel)
      {
         sentVel = curVel;
         mask |= 0x2000;
      }
      curBac = (int)((1.0f + unkC94) * 0.5f * 62.0f + 0.5f);
      if (curBac != sentB84)
      {
         sentB84 = curBac;
         mask |= 0x8000;
      }
      mask |= 0x8000;
      setMaskBits(mask);
   }
}

