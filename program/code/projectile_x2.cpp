// Reconstruction (partial file x2 of projectile, Starsiege-only): retail 1.000 0x44bc0c. See projectile.cpp and projectile_p.h.
#include "projectile_p.h"

// 0x44bc0c: detonates at the current position (the y axis row of the transform and the position) unless already done.
// (wa_projectile: the definition pointer +0x44 is passed inline in the call; a local `void *p` put the lea one instruction early)
void Projectile::detonate(int arg)
{
   if (!b484)
   {
      const TMat3F &t = getTransform();
      Point3F dir;
      dir.x = t.m[1][0];
      dir.y = t.m[1][1];
      dir.z = t.m[1][2];
      explode(&dir, (Point3F *)&getTransform().p, (char *)data + 0x44, 0, arg);
   }
}
