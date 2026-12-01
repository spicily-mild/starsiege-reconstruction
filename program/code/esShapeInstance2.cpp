// Reconstruction (retail 1.000), Starsiege-only: the object-helper file after ESShapeInstance, retail 0x4bcff4-0x4bd620 (7 functions, no data;
// two floats 0.0f, 1.0f sit in the code at 0x4bd29c). Names are GUESSES (0.2).
// Bounds and evidence (shapeinstanc, 2026-12-01): the brief's range 0x4bbed8-0x4bd620 is two files (class_runs.csv 2026-11-23): ESShapeInstance
// ends at 0x4bcff4 (helper set 0x4bcf00-0x4bcff4 in helperSet_4bcf00.cpp); here the functions read +0x48 of an unrelated object (a Vehicle, a
// StaticShape-like one), called by Vehicle::aiChooseTarget/chooseManeuver/OrderAttack::process only. 0x4bd620 is ESPalette's vtable slot 5: next file.
#include "esShapeInstance_p.h"
#include "simCollision.h"
#include "simContainer.h"

// 0x4bcff4 (as vehicleOrders.h zoneClassOf)
int zoneClassOf(SimObject *obj)
{
   TargetObj *o = (TargetObj *)obj;
   {
      if (!o->getType().test(0x10000))
         return -1;
   }
   {
      if (o->getType().test(0x200))
         return o->count31c;
   }
   if (o->getType().test(0x1000))
      return o->int758;
   return 0;
}

// 0x4bd058 (GUESS name targetWeapons 0.2)
int targetWeapons(SimObject *obj)
{
   TargetObj *o = (TargetObj *)obj;
   if (!o->getType().test(0x10000))
      return 0;
   if (o->getType().test(0x200))
   {
      WeaponsRef *w = o->weapons318;
      if (w && w->mounts)
         return (int)w;
      else
         return 0;
   }
   else if (o->getType().test(0x800000))
      return o->intfa0;
   else
      return 0;
}

// 0x4bd0d0 (as vehicle_p.h sub_4bd0d0: the position of an object). NOT EXACT (stop rule): retail returns `out` after copying through a stack
// temporary the way `Point3F f(SimObject *)` (return by value, same machine code at the call sites, other mangled name) does; that form matches but for
// the temporary of the def204->off48 argument (retail copies it from [edx+0x48]; ours adds 0x48 to edx first). The pointer form keeps the name the swapped
// caller vehicle_p2d.cpp links; its tail stores all three dwords before `mov eax, ebx` (retail interleaves).
Point3F *sub_4bd0d0(SimObject *obj, Point3F *out)
{
   TargetObj *o = (TargetObj *)obj;
   Point3F p(0, 0, 0);
   if (!o->getType().test(0x10000))
   {
      return &(*out = p);
   }
   if (o->getType().test(0x200))
   {
      Point3F off = o->def204->off48;
      m_mul(off, o->getTransform(), &p);
   }
   else
   {
      if (o->getType().test(0x1000))
      {
         p = o->node5fc->pos->v;
         p += o->getTransform().p;
      }
   }
   return &(*out = p);
}

// 0x4bd1e4 (GUESS name targetHealth 0.3): 0 for a non-vehicle-like object, the Damage fraction of part 0x40 for a Vehicle, 1 - f210/f20c for a
// StaticShape-like object that is not flagged (1 when f20c is not positive), else 0
float targetHealth(SimObject *obj)
{
   TargetObj *o = (TargetObj *)obj;
   if (!o->getType().test(0x10000))
      return 0.0f;
   if (o->getType().test(0x200))
      return o->obj234.getHealthFraction(0x40);
   if (o->getType().test(0x1000))
   {
      if (o->intact())
      {
         if (o->f20c <= 0.0f)
            return 1.0f;
         return 1.0f - o->f210 / o->f20c;
      }
      return 0.0f;
   }
   return 0.0f;
}

// 0x4bd2a4 (GUESS name sideClear 0.2): the side code `code` (a team bit 1/2/4/8, or one of the four ids 0x1fc46..0x1fc49) has no hostile object
// within `radius` of `obj`: the objects of type 0x10000 around it are tested by the team byte of their kind (type 0x800000: +0x360, or, when
// `anyKind` is set or the object is no 0x800000 one, a not removed, not cloaked (0x2000000) vehicle (0x200) with no def flag: +0x428)
bool sideClear(int code, SimObject *obj, bool anyKind, float radius)
{
   unsigned char side;
   switch (code)
   {
      case 1: case 2: case 4: case 8:
         side = (unsigned char)code;
         break;
      case 0x1fc46:
         side = 1;
         break;
      case 0x1fc48:
         side = 2;
         break;
      case 0x1fc47:
         side = 4;
         break;
      case 0x1fc49:
         side = 8;
         break;
      default:
         side = 0;
   }
   Point3F pos;
   SimMovement *m = dynamic_cast<SimMovement *>(obj);
   if (m)
      pos = m->getTransform().p;
   else
   {
      SimObjectTransformQuery q;
      q.type = 0x401;
      if (obj->processQuery(&q))
         pos = q.tmat.p;
   }
   SimContainer *root = (SimContainer *)obj->getManager()->findObject(7);
   if (!root)
      return false;
   SimContainerList list;
   SimContainerQuery query;
   query.id = obj->getId();
   query.type = -1;
   query.mask = 0x10000;
   query.box.fMin = pos;
   query.box.fMax = pos;
   query.box.fMin -= radius;
   query.box.fMax += radius;
   root->findIntersections(query, &list);
   bool ok = true;
   for (int i = 0; ok && i < list.size(); i++)
   {
      TargetObj *c = (TargetObj *)list[i];
      if (!c->isRemoved())
      {
         if (!anyKind && c->getType().test(0x800000))
         {
            if (c->getType().test(0x10000))
               ok &= !isHostileTo(c->team360, side);
         }
         else if (c->getType().test(0x200))
         {
            if (!c->getType().test(0x2000000) && !c->def204->flag0c)
               ok &= !isHostileTo(c->team428, side);
         }
      }
   }
   return ok;
}

// 0x4bd5bc (GUESS 0.3, as vehicleOrders.h Vehicle::getZoneClass): the slot of this vehicle's id in the list of its target (the vector of a Vehicle, or a
// StaticShape's target table), 0 without a target or when not found
int Vehicle::getZoneClass()
{
   TargetObj *t = attackTarget;
   if (t == 0)
      return 0;
   if (t->getType().test(0x200))
   {
      int r = ((Vehicle *)t)->sub_46fc80(id);
      if (r != -1)
         return r;
   }
   else if (t->getType().test(0x1000))
   {
      int r = ((StaticShape *)t)->findTarget(id);
      if (r != -1)
         return r;
   }
   return 0;
}
