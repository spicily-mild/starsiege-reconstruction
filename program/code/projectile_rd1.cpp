#include "code/projectile_q.h"
#include <simContainer.h>
#include <simCollision.h>
#include <simTerrain.h>
#include <m_mul.h>
#include <m_point.h>
float Projectile::probeTerrain(Point3F *normal)
{
   Point3F pos = *(Point3F *)&getTransform().p;
   float h = -2000.0f;
   CollisionSurface surf;
   normal->x = 0.0f;
   normal->y = 0.0f;
   normal->z = 1.0f;
   pos.z += 3.0f;
   SimTerrain *terr = (SimTerrain *)manager->findObject(8);
   if (terr)
   {
      if (terr->getSurfaceInfo(*(Point2F *)&pos, &surf))
      {
         h = surf.position.z;
         *normal = surf.normal;
      }
   }
   bool below = pos.z < h;
   SimContainer *root = (SimContainer *)manager->findObject(7);
   SimContainerQuery query;
   query.type = -1;
   query.mask = 0x2000;
   query.box.fMin = pos;
   query.box.fMax = pos;
   if (below)
      query.box.fMax -= Point3F(0.0f, 0.0f, 2000.0f);
   else
      query.box.fMax.z = h;
   SimCollisionInfo info;
   if (root->findLOS(query, &info, 2))
   {
      info.surfaces[0].transform(info.surfaces.tWorld);
      h = info.surfaces[0].position.z;
      *normal = info.surfaces[0].normal;
   }
   return h;
}
