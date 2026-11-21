// Reconstruction (partial file of the Herc sources after the constructor file, Starsiege-only; retail 1.000 0x4a3534). A contiguous run of the exact
// functions of herc_p2.cpp (read that file for the bounds and the evidence; all names are GUESSES, see herc_p.h).
#include "herc_p.h"
#include <string.h>
#include <m_mul.h>
#include "console.h"
#include "bitstream.h"
#include "streamio.h"
#include <lzhstrm.h>
#include <stdlib.h>

// 0x4a3534 (GUESS name updateNetState 0.4; Tank twin 0x43579c): when the step time has moved on by 1/60 s the controlled values are quantised and
// compared with the values last sent; the changed groups are collected in a mask for the net layer (0x20 aim, setMaskBits at once;
// 0x400/0x800 position code, 0x1000 heading, 0x2000 velocity, 0x8000 throttle, 0x10000 the +0x4f4 bits)
void Herc::sub_4a3534()
{
   if (lastStep - unkB6c.v >= 0.0167f)
   {
      unkB6c.v = lastStep;
      DWORD mask = 0;
      curTime = (int)(lastStep * 256.0f);
      float f1 = (tmatHeading(&xform) + 3.14159265358979323846) * (1.0L / 6.283185307179586);
      curHeading = (int)((f1 > 1.0f ? f1 - (int)f1 : f1 < -1.0f ? f1 - ((int)f1 - 1) : f1) * 65534.0f + 0.5f);
      float f2 = (aVelocity.z + 3.14159265358979323846) * (1.0L / 6.283185307179586);
      curVelZ = (int)((f2 > 1.0f ? f2 - (int)f2 : f2 < -1.0f ? f2 - ((int)f2 - 1) : f2) * 65534.0f + 0.5f);
      if (curHeading != sentHeading || curVelZ != sentVelZ)
      {
         sentHeading = curHeading;
         mask |= 0x1000;
         sentVelZ = curVelZ;
      }
      curB4 = (int)((1.0f + unk4f4) * 0.5f * 62.0f + 0.5f);
      if (curB4 != sentB8c)
      {
         sentB8c = curB4;
         mask |= 0x10000;
      }
      curAim.x = (int)((aimVec.x + v450.x) / (2.0f * v450.x) * 30.0f + 0.5f);
      curAim.y = (int)((aimVec.z + v450.z) / (2.0f * v450.z) * 30.0f + 0.5f);
      if (curAim != sentAim)
      {
         sentAim = curAim;
         mask |= 0x20;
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
      curThrottle = (int)((1.0f + unkCd4) * 0.5f * 62.0f + 0.5f);
      if (curThrottle != sentThrottle)
      {
         sentThrottle = curThrottle;
         mask |= 0x8000;
      }
      mask |= 0x8000;
      setMaskBits(mask);
   }
}
