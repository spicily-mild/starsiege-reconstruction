// Reconstruction (part vc2 of the HudMapView file, Starsiege-only; retail 1.000 0x50e648-0x50e8ec: the map's "nearest enemy" icon; 161st run bf_hudbase_a). GUESS name 0.2.
// 0x50e648 (eax = the map, edx = the vehicle): when an icon of the list that is a vehicle (flags 0x200) is of a team hostile to the vehicle's team and is not the
// vehicle itself, nothing is added. Otherwise a container query (mask 0x200, a box of +-1e6 around nothing, excluding the vehicle's id) lists the vehicles; the nearest
// one that is not hidden (type bit 0x4000, object flag bits 3), is hostile and is not the vehicle gets an icon (0x50d438 fills it, 0x50e500 the range and name).
#include "code/hudHover_p.h"
#include "vehicle_p.h"
#include "simContainer.h"
#include <m_point.h>
#include <m_dot.h>

namespace SimGui
{

char iconFill(HudMapView *map, HudMapIcon *icon, SimObject *obj, int kind);   // 0x50d438 (GUESS 0.2; not yet written)
void iconRange(HudMapView *map, HudMapIcon *icon, SimObject *obj, unsigned char team);   // 0x50e500 (simGuiHudBase_vc1.cpp)
void nearestEnemy(HudMapView *map, Vehicle *self);   // 0x50e648 (GUESS 0.2)

struct EnemyView : public Vehicle   // access to the protected members (stand-in, GUESS 0.2)
{
   bool visibleEnemy() { return !(getType() & 0x4000) && !isRemoved(); }   // type +0x48, flags +0x10
   unsigned char team() { return (unsigned char)unk428; }
};
struct MapAccess : public HudMapView { SimManager *mgr() { return manager; } };

static inline unsigned char teamOf(Vehicle *v) { return (unsigned char)v->unk428; }
static inline bool hostileTo(unsigned char other, unsigned char mine)
{
   if (!other || !mine)
      return false;
   return (hostileMask[mapKindIndex(other)] & mine) != 0;
}

// 2026-12-05 hud round (97.4%, not moved): retail builds isRemoved() as bool (setne/and 1), then bool of that again, with jne to skip; ours uses je/xor/jmp/mov 1.
// Tried: != 0, (bool), ?:, ==false, local bool, hidden()/gone() helpers, || form: none moved it. Also mov edx,7 sits after the loop-exit test in retail.
void nearestEnemy(HudMapView *map, Vehicle *self)
{
   for (int i = 0; i < map->icons.size(); i++)
   {
      if (map->icons[i].flags & 0x200)
         if (hostileTo(map->icons[i].kind, teamOf(self)) && map->icons[i].id != self->getId())
            return;
   }
   SimContainer *root = static_cast<SimContainer *>(static_cast<MapAccess *>(map)->mgr()->findObject(7));
   SimContainerQuery q;
   SimContainerList list;
   q.id = self->getId();
   q.type = -1;
   q.mask = 0x200;
   q.detail = 0;
   q.box.fMin.x = -1000000.0f;
   q.box.fMin.y = -1000000.0f;
   q.box.fMin.z = -1000000.0f;
   q.box.fMax.x = 1000000.0f;
   q.box.fMax.y = 1000000.0f;
   q.box.fMax.z = 1000000.0f;
   root->findIntersections(q, &list);
   float best = 1e11f;
   Vehicle *found = 0;
   for (SimContainerList::iterator it = list.begin(); it != list.end(); it++)
   {
      Vehicle *o = (Vehicle *)*it;
      if (static_cast<EnemyView *>(o)->visibleEnemy())
      {
         if (hostileTo(teamOf(o), teamOf(self)) && o != self)
         {
            Point3F d = o->getTransform().p - self->getTransform().p;
            float dist = m_dot(d, d);
            if (dist < best)
            {
               best = dist;
               found = o;
            }
         }
      }
   }
   if (found)
   {
      HudMapIcon ic;
      iconFill(map, &ic, found, 5);
      iconRange(map, &ic, found, teamOf(self));
      map->icons.push_back(ic);
   }
}

}
