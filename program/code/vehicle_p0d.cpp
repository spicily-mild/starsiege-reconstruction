// Reconstruction (part d of the middle of the Vehicle file A, Starsiege-only; retail 1.000 0x47621c-0x4766cc: Vehicle::writePacketControlled (vtable slot 73) with its float
// constants; a copy of the function of vehicle_p0.cpp; all names are GUESSES, see vehicle_p.h).
#include "vehicle_p.h"
#include <string.h>
#include <stdlib.h>
#include "console.h"
#include <m_base.h>
#include "simTagDictionary.h"
#include <stdarg.h>
#include <memstrm.h>
#include <stdio.h>
#include <m_trig.h>
#include <m_quat.h>
#include <m_euler.h>
#include "simAction.h"
#include "netGhostManager.h"
#include "simTerrain.h"
#include "simDamageEv.h"
#include <m_dot.h>
#include <m_mul.h>

// inline in retail (GUESS name): a value in 0..1 as a 6-bit number (0..62)
inline int quant6(float t)
{
   return (int)(t * 62.0f + 0.5f);
}

// 0x47621c (vtable slot 73, GUESS name Vehicle::writePacketControlled: the writer twin of readPacketControlled 0x4766cc): the packet the controlling client sends: fifteen flags of the
// control state and of the systems, the one-shot values at +0xb20, the fired mask, the target (as a ghost index), the throttle, the heading, a second angle and the aim
// quantised into 6 and 16 bits, then the record of the +0xa04 object
void Vehicle::writePacketControlled(BitStream *stream)
{
   stream->writeFlag(flags5d0.test(0x20));
   stream->writeFlag(flags5d0.test(0x40));
   stream->writeFlag(flags5d0.test(0x80));
   stream->writeFlag(flags5d0.test(0x2000));
   stream->writeFlag(flags5d0.test(0x4000));
   stream->writeFlag(flags5d0.test(0x100));
   stream->writeFlag(flags5d0.test(0x200));
   stream->writeFlag(flags5d0.test(0x400));
   stream->writeFlag(flags5d0.test(0x20000));
   stream->writeFlag(sub0a04.p60.sub_54d5d0() == 0);
   stream->writeFlag(probe3e4.sub_466f4c());
   stream->writeFlag(probe3fc.sub_466f90());
   stream->writeFlag(flags5d0.test(0x8000));
   stream->writeFlag(flags5d0.test(0x10000) && manager->getCurrentTime() > f61c);
   flags5d0 &= ~0x100;
   flags5d0 &= ~0x200;
   flags5d0 &= ~0x8000;
   flags5d0 &= ~0x20000;
   flags5d0 &= ~0x400;
   stream->writeFlag(flagB20);
   if (flagB20)
   {
      float a = fB24;
      ((StreamIO *)stream)->write(4, &a);
      float b = fB28;
      ((StreamIO *)stream)->write(4, &b);
   }
   flagB20 = 0;
   bool fired = weapons->firedMask != 0;
   if (flag2fc && weapons->firedMask != 0)
      writeRecordedFireMask();
   weapons->writeFiredMask(stream);
   if (stream->writeFlag(!(unk604 == ctl.lastTarget && !fired)))
   {
      ctl.lastTarget = unk604;
      if (stream->writeFlag(unk604 != 0))
         {
            int g = unk604->getGhostId();
            stream->writeInt(g, 10);
         }
   }
   int q = quant6((axisB->sub_466f3c() * unk4fc + 1.0f) * 0.5f);
   stream->writeInt(q, 6);
   float h = tmatHeading(&xform);
   float f1 = (h + 3.14159265358979323846) * (1.0L / 6.283185307179586);
   stream->writeInt((int)((f1 > 1.0f ? f1 - (int)f1 : f1 < -1.0f ? f1 - ((int)f1 - 1) : f1) * 65534.0f + 0.5f), 16);
   float f2 = (aVelocity.z + 3.14159265358979323846) * (1.0L / 6.283185307179586);
   stream->writeInt((int)((f2 > 1.0f ? f2 - (int)f2 : f2 < -1.0f ? f2 - ((int)f2 - 1) : f2) * 65534.0f + 0.5f), 16);
   stream->writeInt((int)((1.0f + unk4f4) * 0.5f * 62.0f + 0.5f), 6);
   PackBuf buf;
   sub0a04.sub_466680(&buf, 4, 0, 5);
   buf.sub_466950(stream, 4, 0, 5);
}

