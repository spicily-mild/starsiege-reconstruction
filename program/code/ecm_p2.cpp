// Reconstruction (Starsiege-only; class run "ecmthermal" 2026-11-29). PARTIAL file ecm_p2.cpp: GUESS name, continues ecm_p1.cpp
// (0x40e550-0x40e630) with the rest of the ECM file (Vehicle +0x3e4, vehicle_p.h ProbeA): retail 0x40e630-0x40ea60.
// Functions: tick 0x40e630 (616 B; GUESS "ecmTick": while the ECM is on, it jams projectiles of the owner's team that come within
// the record's radius: kill chance product of two randoms < strength * (1 - d^2/r^2)), setData 0x40e898 (sub_40e898), find-or-create
// 0x40e8e4, static pair 0x40e970 (initialiser) / 0x40e990 (destructor), then the communal RVector<SimContainer*> helpers 0x40e9a0
// (ctor), 0x40e9c8 (dtor), 0x40e9f8 (setSize), 0x40ea3c (setArray) that the tick instantiates (the ToggledSystem file's tick reuses them).
// Evidence: Ghidra decompilation of retail 1.000; sources.py: SimContainerQuery/SimContainerList (Tribes simContainer.h), RVectorAlloc
// (recon/core RVecAlloc.cpp), shieldState.cpp's find-or-create twin 0x466bf8, projectile_p.h (Projectile +0x20c data, +0x3f0 shooter, +0x47d).
// The tick's object is a Projectile (container mask 0x20000000; +0x20c ProjDef, +0x47d flag byte, +0x3f0 shooter, kill(0,2) = 0x44998c).
// The member 'team' (+0xc) is compared with the projectile's shooter pointer: it is the owning vehicle, kept as int (vehicle_p.h).
// The tick is a free function (ProbeA has no tick declared in vehicle_p.h; header request: ProbeA::tick(Point3F*, SimContainer*, Obj9c8*, float)).
#include "ecmthermal_p.h"

VectorPtr<EcmRecord *> ecmRecords;            // BSS 0x71d81c (initialiser 0x40e970 with 5, destructor 0x40e990)
Random ecmRandom;                              // BSS 0x71d82c (default seed 0x8377)

// 0x40e630
void ecmTick(ProbeA *self, Point3F *pos, SimContainer *root, float dt, Obj9c8 *reactor)
{
   if (self->on && !self->ready)
   {
      self->sub_40e5d0(false, reactor);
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
            if (p->data->b109)
            {
               SimObject *shooter = p->b47d ? p->shooter : 0;
               if (shooter == self->owner)
               {
                  Point3F d = p->getTransform().p - *pos;
                  float chance = 1.0f - m_dot(d, d) / (self->q10->radius * self->q10->radius);
                  chance = self->q10->strength * chance;
                  if (ecmRandom.getFloat(0.0f, 1.0f) * ecmRandom.getFloat(0.0f, 1.0f) < chance)
                     p->kill(0, 2);
               }
            }
         }
      }
   }
}


void ProbeA::sub_40e898(int a, int b)           // 0x40e898 (setData)
{
   q10 = 0;
   r14 = 0;
   for (int i = 0; i < ecmRecords.size(); i++)
      if (a == ecmRecords[i]->id)
      {
         q10 = (ProbeData *)ecmRecords[i];
         *(int *)&r14 = b;   // r14 is the part (Damage::Component *, vehicle_p.h); b an int as the swapped caller passes it
         return;
      }
}

EcmRecord *findEcmRecord(int id)               // 0x40e8e4 (GUESS 0.3: as shieldState.cpp's findShieldDefinition 0x466bf8)
{
   int i;
   for (i = 0; i < ecmRecords.size(); i++)
      if (id == ecmRecords[i]->id)
         return ecmRecords[i];
   EcmRecord *d = new EcmRecord;
   ecmRecords.push_back(d);
   return d;
}
