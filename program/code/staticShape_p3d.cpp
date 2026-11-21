// Reconstruction (partial file of the StaticShape tail, Starsiege-only; retail 1.000 0x456aa8-0x457074: write, the persist writer). Exact function of staticShape_p3.cpp (see there for bounds and evidence; names are GUESSES, see staticShape_p.h). No literals.
#include "staticShape_p.h"
#include "streamio.h"
#include <string.h>

// 0x456aa8 (vtable slot 1, retail name StaticShape::write): the first byte is a marker 0xc0 with the smoke flag (1), hasHulk (4), flag67c (8) and the inverse of the type flag (0x20);
// the second byte tells which of the six explosion records follow
Persistent::Base::Error StaticShape::write(StreamIO &sio, int version, int user)
{
   m_explosionTag = effectId[0];
   if (Parent::write(sio, version, user) != Ok)
      return WriteError;
   sio.write(StaticShape::version());
   sio.write((Int8)queryOk2);
   sio.write((Int8)queryOk1);
   sio.write((Int8)queryId);
   sio.writeCharString(className);
   sio.write((bool &)facesAlive);
   sio.write((bool &)facesDestroyed);
   sio.write((bool &)translucent);
   sio.write((bool &)noCollide);
   sio.write(i744);
   if (tagName1 != 0 && tagVal1 == 0)
   {
      sio.write(true);
      int len = strlen(tagName1);
      sio.write(len);
      sio.write(len, tagName1);
   }
   else
   {
      sio.write(false);
      sio.write(tagVal1);
   }
   if (tagName2 != 0 && tagVal2 == 0)
   {
      sio.write(true);
      int len = strlen(tagName2);
      sio.write(len);
      sio.write(len, tagName2);
   }
   else
   {
      sio.write(false);
      sio.write(tagVal2);
   }
   unsigned char b1 = 0xc0;
   if (smokeOn)
      b1 |= 1;
   if (hasHulk)
      b1 |= 4;
   if (flag67c)
      b1 |= 8;
   if ((type & 0x10000) == 0)
      b1 |= 0x20;
   unsigned char b2 = 0;
   if (effectId[0] > 0)
      b2 |= 1;
   if (effectId[1] > 0)
      b2 |= 2;
   if (effectId[2] > 0)
      b2 |= 4;
   if (explId[0] > 0)
      b2 |= 8;
   if (explId[1] > 0)
      b2 |= 0x10;
   if (explId[2] > 0)
      b2 |= 0x20;
   sio.write(b1);
   sio.write(b2);
   if (smokeOn)
   {
      sio.write(4, &debrisId);
      sio.write(12, &impulseOffset);
      sio.write(4, &f720);
      sio.write(4, &f728);
      sio.write(4, &f72c);
      sio.write(4, &f730);
      sio.write(4, &f724);
   }
   sio.write(selfDestructDelay);
   if (effectId[0] > 0)
   {
      sio.write(12, &effectOffset[0]);
      sio.write(effectTime[0]);
   }
   if (effectId[1] > 0)
   {
      sio.write(effectId[1]);
      sio.write(12, &effectOffset[1]);
      sio.write(effectTime[1]);
   }
   if (effectId[2] > 0)
   {
      sio.write(effectId[2]);
      sio.write(12, &effectOffset[2]);
      sio.write(effectTime[2]);
   }
   if (explId[0] > 0)
   {
      sio.write(explId[0]);
      sio.write(12, &explPos[0]);
      sio.write(explTime[0]);
   }
   if (explId[1] > 0)
   {
      sio.write(explId[1]);
      sio.write(12, &explPos[1]);
      sio.write(explTime[1]);
      sio.write(explDelay[0]);
   }
   if (explId[2] > 0)
   {
      sio.write(explId[2]);
      sio.write(12, &explPos[2]);
      sio.write(explTime[2]);
      sio.write(explDelay[1]);
   }
   sio.write(damageLimit);
   sio.write(selfDamage);
   sio.write((Int8)flag670);
   sio.write(f66c);
   return sio.getStatus() == 0 ? Ok : WriteError;
}
