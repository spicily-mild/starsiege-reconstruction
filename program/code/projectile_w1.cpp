// Reconstruction (partial file w1 of projectile, Starsiege-only): retail 1.000 0x44c5e4. See projectile.cpp and projectile_w.h.
#include "code/projectile_w.h"

// 0x44c5e4 (guess 0.3): builds a SimDamageEvent (type 0x433) for the object hit and delivers it: damage = data+0x120 * f3d8, momentum =
// aim * data+0x68, origin = shooterId, team from the shooter's +0x428 / +0x360 by its type bits; projectileId = datId.
void Projectile::hitTarget(ProjHit *info)
{
   SimDamageEvent ev;
   ev.damageType = 0;
   ev.projectileId = datId;
   ev.damageValue = *(float *)((char *)data + 0x120) * f3d8;
   ev.collisionInfo = (SimCollisionInfo *)info;
   ev.origin = shooterId;
   ev.mv = getLinearVelocity();
   float s = *(float *)((char *)data + 0x68);
   ev.mv.x *= s;
   ev.mv.y *= s;
   ev.mv.z *= s;
   ProjShooter *sh = (ProjShooter *)manager->findObject(ev.origin = shooterId);
   ev.team = 0;
   if (sh)
   {
      if (sh->flags() & 0x200)
         ev.team = sh->i428;
      if (sh->flags() & 0x800000)
         ev.team = sh->b360;
   }
   info->obj->processEvent(&ev);
}
