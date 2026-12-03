// Reconstruction (partial file re2 of projectile, Starsiege-only): retail 1.000 0x44bec8 (guess name ssRadiusDamage, declared in staticShape_p.h).
#include "staticShape_p.h"
#include <simBase.h>
#include <simContainer.h>
#include <simCollision.h>

// 0x44bfc8 (1564 B, not reconstructed yet; GUESS 0.2 name): applies the damage event to every object of the list inside the radius.
void ssApplyRadiusDamage(const Point3F *pos, const Point3F &dir, SimDamageEvent *ev, float r2, float r1, SimContainerList *list, SimManager *m);

// inline helpers (guess: the retail copies the float argument into a local of the frame once per use)
static inline void shrink(Point3F &p, float r)
{
   p.x -= r;
   p.y -= r;
   p.z -= r;
}
static inline void grow(Point3F &p, float r)
{
   p.x += r;
   p.y += r;
   p.z += r;
}

// 0x44bec8 (guess 0.2): collects the objects of the container (id 7) inside the box pos +- r2 that match the mask `table`, except the
// source object, and hands them to 0x44bfc8.
void ssRadiusDamage(const Point3F *pos, const Point3F &dir, int table, float r2, float r1, SimDamageEvent *ev, int src, SimManager *m)
{
   SimContainer *root = (SimContainer *)m->findObject(7);
   SimContainerQuery q;
   SimContainerList list;
   q.id = src;
   q.type = -1;
   q.mask = table;
   q.box.fMin = q.box.fMax = *pos;
   shrink(q.box.fMin, r2);
   grow(q.box.fMax, r2);
   root->findIntersections(q, &list);
   if (list.empty())
      return;
   ssApplyRadiusDamage(pos, dir, ev, r2, r1, &list, m);
}
