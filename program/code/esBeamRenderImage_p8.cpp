// Reconstruction (partial file p8 of esBeamRenderImage.cpp, retail 1.000 0x493aa0-0x493d28: ESBeam packUpdate, 648 B (the in-code floats 32.0f and 0.0f at 0x493d20 come from the compiler)). Pass 2 (beam2, 2026-11-27).
// File bounds: see esBeamRenderImage.cpp. Names GUESSES. Wire format (what the code shows): data id (6 bits); the target as a ghost index (flag + 10 bits +
// the origin as three 11-bit values of (x + 32) * 32) or, without a ghost, the origin through the position coder; a second object id (data->f108);
// the second point through the position coder; the normal vectors pb8 (15 bits, when duration < f6c) and pac (5 bits, when !f7b); the seed f100.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esBeamRenderImage_p.h"
#include "projectile_p.h"   // Projectile::findDef 0x4487dc (R40b, 154th)

// R40b (154th): 0x4487dc is Projectile::findDef (projectile_q1.cpp; one name for every caller, was the free stand-in sub_4487dc)

// 0x493aa0 (slot 25)
DWORD ESBeam::packUpdate(Net::GhostManager *gm, DWORD updateMask, BitStream *stream)
{
   PosCode pc;
   pc.terrain = manager->findObject(8);   // object id 8 (the terrain, GUESS 0.4)
   if (updateMask & 1)
   {
      stream->writeInt(dataId, 6);
      int idx = -1;
      if (target)
         idx = gm->getGhostIndex(target);
      if (stream->writeFlag(idx > 0))
      {
         stream->writeInt(idx, 10);
         stream->writeInt((int)((origin.x + 32.0f) * 32.0f), 11);
         stream->writeInt((int)((origin.y + 32.0f) * 32.0f), 11);
         stream->writeInt((int)((origin.z + 32.0f) * 32.0f), 11);
      }
      else
      {
         Point3F pos;
         if (target)
         {
            SimObjectTransformQuery q;
            if (target->processQuery(&q))
               m_mul(origin, q.tmat, &pos);
            else
               pos = origin;
         }
         else
            pos = origin;
         char moved, zoneChanged;
         pc.sub_49045c(&pos, &moved, &zoneChanged);
         pc.sub_490564(stream, true);
      }
      if (data->f108)
      {
         if (notifyObj)
            idx = gm->getGhostIndex(notifyObj);
         if (stream->writeFlag(notifyObj && idx >= 0))
            stream->writeInt(idx, 10);
      }
      char moved2, zoneChanged2;
      pc.sub_49045c(&second, &moved2, &zoneChanged2);
      pc.sub_490564(stream, true);
      if (data->duration < data->f6c)
         stream->writeNormalVector(&pb8, 15);
      if (!data->f7b)
         stream->writeNormalVector(&pac, 5);
      if (data->f110 > 0.0f)
      {
         int seed = f100;
         stream->write(4, &seed);
      }
   }
   return 0;
}

