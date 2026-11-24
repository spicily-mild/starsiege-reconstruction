// Reconstruction (partial file p12 of projectile, Starsiege-only): retail 1.000 0x44ed00, 0x44ed2c. See projectile.cpp and projectile_p.h.
#include "projectile_p.h"

// (arm only) inline compare, see projectile.cpp
static inline bool isPositive(float f)
{
   return f > 0.0f;
}

// 0x44ed00 (virtual slot 25; fork: packUpdate): the initial packet when mask has 0x8000, else one flag (the projectile is live)
DWORD Projectile::packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream)
{
   if (mask & 0x8000)
   {
      writeInitialPacket(gm, stream);
      return 0;
   }
   stream->writeFlag(b47d);
   return 0;
}

// 0x44ed2c (virtual slot 26; fork: unpackUpdate)
void Projectile::unpackUpdate(Net::GhostManager *gm, BitStream *stream)
{
   if (!manager)
      readInitialPacket(gm, stream);
   else
   {
      if (!stream->readFlag() && b47d)
      {
         kill(0, 2);
         if (b428)
         {
            b428 = false;
            Point3F v(getLinearVelocity().x * 0.8f, getLinearVelocity().y * 0.8f, getLinearVelocity().z);
            setLinearVelocity(v);
         }
      }
   }
}
