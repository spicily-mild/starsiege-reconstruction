// Reconstruction (partial file of the player's packet stream client file, Starsiege-only; retail 1.000 0x419a88-0x419cf8: writePacket and readPacket; matcher ppsc). A copy of the functions of
// playerPacketStream.cpp, which holds the bounds and the evidence. All names are GUESSES, see playerPacketStream_p.h.
#include "playerPacketStream_p.h"
#include "vehicle_p.h"


// 0x419a88 (slot 25): client side: the control object's state and the position of the camera in use (the server scopes around it)
bool PlayerPacketStreamClient::writePacket(BitStream *bstream, DWORD &key)
{
   if (!isServer)
   {
      if (bstream->writeFlag(controlObject != 0))
      {
         vehicle()->writePacketControlled(bstream);
         pos = vehicle()->getTransform().p;
      }
      SimObjectTransformQuery query;
      bool found = true;
      switch (cameraKind)
      {
         case 5:
            orbitCam->processQuery(&query);
            break;
         case 6:
            easyCam->processQuery(&query);
            break;
         case 7:
            flyCam->processQuery(&query);
            break;
         case 8:
            splineCam->processQuery(&query);
            break;
         default:
            found = false;
      }
      if (found)
         pos = query.tmat.p;
      if (bstream->writeFlag(controlObject == 0 || found))
      {
         int x = (int)pos.x;
         int y = (int)pos.y;
         int z = (int)pos.z;
         x >>= 2;
         y >>= 2;
         z >>= 2;
         bstream->writeSignedInt(x, 16);
         bstream->writeSignedInt(y, 16);
         bstream->writeSignedInt(z, 16);
      }
   }
   return true;
}

// 0x419bc0 (slot 26): server side: reads what writePacket wrote and puts the control object / the position in scope of the client's ghost manager
void PlayerPacketStreamClient::readPacket(BitStream *bstream, DWORD time)
{
   if (isServer)
   {
      Net::GhostManager *gm = owner->getGhostManager();
      if (bstream->readFlag())
      {
         if (controlObject)
         {
            vehicle()->readPacketControlled(bstream);
            gm->setScopeObject(vehicle());
         }
      }
      if (bstream->readFlag())
      {
         int x = bstream->readSignedInt(16);
         int y = bstream->readSignedInt(16);
         int z = bstream->readSignedInt(16);
         Point3F *dst = &pos;
         Point3F p;
         p.x = (float)(x << 2);
         p.y = (float)(y << 2);
         p.z = (float)(z << 2);
         dst->x = p.x;
         dst->y = p.y;
         dst->z = p.z;
         gm->setScopeObject(scopeObj);
      }
   }
}

