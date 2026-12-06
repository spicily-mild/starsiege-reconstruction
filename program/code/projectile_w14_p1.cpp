// Reconstruction (part 1 of projectile_w14, Starsiege-only): retail 1.000 0x44bfc8 (1564 B). See projectile_w14.cpp for bounds. Names are GUESSES.
#include "code/projectile_w14.h"

// 0x44bfc8 (guess 0.2): for every object of the list, collides a sphere (radius r2) at *pos with the object's high-detail images, groups
// the contact surfaces by their `part`, picks the nearest point of each group and delivers the damage event (damage scaled by
// (1 - (dist-1)/r2)^2, momentum along the offset, faded by distance, times r1) with that one surface in the collision info.
void ssApplyRadiusDamage(const Point3F *pos, const Point3F &dir, SimDamageEvent *ev, float r2, float r1, SimContainerList *list, SimManager *m)
{
   float baseDamage = ev->damageValue;
   static SimCollisionSphereImage sphere;
   sphere.radius = r2;
   sphere.center = *pos;
   sphere.transform.identity();
   CollisionSurfaceList surfaces;
   SimCollisionInfo info;
   ev->collisionInfo = &info;
   ProjShooter *sh = (ProjShooter *)m->findObject(ev->origin);
   ev->collisionInfo->object = sh;
   ev->team = 0;
   if (sh)
   {
      if (sh->flags() & 0x200)
         ev->team = sh->i428;
      if (sh->flags() & 0x800000)
         ev->team = sh->b360;
   }
   for (int i = 0; i < list->size(); i++)
   {
      SimCollisionImageQuery iq;
      iq.detail = SimCollisionImageQuery::High;
      if ((*list)[i]->processQuery(&iq))
      {
         bool first = true;
         bool flipped = false;
         for (int j = 0; j < iq.count; j++)
         {
            surfaces.clear();
            if (SimCollisionImage::test(&sphere, iq.image[j], &surfaces))
            {
               ev->collisionInfo->surfaces.tWorld = surfaces.tWorld;
               ev->collisionInfo->surfaces.tLocal = surfaces.tLocal;
               int k = 0;
               while (k < surfaces.size())
               {
                  float best = r2 * r2;
                  int hit;
                  bool found = false;
                  bool flag = false;
                  int prev = k;
                  while (k < surfaces.size())
                  {
                     if (surfaces[k].part != surfaces[prev].part)
                        break;
                     prev = k;
                     k++;
                     if (!flag)
                     {
                        Point3F p;
                        m_mul(surfaces[prev].position, surfaces.tWorld, &p);
                        p -= *pos;
                        float d2 = p.x * p.x + p.y * p.y + p.z * p.z;
                        if (d2 < best)
                        {
                           found = true;
                           hit = prev;
                           if (d2 < 1.0f)
                           {
                              Point3F *mvp = &ev->mv;
                              flag = true;
                              best = 1.0f;
                              m_mul(surfaces[prev].normal, (RMat3F &)surfaces.tWorld, mvp);
                              ev->mv.neg();
                           }
                           else
                           {
                              best = d2;
                              ev->mv = p;
                           }
                        }
                     }
                  }
                  if (!found)
                     continue;
                  ev->collisionInfo->object = (*list)[i];
                  ev->collisionInfo->image = iq.image[j];
                  ev->collisionInfo->imageIndex = j;
                  float dist = m_sqrt(best);
                  if (first)
                  {
                     ev->mv *= 1.0f / dist;
                     ev->mv *= 1.0f - dist / r2;
                     ev->mv *= 0.5f;
                     if (flag)
                     {
                        ev->mv += dir;
                     }
                     ev->mv *= r1;
                  }
                  else if (flag && !flipped)
                  {
                     ev->mv.x = dir.x;
                     ev->mv.y = dir.y;
                     ev->mv.z = dir.z;
                     ev->mv *= r1;
                  }
                  else
                     ev->mv.set(0.1f, 0, 0);
                  if (flag)
                     flipped = true;
                  float sc = 1.0f - (dist - 1.0f) / r2;
                  sc = sc * sc;
                  ev->damageValue = sc * baseDamage;
                  ev->collisionInfo->surfaces.clear();
                  ev->collisionInfo->surfaces.push_back(surfaces[hit]);
                  (*list)[i]->processEvent(ev);
                  first = false;
               }
            }
         }
      }
   }
}
