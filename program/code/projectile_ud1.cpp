// Reconstruction (draft ud1 of projectile, Starsiege-only): retail 1.000 0x44b750 (668 B), 160th wg_proj_a, NOT swapped (strict 93.6% try_func; -S 96.4%: remaining diff is the pointer register of the box copy (retail ecx, mine eax) and the static-local dtor tail). Names are guesses (0.2).
#include "code/projectile_ud.h"
#include <simContainer.h>
#include <simCollision.h>
#include <m_mul.h>
#include <m_point.h>
extern unsigned projMaskC;   // retail 0x6b9cbc (GUESS name 0.2)
static inline bool listEmpty(SimContainerList &l) { return l.size() == 0; }
static inline void setP(Point3F &d, Point3F &s) { d.x = s.x; d.y = s.y; d.z = s.z; }
bool Projectile::probeSphere(Point3F *pos)
{
   SimContainerQuery query;
   SimContainer *root = (SimContainer *)manager->findObject(7);
   SimContainerList list;
   if (b409)
      query.id = -1;
   else
      query.id = shooterId;
   query.type = -1;
   query.mask = projMaskC;
   query.box.fMax = *pos;
   Point3F *mp = &query.box.fMax;
   query.box.fMin.x = mp->x;
   query.box.fMin.y = mp->y;
   query.box.fMin.z = mp->z;
   float r = data->f124;
   query.box.fMin.x -= r;
   query.box.fMin.y -= r;
   query.box.fMin.z -= r;
   float r2 = data->f124;
   query.box.fMax.x += r2;
   query.box.fMax.y += r2;
   query.box.fMax.z += r2;
   root->findIntersections(query, &list);
   if (listEmpty(list))
      return false;
   static SimCollisionSphereImage sphere;
   sphere.radius = data->f124;
   sphere.center = *pos;
   sphere.transform.identity();
   CollisionSurfaceList surfaces;
   SimCollisionImageQuery iq;
   for (int i = 0; i < list.size(); i++)
   {
      iq.detail = SimCollisionImageQuery::High;
      if (list[i]->processQuery(&iq))
         for (int j = 0; j < iq.count; j++)
            if ((surfaces.clear(), SimCollisionImage::test(&sphere, iq.image[j], &surfaces)))
               return true;
   }
   return false;
}
