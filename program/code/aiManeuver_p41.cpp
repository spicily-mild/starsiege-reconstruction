// Reconstruction (partial file p41 of the AI pilot maneuver file, Starsiege-only; retail 1.000 0x428668, 1740 B, ret 8). Names are GUESSES (0.2).
// (hit is a NavHit *, out a NavRay *: written with casts at each use, void * parameters keep the mangled name aiManeuver_p21.cpp calls; a typed local copy costs 49 points)
// The probe test behind the look-ahead 0x428d34 and the fan 0x427d30: a line-of-sight query (SimContainer::findLOS, a SimContainerQuery whose box holds the
// ray's two end points, id = the pilot's own vehicle, mask 0x3200) from ray->start to ray->p, both taken from the vehicle's frame into the world (negated
// when avoid.unkBC, with the vehicle's z raised by self.unk10 first: the same ray mirrored for reversing, GUESS). `out`, when given, receives the world
// ray. When avoid.unkC0 is set the world direction is made perpendicular to that vector (two cross products) and the end point is rebuilt at the same
// length. With `flag` and no hit the query is repeated at the vehicle's height + 3 and mask 2. A hit is dismissed (returns false) when its object is on the
// ignore list aiObjList (console command localNavIgnoreObject), or is a type-2 object whose surface normal.z is above cos(35 degrees) (walkable ground), or
// is the Ram target (maneuver 3), or is a moving vehicle (type 0x200, speed >= 3) that is not on the way: member of the target's group when the maneuver
// is 7 (Formation) or sub_427fb8 (the path-meets-vehicle test) says no. Otherwise the hit record gets the object, its world position and normal and the distance
// from the pilot; true when that distance less the pilot's width is under goal.unk64.
#include "aiManeuver_p.h"
#include <m_mul.h>
#include <m_dot.h>
#include <m_dist.h>
#include <math.h>

extern VectorPtr<SimObject *> aiObjList;   // retail 0x71e474 (as aiManeuver_p15.cpp)
bool sub_427fb8(Vehicle *a, Vehicle *b);
int *findInt(int *first, int *last, int *value);   // retail 0x42d8f0 (aiManeuver_p12.cpp)

// GUESS 0.2: a SimSet-like group object: its member list (size +0x4c, data +0x58) read by 0x428668 through the +0x40 member of the target
struct NavGroupView { char pad00[0x4c]; VectorPtr<SimObject *> list; };
// GUESS: the find template of retail 0x42d8f0 (twin job03) as an inline wrapper with by-value parameters (retail keeps first, last and value in frame temporaries)
static inline SimObject **findObj(SimObject **first, SimObject **last, SimObject *value) { return (SimObject **)findInt((int *)first, (int *)last, (int *)&value); }
struct NavObjView : public SimMovement { };

