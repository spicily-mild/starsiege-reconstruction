// Reconstruction (DRAFT, file projw17 of projectile, Starsiege-only): retail 1.000 0x44e54c Projectile::readInitialPacket (fork name; mirror of
// writeInitialPacket 0x44deb0, projectile_vf2.cpp; called from unpackUpdate 0x44ed2c). First draft from the Ghidra decompilation; names GUESSES 0.2.
// Bounds: the range is one function between projectile_zb1.cpp (ends 0x44e54c) and projectile_p12.cpp (starts 0x44ed00); it owns the float pool
// 0x44ecec-0x44ed00 (0.0, 1.0, 30.0, 1/256, 0.04) which ends on a dword; no 1999 file boundary decided beyond the hole.
// The matrix passed to SimMovement::setPosition (0x586878) is built member by member: rows (1,0,0), the packet direction, (0,0,1); flags
// cleared by ~5, then |3 (retail 0x44e54c, flag word of an uninitialised TMat3F).
#include "projectile_w17_p.h"
#include "posCode_p.h"
#include "simTerrain.h"
#include "m_mat3.h"

void Projectile::readInitialPacket(Net::GhostManager *gm, BitStream *stream)
{
   datId = stream->readInt(6);
   if (datId == 0)
   {
      readMoveState(gm, stream);
      return;
   }
   data = findDef(datId);
   i200 = 0;
   ProjOwnerR *obj = 0;
   if (stream->readFlag())
   {
      int idx = stream->readInt(10);
      obj = (ProjOwnerR *)gm->resolveGhost(idx);
      if (obj)
      {
         unsigned int *tp = &obj->tm;
         unsigned int tv = *tp;
         if ((tv & 0x804200) == 0)
            obj = 0;
      }
   }
   if (obj)
   {
      shooterId = obj->id;
      if (obj)
      {
         unsigned int *tp2 = &obj->tm;
         unsigned int tv2 = *tp2;
         if ((tv2 & 0x200) != 0)
            i200 = obj->i314;
      }
   }
   b47d = stream->readFlag();
   if (stream->readFlag())
      setImpact(0);
   PosCode pc;
   pc.terrain = gm->getManager()->findObject(8);
   pc.sub_49061c(stream);
   TMat3F m;
   m.p = pc.decoded;
   Point3F nrm;
   stream->readNormalVector(&nrm, 16, 13);
   m.RMat3F::identity();
   m.setRow(1, nrm);
   if (stream->readFlag())
   {
      b47f = true;
      nrm *= (float)stream->readInt(12);
      setLinearVelocity(nrm);
   }
   else
      b47f = false;
   if (data->b129)
   {
      b3c4 = stream->readFlag();
      if (!b3c4)
         f3c0 = stream->readFloat(12) * 30.0f;
      if (data->b136 && data->b137)
         b40b = stream->readFlag();
      if (stream->readFlag())
      {
         b3cc = stream->readFlag();
         if (!b3cc)
            f3c8 = stream->readFloat(12) * 30.0f;
         if (data->b108)
         {
            b3d4 = stream->readFlag();
            if (!b3d4)
               f3d0 = stream->readFloat(12) * 30.0f;
         }
      }
   }
   if (b47d)
   {
      shooter = (SimObject *)gm->resolveGhost(stream->readInt(10));
      i404 = stream->readInt(3);
      if (shooter)
         kill((int)shooter, i404);
   }
   if (stream->readFlag())
   {
      f3dc = (float)(stream->readInt(8) + 1) * (1.0f / 256.0f);
      stream->readNormalVector(&p3e0, 9, 7);
      p3e0 *= (float)stream->readInt(13) * 0.04f;
      if (obj)
      {
         p3e0 -= m.p;
         p3e0 += obj->v0bc;
         m.p += p3e0;
         p3e0 /= f3dc;
      }
      else
         f3dc = -1.0f;
   }
   m.flags |= 3;
   setPosition(m, true);
   if (b47d && !shooter)
      b47d = false;
}
