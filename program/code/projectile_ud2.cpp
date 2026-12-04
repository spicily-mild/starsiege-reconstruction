// 160th wg_proj_a: improved draft of Projectile::onHit 0x44b5b8 (72.7% strict, was 42.8%; best 86.1% was work q4b with canExplode(1)): mask branches, findLOS mode 3; canExplode arg is the hit object field +0x48 in retail (edx = [obj+0x48]). Frame still 4 B off. NOT swapped.
#include "code/projectile_ud.h"
#include <m_mul.h>
#include <m_point.h>
extern unsigned projMaskA, projMaskB;   // retail 0x6b9cb0, 0x6b9cb4
bool Projectile::onHit(Point3F *from, Point3F *to, SimCollisionInfo *info)
{
   SimContainerQuery query;
   int dead;
   query.box.fMin = *from;
   query.box.fMax = *to;
   if (b409)
      query.id = -1;
   else
      query.id = shooterId;
   if (data->b128)
      query.mask = projMaskB & ~2;
   else
      query.mask = projMaskA & ~2;
   SimContainer *root = 0;
   root = findObject(manager, 7, root);
   if (root->findLOS(query, info, 3))
   {
      SimObject *obj = info->object;
      int *deadp = (int *)((char *)obj + 0x48);
      dead = *deadp;
      if (!canExplode(dead) || (b47d && obj == shooter))
         return true;
      info->surfaces[0].transform(info->surfaces.tWorld);
      bounce(&info->surfaces[0].normal, &info->surfaces[0].position);
      *to = info->surfaces[0].position;
      Point3F v = getLinearVelocity();
      v.normalize();
      v *= 0.5f;
      *to += v;
   }
   return false;
}