bool Navigator::sub_428668(NavRay *ray, void *hit, bool flag, void *out)
{
   if (unk08)
      return false;
   SimCollisionInfo info;
   SimContainerQuery query;
   query.id = self.vehicle->getId();
   query.type = -1;
   query.mask = 0x3200;
   if (avoid.unkBC)
   {
      TMat3F tm = self.vehicle->getTransform();
      tm.p.z = self.unk10f + tm.p.z;
      Point3F a = ray->start;
      a.x = -1.0f * a.x;
      a.y = -1.0f * a.y;
      a.z = -1.0f * a.z;
      m_mul(a, tm, &query.box.fMin);
      a = ray->p;
      a.x = -1.0f * a.x;
      a.y = -1.0f * a.y;
      a.z = -1.0f * a.z;
      m_mul(a, tm, &query.box.fMax);
   }
   else
   {
      m_mul(ray->start, self.vehicle->getTransform(), &query.box.fMin);
      m_mul(ray->p, self.vehicle->getTransform(), &query.box.fMax);
   }
   if (out)
   {
      ((NavRay *)out)->start = query.box.fMin;
      ((NavRay *)out)->p = query.box.fMax;
   }
   if (avoid.unkC0)
   {
      Point3F d = query.box.fMax;
      d -= query.box.fMin;
      float len = d.lenf();
      Point3F t;
      m_cross(d, *(Point3F *)avoid.unkC0, &t);
      m_cross(t, *(Point3F *)avoid.unkC0, &d);
      d.normalizef();
      d *= len;
      query.box.fMax = query.box.fMin;
      query.box.fMax -= d;
   }
   SimContainer *root = 0;
   root = findObject(self.vehicle->getManager(), 7, root);
   bool found = root->findLOS(query, &info);
   if (flag && !found)
   {
      query.box.fMin.z = self.vehicle->getTransform().p.z + 3.0f;
         query.box.fMax.z = query.box.fMin.z;
      query.mask = 2;
      found = root->findLOS(query, &info);
   }
   if (found)
   {
      ((NavHit *)hit)->obj = (SimContainer *)info.object;
      bool moving;
   bool skip = false;
      for (int i = 0; i < aiObjList.size(); i++)
         if (aiObjList[i] == ((NavHit *)hit)->obj)
         {
            skip = true;
            break;
         }
      if (!skip && (((NavHit *)hit)->obj->getType() & 2))
         if (cos(0.61086524f) < info.surfaces[0].normal.z)
            skip = true;
         if (!skip && man.maneuver == 3 && ((NavHit *)hit)->obj == tgt.target)
         skip = true;
      else
         moving = (((NavHit *)hit)->obj->getType() & 0x200) && ((NavObjView *)((NavHit *)hit)->obj)->getLinearVelocity().lenf() >= 3.0f;
      if (!skip && moving && tgt.target)
      {
         bool fl = false;
         NavGroupView *grp = *(NavGroupView **)((char *)tgt.target + 0x40);
         if (tgt.target->getType() & 0x200)
            fl = *(int *)((char *)tgt.target + 0x314) != 0x800;
         if (!fl && man.maneuver == 7 && grp)
            if (findObj(grp->list.begin(), grp->list.end(), ((NavHit *)hit)->obj) != grp->list.end())
               skip = true;
      }
      if (!skip && moving)
         skip = !sub_427fb8(self.vehicle, (Vehicle *)((NavHit *)hit)->obj);
      if (!skip)
      {
         m_mul(info.surfaces[0].position, info.surfaces.tWorld, &((NavHit *)hit)->pos);
         Point3F d = ((NavHit *)hit)->pos;
         ((NavHit *)hit)->t = (d -= self.vehicle->getTransform().p).lenf();
         if (((NavHit *)hit)->t - self.unk10f < goal.unk64)
         {
            m_mul(info.surfaces[0].normal, RMat3F(info.surfaces.tWorld), &((NavHit *)hit)->normal);
            return true;
         }
      }
   }
   return false;
}
// STATE (aiman9, 2026-12-02): 97.3% strict (port_file/funcdiff, 1740 B = retail's size), 99.0% under -S: REGISTERS only, NOT swapped (functional). The one open place is the
// distance of the hit: retail keeps `&hit->pos` (esi) and the vehicle's position pointer (edi) in registers loaded after the m_mul call, ours loads the hit pointer into eax.
// Tried (all 96-97% or worse): m_distf(hit->pos, p), a named pointer/reference for either point, a named float, `Point3F &hp` reused by the m_mul call.
// Found on the way: `tgt.target` written out (no local) gives retail's edx/eax allocation (91.6% -> 97.3%); `bool moving` declared before `bool skip` gives retail's
// byte slots; `if (found) {...} return false;` shares the false exit with its destructor call; `d *= len` (Point3F::operator*=(float), by-value temp [ebp-0x14]);
// m_cross twice with `*(Point3F *)avoid.unkC0` written out each time (a local pointer gets CSE'd, retail reloads +0xc0 twice);
// `fMin.z = ...; fMax.z = fMin.z;` as two statements (a chain gives fst); an inline wrapper with by-value parameters around findInt (first/last/value temps).
