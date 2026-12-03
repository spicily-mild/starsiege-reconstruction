// Reconstruction (partial file x1 of projectile, Starsiege-only): retail 1.000 0x44cfa8. See projectile.cpp and projectile_p.h.
#include "projectile_p.h"

// 0x44cfa8 (guess 0.3): marks the projectile as removed (+0x485) and posts a SimMessageEvent (message 0) to itself one second from now
// (the retail inline event constructor: vtables 0x6b51bc, 0x6b51e0, 0x6b5544, type 0x401; form as PlayerManager::scheduleMessage 0x41b8a8)
void Projectile::scheduleRemoval()
{
   b485 = true;
   SimMessageEvent::post(this, manager->getCurrentTime() + 1.0f, 0);
}
