// Reconstruction (partial file p9 of projectile, Starsiege-only): retail 1.000 0x44d030, 0x44d038, 0x44d044. See projectile.cpp and projectile_p.h.
#include "projectile_p.h"

// (arm only) inline compare, see projectile.cpp
static inline bool isPositive(float f)
{
   return f > 0.0f;
}

// 0x44d030 (guess: this and the next two are event handlers 0x44d030-0x44d044, each returns true = handled; names are guesses)
bool Projectile::onKillEvent()
{
   deleteObject();
   return true;
}

// 0x44d038
bool Projectile::onDetonateEvent()
{
   detonate(0);
   return true;
}

// 0x44d044
bool Projectile::onTickEvent(ProjEvent *ev)
{
   tick(ev->arg);
   return true;
}
