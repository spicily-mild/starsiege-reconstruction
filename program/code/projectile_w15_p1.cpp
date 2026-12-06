// Reconstruction (part 1 of projectile_w15, Starsiege-only): retail 1.000 0x44b1fc (956 B), the projectile against the terrain: a sphere
// query on the terrain (SimTerrain at manager id 8), then, when the shot passes under the surface, a GridCollision line test. Names are GUESSES.
#include "projectile_w15_p.h"

// 0x44b1fc (guess 0.3 name terrainHit): from/to = the segment the projectile moved on, surf = the terrain surface under `to` (SimTerrain
// getSurfaceInfo fills it). Returns true when the position was clipped to the surface (surf.position set). b3a9 = "was above ground last time".
bool Projectile::terrainHit(Point3F *from, Point3F *to, CollisionSurface *surf)
{
   SimTerrain *terr = dynamic_cast<SimTerrain *>(manager->findObject(8));
   if (!terr)
      return false;
   if (terr->getSurfaceInfo(*(Point2F *)to, surf) && surf->position.z >= to->z)
   {
      if (b3a9)
      {
         GridFile *gf = terr->getGridFile();
         TMat3F tm = terr->getInvTransform();
         GridCollision gc(gf, &tm);
         if (!gc.collide(*from, *to, true, false))
         {
            b3a9 = false;
            return false;
         }
      }
      else
         return false;
      b3a9 = false;
      if (canExplode(2))
      {
         bounce(&surf->normal, &surf->position);
         to->z = surf->position.z + 0.5f;
         b3a9 = true;
      }
      else if (!data->b134)
      {
         Point3F a = *from;
         Point3F d = *to;
         d -= *from;
         Point3F n1 = *from;
         n1 -= Point3F(to->x, to->y, surf->position.z);
         Point3F n2 = *from;
         n2 -= *to;
         float t = m_dot(surf->normal, n1) / m_dot(surf->normal, n2);
         d.x *= t;
         d.y *= t;
         d.z *= t;
         a += d;
         surf->position = a;
         return true;
      }
      else
      {
         setLinearVelocity(Point3F(0, 0, 0));
         forceMask &= ~1;
         to->z = surf->position.z + 0.5f;
         b3a9 = true;
      }
   }
   else
      b3a9 = true;
   return false;
}
