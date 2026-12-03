#include "projectile_p.h"
#include <m_mul.h>
#include <m_point.h>
extern unsigned projMaskA, projMaskB;   // retail 0x6b9cb0, 0x6b9cb4
bool Projectile::onHit(Point3F *from, Point3F *to, SimCollisionInfo *info)
{
   SimContainerQuery query;
   int dead;
   query.box.fMin = *from;
   query.box.fMax = *to;
   if (!b409)
      query.id = shooterId;
   else
      query.id = -1;
   query.mask = projMaskA;
   if (data->b128)
      query.mask = projMaskB;
   query.mask &= ~2;
   SimContainer *root = 0;
   root = findObject(manager, 7, root);
   if (root->findLOS(query, info))
   {
      SimObject *obj = info->object;
      dead = *(int *)((char *)obj + 0x48);
      if (!canExplode(1) || (b47d && obj == shooter))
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
