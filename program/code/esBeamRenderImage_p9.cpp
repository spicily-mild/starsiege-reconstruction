// Reconstruction (UNSWAPPED draft p9 of esBeamRenderImage.cpp, retail 1.000 0x493d28-0x493fe8: ESBeam unpackUpdate, 700 B, DIFF: 86.9 raw / 96.9 -S, register choice gm=edi/idx=ebp vs retail gm=ebp/idx=edi; permuter (one run) and a target-branch swap did not help). Pass 2 (beam2, 2026-11-27).
// File bounds: see esBeamRenderImage.cpp. Names GUESSES. Wire format (what the code shows): data id (6 bits); the target as a ghost index (flag + 10 bits +
// the origin as three 11-bit values of (x + 32) * 32) or, without a ghost, the origin through the position coder; a second object id (data->f108);
// the second point through the position coder; the normal vectors pb8 (15 bits, when duration < f6c) and pac (5 bits, when !f7b); the seed f100.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esBeamRenderImage_p.h"
#include "projectile_p.h"   // Projectile::findDef 0x4487dc (R40b, 154th)

// R40b (154th): 0x4487dc is Projectile::findDef (projectile_q1.cpp; one name for every caller, was the free stand-in sub_4487dc)

// 0x493d28 (slot 26)
void ESBeam::unpackUpdate(Net::GhostManager *gm, BitStream *stream)
{
   PosCode pc;
   int idx;
   pc.terrain = gm->getManager()->findObject(8);
   if (!manager)
   {
      idx = stream->readInt(6);
      dataId = idx;
      data = (BeamData *) Projectile::findDef(idx);
      if (stream->readFlag())
      {
         idx = stream->readInt(10);
         int v = stream->readInt(11);
         origin.x = (float)v * 0.03125f - 32.0f;
         v = stream->readInt(11);
         origin.y = (float)v * 0.03125f - 32.0f;
         v = stream->readInt(11);
         origin.z = (float)v * 0.03125f - 32.0f;
         target = (BeamTarget *)gm->resolveGhost(idx);
         if (!target)
         {
            f545 = true;
            f9c = -1;
         }
         else
         {
            deleteNotify(target);
            f9c = target->getId();
         }
      }
      else
      {
         pc.sub_49061c(stream);
         origin = pc.decoded;
         target = 0;
      }
      if (data->f108)
      {
         if (stream->readFlag())
         {
            idx = stream->readInt(10);
            notifyObj = gm->resolveGhost(idx);
            if (notifyObj)
               deleteNotify(notifyObj);
         }
      }
      pc.sub_49061c(stream);
      second = pc.decoded;
      if (data->duration < data->f6c)
         stream->readNormalVector(&pb8, 15);
      if (!data->f7b)
         stream->readNormalVector(&pac, 5);
      if (data->f110 > 0.0f)
         stream->read(4, &f100);
      added = true;
   }
}
