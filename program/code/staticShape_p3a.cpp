// Reconstruction (partial file of the StaticShape tail, Starsiege-only; retail 1.000 0x454b74-0x4553b0: packUpdate). Exact function of staticShape_p3.cpp (see there for bounds and evidence; names are GUESSES, see staticShape_p.h). No literals (the constants 0.0, 254.0 and 0.5 sit in the code).
#include "staticShape_p.h"
#include "bitstream.h"
#include "netCSDelegate.h"
#include "netGhostManager.h"
#include "streamio.h"
#include <string.h>

// 0x454b74 (vtable slot 25, retail name StaticShape::packUpdate)
DWORD StaticShape::packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream)
{
   bool initial = (mask & 0x80000000) != 0;
   bool animFlag = (mask & 0x10) != 0;
   DWORD ret = Parent::packUpdate(gm, mask, stream);
   if (initial)
      ret |= mask & 0x7f800;
   if (stream->writeFlag(animFlag))
   {
      for (int i = 0; i < 8; i++)
         stream->writeFlag((bool &)anim[i].autoStart);
   }
   if (stream->writeFlag((mask & 0x7f800) != 0))
   {
      DWORD bit = 0x800;
      for (int i = 0; i < 8; i++)
      {
         if (stream->writeFlag((mask & bit) && anim[i].thread))
            stream->writeFloat(anim[i].thread->getPosition(), 8);
         bit <<= 1;
      }
   }
   if (stream->writeFlag((mask & 0x40) != 0))
   {
      stream->writeFlag((bool &)facesAlive);
      stream->writeFlag((bool &)facesDestroyed);
      stream->writeFlag((bool &)translucent);
      stream->writeFlag((bool &)noCollide);
      stream->writeFlag((bool &)flag670);
      float f = f66c;
      stream->write(4, &f);
   }
   if (stream->writeFlag((mask & 0x400) != 0))
   {
      stream->writeFlag((bool &)flag67c);
      stream->writeFlag((bool &)hasHulk);
   }
   if (stream->writeFlag((mask & 0x80000) != 0))
      stream->writeInt((unsigned char)queryId, 4);
   if ((mask & 0x80) && m_sustainableDamage > 0.0f && hasTargetValue(gm->getOwner()->getId()))
   {
      stream->writeFlag(true);
      stream->writeInt(m_currentDamage / m_sustainableDamage * 254.0f + 0.5f, 8);
   }
   else
      stream->writeFlag(false);
   stream->writeFlag((bool &)queryOk1);
   stream->writeFlag((bool &)queryOk2);
   stream->writeFlag((type & 0x10000) != 0);
   stream->writeInt(i744, 4);
   if (stream->writeFlag((mask & 0x100) != 0))
   {
      if (stream->writeFlag(tagName1 != 0 && tagVal1 == 0))
      {
         int len = strlen(tagName1);
         stream->write(len);
         stream->write(len, tagName1);
      }
      else
         stream->write(tagVal1);
      if (stream->writeFlag(tagName2 != 0 && tagVal2 == 0))
      {
         int len = strlen(tagName2);
         stream->write(len);
         stream->write(len, tagName2);
      }
      else
         stream->write(tagVal2);
   }
   if (stream->writeFlag((mask & 0x200) != 0))
   {
      if (stream->writeFlag((bool &)smokeOn))
      {
         stream->writeSignedInt(debrisId, 15);
         if (stream->writeFlag(!(impulseOffset.x == 0.0f && impulseOffset.y == 0.0f && impulseOffset.z == 0.0f)))
         {
            stream->writeSignedInt(impulseOffset.x, 10);
            stream->writeSignedInt(impulseOffset.y, 10);
            stream->writeSignedInt(impulseOffset.z, 10);
         }
         stream->writeInt(f720, 12);
         stream->writeFloat(f724, 8);
         stream->writeFloat(f728, 8);
         stream->writeFloat(f72c * 0.5f, 8);
         stream->writeInt(f730, 8);
      }
      if (stream->writeFlag(effectId[0] > 0))
      {
         stream->writeInt(effectId[0], 32);
         stream->writeSignedInt(effectOffset[0].x, 10);
         stream->writeSignedInt(effectOffset[0].y, 10);
         stream->writeSignedInt(effectOffset[0].z, 10);
         stream->writeInt(effectTime[0], 12);
      }
      if (stream->writeFlag(effectId[1] > 0))
      {
         stream->writeInt(effectId[1], 32);
         stream->writeSignedInt(effectOffset[1].x, 10);
         stream->writeSignedInt(effectOffset[1].y, 10);
         stream->writeSignedInt(effectOffset[1].z, 10);
         stream->writeInt(effectTime[1], 12);
      }
      if (stream->writeFlag(effectId[2] > 0))
      {
         stream->writeInt(effectId[2], 32);
         stream->writeSignedInt(effectOffset[2].x, 10);
         stream->writeSignedInt(effectOffset[2].y, 10);
         stream->writeSignedInt(effectOffset[2].z, 10);
         stream->writeInt(effectTime[2], 12);
      }
      if (stream->writeFlag(explId[0] > 0))
      {
         stream->writeInt(explId[0], 32);
         stream->writeSignedInt(explPos[0].x, 10);
         stream->writeSignedInt(explPos[0].y, 10);
         stream->writeSignedInt(explPos[0].z, 10);
         stream->writeInt(explTime[0], 12);
      }
      if (stream->writeFlag(explId[1] > 0))
      {
         stream->writeInt(explId[1], 32);
         stream->writeSignedInt(explPos[1].x, 10);
         stream->writeSignedInt(explPos[1].y, 10);
         stream->writeSignedInt(explPos[1].z, 10);
         stream->writeInt(explTime[1], 12);
         stream->writeInt(explDelay[0], 12);
      }
      if (stream->writeFlag(explId[2] > 0))
      {
         stream->writeInt(explId[2], 32);
         stream->writeSignedInt(explPos[2].x, 10);
         stream->writeSignedInt(explPos[2].y, 10);
         stream->writeSignedInt(explPos[2].z, 10);
         stream->writeInt(explTime[2], 12);
         stream->writeInt(explDelay[1], 12);
      }
   }
   return ret;
}
