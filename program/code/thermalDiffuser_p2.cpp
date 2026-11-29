// Reconstruction (Starsiege-only; class run "ecmthermal" 2026-11-29). PARTIAL file thermalDiffuser_p2.cpp: GUESS name, continues thermalDiffuser_p1.cpp
// (0x40ea60-0x40eb40) with the rest of the ToggledSystem file (Vehicle +0x3fc): retail 0x40eb40-0x40eeb0, a byte twin of ecm_p2.cpp
// (copied from it with ProbeA -> ToggledSystem, sub_40e5d0 -> setActive): tick 0x40eb40 (toggledTick, free function, GUESS), setData
// 0x40eda8 (sub_40eda8), find-or-create 0x40edf4, static pair 0x40ee80/0x40eea0 (Vector at BSS 0x71dc28, Random 0x71dc38). The tick reuses the
// ECM file's communal RVector<SimContainer*> helpers 0x40e9a0.. (no own copy here). See ecm_p2.cpp for the evidence and the notes.
#include "ecmthermal_p.h"

VectorPtr<EcmRecord *> toggledRecords;            // BSS 0x71dc28 (initialiser 0x40e970 with 5, destructor 0x40e990)
Random toggledRandom;                              // BSS 0x71dc38 (default seed 0x8377)

// 0x40eb40
void toggledTick(ToggledSystem *self, Point3F *pos, SimContainer *root, float dt, Obj9c8 *reactor)
{
   if (self->on && !self->ready)
   {
      self->setActive(false, reactor);
      return;
   }
   self->drain = 0;
   if (self->on && root && self->q10)
   {
      int before = (int)self->timer;
      self->timer += dt;
      int after = (int)self->timer;
      if (after != before)
      {
         SimContainerQuery query;
         SimContainerList list;
         query.id = -1;
         query.type = -1;
         query.mask = 0x20000000;
         query.box.fMin = query.box.fMax = *pos;
         float r = self->q10->radius;
         query.box.fMin.x -= r;
         query.box.fMin.y -= r;
         query.box.fMin.z -= r;
         float r2 = self->q10->radius;
         query.box.fMax.x += r2;
         query.box.fMax.y += r2;
         query.box.fMax.z += r2;
         root->findIntersections(query, &list);
         for (int i = 0; i < list.size(); i++)
         {
            Projectile *p = (Projectile *)list[i];
            if (p->data->b10a)
            {
               SimObject *shooter = p->b47d ? p->shooter : 0;
               if (shooter == self->owner)
               {
                  Point3F d = p->getTransform().p - *pos;
                  float chance = 1.0f - m_dot(d, d) / (self->q10->radius * self->q10->radius);
                  chance = self->q10->strength * chance;
                  if (toggledRandom.getFloat(0.0f, 1.0f) * toggledRandom.getFloat(0.0f, 1.0f) < chance)
                     p->kill(0, 2);
               }
            }
         }
      }
   }
}


void ToggledSystem::sub_40eda8(int a, int b)           // 0x40eda8 (setData)
{
   q10 = 0;
   r14 = 0;
   for (int i = 0; i < toggledRecords.size(); i++)
      if (a == toggledRecords[i]->id)
      {
         q10 = (ThermalDiffuserDefinition *)toggledRecords[i];
         *(int *)&r14 = b;   // r14 is the part (Damage::Component *, vehicle_p.h); b an int as the swapped caller passes it
         return;
      }
}

EcmRecord *findToggledRecord(int id)               // 0x40edf4 (GUESS 0.3: as shieldState.cpp's findShieldDefinition 0x466bf8)
{
   int i;
   for (i = 0; i < toggledRecords.size(); i++)
      if (id == toggledRecords[i]->id)
         return toggledRecords[i];
   EcmRecord *d = new EcmRecord;
   toggledRecords.push_back(d);
   return d;
}
