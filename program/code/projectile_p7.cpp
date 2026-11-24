// Reconstruction (partial file p7 of projectile, Starsiege-only): retail 1.000 0x44cbd0, 0x44cc30. See projectile.cpp and projectile_p.h.
#include "projectile_p.h"

// (arm only) inline compare, see projectile.cpp
static inline bool isPositive(float f)
{
   return f > 0.0f;
}

// 0x44cbd0 (vtable slot 61, guess "expire"): without i11c == 2 the projectile just ends (true); else it detonates on the server
// and leaves the set on a client
bool Projectile::expire()
{
   if (data->i11c == 2)
   {
      if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         detonate(0);
      else
         leaveSet();
      return false;
   }
   b47d = false;
   b3cc = true;
   setMaskBits(1);
   return true;
}

// 0x44cc30: processEvent, cases 0x401 / 0x40a / 0x433, default the base (SimObject::processEvent, 0x57f878). Same code as the twin
// J10I44cc30::processEvent (recon/twins/int/code/J10I44cc30_44cc30.cpp), whose callee names evA/evB/evC are the three handlers below.
bool Projectile::processEvent(const SimEvent *e)
{
   switch (e->type)
   {
   case 0x40a:
      return onTickEvent((ProjEvent *)e);
   case 0x401:
      return onKillEvent();
   case 0x433:
      return onDetonateEvent();
   default:
      return SimObject::processEvent(e);
   }
}
