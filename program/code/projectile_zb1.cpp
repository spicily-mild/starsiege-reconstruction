// Reconstruction (partial file zb1 of projectile, Starsiege-only): retail 1.000 0x44dc1c. See projectile.cpp and projectile_zb.h.
#include "code/projectile_zb.h"
#include "posCode_p.h"
#include "netGhostManager.h"
#include "simTerrain.h"

// 0x44dc1c (guess 0.2; the persist state of the projectile: position through the position coder, a 3+3 bit normal, an 8 bit id, a flag,
// and whether the receiving connection is the owner). Form of ESBeam::packUpdate 0x493aa0.
void Projectile::writeMoveState(Net::GhostManager *gm, BitStream *stream)
{
   if (!b440)
   {
      p44c = getTransform().p;
      p458.set(0.0f, 0.0f, 1.0f);
      i444 = -1;
      b441 = false;
      i448 = 0;
   }
   PosCode pc;
   SimTerrain *ter = dynamic_cast<SimTerrain *>(manager->findObject(8));
   if (ter)
      pc.terrain = ter;
   char moved, zoneChanged;
   pc.sub_49045c(&p44c, &moved, &zoneChanged);
   pc.sub_490564(stream, true);
   stream->writeNormalVector(&p458, 3, 3);
   if (i444 < 0)
      i444 = 0x55d1b;
   stream->writeInt(i444 - 0x55c1c, 8);
   stream->writeFlag(b441);
   stream->writeFlag(gm->getOwner()->getId() == i448);
}

// STAND-IN (as esNavMarker_p.h's PlayerPacketStreamClient, the class of the object with id 0x27c): only the pointer at +0x68 is used (GUESS 0.3)
class ProjStreamClient : public SimObject
{
public:
   char pad[0x68 - sizeof(SimObject)];
   SimObject *vehicle;
};

// 0x44dd5c (guess 0.2; reads what 0x44dc1c wrote). Form of ESBeam::unpackUpdate 0x493d28.
void Projectile::readMoveState(Net::GhostManager *gm, BitStream *stream)
{
   b440 = true;
   PosCode pc;
   pc.terrain = gm->getManager()->findObject(8);
   pc.sub_49061c(stream);
   p44c = pc.decoded;
   stream->readNormalVector(&p458, 3, 3);
   i444 = stream->readInt(8) + 0x55c1c;
   if (i444 == 0x55d1b)
      i444 = -1;
   b441 = stream->readFlag();
   i448 = 0;
   if (stream->readFlag())
   {
      ProjStreamClient *c = (ProjStreamClient *)gm->getManager()->findObject(0x27c);
      if (c && c->vehicle)
         i448 = c->vehicle->getId();
   }
   b483 = true;
}
