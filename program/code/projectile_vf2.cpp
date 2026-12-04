// Reconstruction (DRAFT, partial file vf2 of projectile, Starsiege-only): retail 1.000 0x44deb0 Projectile::writeInitialPacket (fork name; virtual-less,
// called from packUpdate 0x44ed00). A first draft from the Ghidra decompilation, written with the stand-ins of projectile_zb1.cpp; not matched. Names GUESSES 0.2.
#include "code/projectile_vf.h"
#include "posCode_p.h"
#include "simTerrain.h"

void Projectile::writeInitialPacket(Net::GhostManager *gm, BitStream *stream)
{
   if (b485)
   {
      stream->writeInt(0, 6);
      writeMoveState(gm, stream);
      return;
   }
   float now = manager->getCurrentTime();
   ProjShooter *obj = (ProjShooter *)manager->findObject(shooterId);
   if (obj && !(obj->flags() & 0x804200))
      obj = 0;
   SimMovement *sh = 0;
   bool sameOwner;
   if (!obj || !(obj->flags() & 0x200))
      sameOwner = false;
   else
   {
      sameOwner = obj->i428 == 0;   // GUESS: retail compares +0x314 of the object with +0x3c of gm's +0x4c object
      sh = (SimMovement *)obj;
   }
   stream->writeInt(datId, 6);
   int idx = obj ? gm->getGhostIndex((SimNetObject *)obj) : -1;
   if (stream->writeFlag(idx != -1))
      stream->writeInt(idx, 10);
   int shIdx = -1;
   if (shooter)
      shIdx = gm->getGhostIndex((SimNetObject *)shooter);
   stream->writeFlag((data->b108 || b428) && b47d && shIdx >= 0);
   stream->writeFlag(b428);
   PosCode pc;
   SimTerrain *ter = (SimTerrain *)manager->findObject(8);
   if (ter)
      pc.terrain = ter;
   char moved, zoneChanged;
   pc.sub_49045c((Point3F *)&getTransform().p, &moved, &zoneChanged);
   pc.sub_490564(stream, true);
   Point3F v = getLinearVelocity();
   float len = v.len();
   if (len <= 1e-5f)
   {
      len = 0.0f;
      v.set(0.0f, 0.0f, -1.0f);
   }
   else
      v.normalize();
   stream->writeNormalVector(&v, 16, 13);
   if (stream->writeFlag(b47c || data->f5c > 0.0f || data->b79 || b47f))
      stream->writeInt((int)len, 12);
   if (data->b129)
   {
      if (!stream->writeFlag(b3c4))
         stream->writeSignedFloat((f3c0 - now) * (1.0f / 15.0f), 12);
      if (data->b136 && data->b137)
         stream->writeFlag(b40b);
      if (stream->writeFlag(!data->b129 || (b3c4 && !b3cc && (!data->b137 || b40b))))
      {
         if (!stream->writeFlag(b3cc))
            stream->writeSignedFloat((f3c8 - now) * (1.0f / 15.0f), 12);
         if (data->b108 && !stream->writeFlag(b3d4))
            stream->writeSignedFloat((f3d0 - now) * (1.0f / 15.0f), 12);
      }
   }
   if (b47d && shIdx >= 0)
   {
      stream->writeInt(shIdx, 10);
      stream->writeInt(i404, 3);
   }
   f3dc = 0.5f - (now - f3b8);
   int t = (int)(f3dc * 256.0f);
   bool lead = t >= 1 && sh && b47c;
   if (lead && !sameOwner)
   {
      Point3F d = getTransform().p - sh->getTransform().p;
      Point3F e;
      char fwd;
      perpRatio(d, e, (bool *)&fwd);
      lead = fwd != 0;
   }
   Point3F d2 = getTransform().p - sh->getTransform().p;
   if (lead && !(d2.len() > 1.0f))
      lead = false;
   if (stream->writeFlag(lead))
   {
      stream->writeInt(t - 1, 8);
      stream->writeNormalVector(&d2, 9, 7);
      stream->writeInt((int)len, 13);
   }
}
