// Reconstruction (retail 1.000), Starsiege-only: Sensor::sub_54d938, the contact scan of a vehicle's sensor (first draft, sensorw16, 2026-12-05).
// Bounds: retail 0x54d938-0x54de0c (1236 B; the float constants 0x54ddf8-0x54de0c, 1.0 / 50.0 / 0.0 / 10.0 / 8.0, follow the code in _TEXT).
// It sits in unit B of the 1999 file family of sensor_w15.cpp (see sensor_w15_p.h): after the hit-chance test 0x54d6d0, the position
// getter 0x54d884 and 0x54d8fc, before 0x54de0c/0x54de90 and the table init 0x54df94; the file's data (gTeam6e720c at 0x6e720c) is
// defined by the swapped sensor_w15_p1.cpp. Nothing of this function is swappable alone (the unit's neighbours are not exact); the file
// is a first draft.
// What it does (decompile + disassembly): ORs `zero` into flag20; when the source's +0x1c changed re-times via sub_54de90; steps the
// timer; when the timer tripped or flag20 is set, finds the container 7 of the vehicle's manager, optionally skips the scan by chance
// (source f1c * count40 < 1: (int)(v*50)+50 < rand()%100 returns true early), then builds the query box (id = vehicle id, mask 0x20000,
// the vehicle position +- the mode's range), calls findIntersections (vtable +0x8c), asks the vehicle for query 0x493 (SensorQuery, own
// signature), then each hit not deleted, which is not a hidden vehicle (type 0x200 and f5d4 bit 2 clear), answers query 0x493, is
// detected (0x54d6d0) and, in mode on == 1, visible (findLOS vtable +0x90, mask 2, from the vehicle position 8 m up to the contact 10 m up),
// is pushed on contacts; last queryCopy goes to gTeam6e720c and the contacts are sorted by blipCompare 0x54d448 (m_qsort 0x55ced4).
// sources.py: SimContainerQuery/SimCollisionInfo: Tribes simContainer.h/simCollision.h (query.detail left unset by retail, as esBeam p18).
#include "sensor_w16_p.h"
#include <m_qsort.h>
#include <stdlib.h>

extern unsigned char gTeam6e720c;                 // 0x6e720c (sensor_w15_p1.cpp, swapped)
int __cdecl blipCompare(const void *pa, const void *pb);   // 0x54d448 (sensor_w15_p1.cpp, swapped)

static inline float addf(float a, float b) { return a + b; }   // GUESS 0.1: an inline of the 1999 headers (retail copies the argument)

static inline void pushBlip(Vector<Sensor::Blip> &c, Sensor::Blip &b)
{
   c.increment();
   Sensor::Blip *e = c.end();
   e[-1].x = b.x;
   e[-1].y = b.y;
   e[-1].z = b.z;
   e[-1].dist = b.dist;
   e[-1].id = b.id;
   e[-1].team = b.team;
   e[-1].score = b.score;
   e[-1].type = b.type;
}

bool Sensor::sub_54d938(Vehicle *v, char zero, Point3F pos, float dt)
{
   flag20 |= zero;
   if (src3c != 0 && src3c->f1c != f38)
   {
      sub_54de90();
      f38 = src3c->f1c;
   }
   timer.update(dt);
   if (ref == 0 || (src3c != 0 && src3c->off20 != 0))
   {
      contacts.clear();
      return false;
   }
   if (timer || flag20)
   {
      SimContainer *root = (SimContainer *) ((SensorHit *) v)->manager->findObject(7);
      if (root == 0)
         return false;
      if (src3c != 0)
      {
         float v2 = src3c->f1c * count40;
         if (v2 < 1.0f)
         {
            int t = (int)(v2 * 50.0f) + 50;
            if (t < rand() % 100)
               return true;
         }
      }
      contacts.clear();
      SimContainerQuery query;
      query.id = ((SensorHit *) v)->id;
      query.type = -1;
      query.mask = 0x20000;
      query.box.fMin = pos;
      query.box.fMax = pos;
      query.box.fMin -= ref->modes[on].range;
      query.box.fMax += ref->modes[on].range;
      SimContainerList list;
      root->findIntersections(query, &list);
      SensorQuery sq;
      sq.type = 0x493;
      sq.g10 = 0.0f;
      sq.g14 = 0.0f;
      sq.flags = 0;
      ((SimObject *) v)->processQuery((SimQuery *) &sq);
      queryCopy = sq.id;
      Sensor::Blip blip;                       // the contact being built (0x20 B on the frame at retail ebp-0x90)
      blip.type = 0;
      for (int i = 0; i < list.size(); i++)
      {
         if (!list[i]->isRemoved())
         {
            Point3F d;
            sub_54d884(list[i], (Point3F *) &blip);
            blip.type = list[i]->getType();
            if (!blip.type.test(0x200) || (((SensorHit *) list[i])->f5d4 & 2) != 0)
            {
               SimContainer *o = list[i];
               blip.id = o->getId();
               if (o->processQuery((SimQuery *) &sq))
               {
                  blip.team = sq.id;
                  d = pos;
                  blip.dist = (d -= *(Point3F *) &blip).lenf();
                  if (blip.type.test(0x4000000))
                     sq.sig = 10.0f * sq.sig;
                  if (sub_54d6d0(&sq, &d, blip.dist))
                  {
                     if (on == 1)
                     {
                        SimCollisionInfo info;
                        SimContainerQuery lq;
                        lq.id = 0;
                        lq.type = 0;
                        lq.mask = 2;
                        lq.box.fMin.x = pos.x;
                        lq.box.fMin.y = pos.y;
                        lq.box.fMin.z = addf(8.0f, pos.z);
                        lq.box.fMax.x = blip.x;
                        lq.box.fMax.y = blip.y;
                        lq.box.fMax.z = addf(10.0f, blip.z);
                        if (!root->findLOS(lq, &info, 3))
                           pushBlip(contacts, blip);
                     }
                     else
                        pushBlip(contacts, blip);
                  }
               }
            }
         }
      }
      gTeam6e720c = queryCopy;
      if (contacts.size() != 0)
         m_qsort(contacts.address(), contacts.size(), 0x20, blipCompare);
   }
   flag20 = 0;
   return true;
}
