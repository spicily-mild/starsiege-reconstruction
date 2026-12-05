// Reconstruction (Starsiege-only; a partial file cut from projectile_w1.cpp, retail 1.000 0x44c5e4-0x44c5e4; every name is a GUESS). Its one function is exact
// (cut by the lead, 2026-12-05, 183rd; agent spelling round sr-near-drafts). Bounds and evidence of the whole file: projectile_w1.cpp.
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
   ProjShooter *sh = (ProjShooter *)manager->findObject(shooterId);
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
