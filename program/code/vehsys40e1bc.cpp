// Reconstruction (Starsiege-only; run vehsys40d5, 2026-11-29). File name: PLACEHOLDER (GUESS 0.1: the energy parts at Vehicle +0xab0 / +0xac0).
// Retail 1.000 _TEXT 0x40e1bc-0x40e550: the fourth of four files (see vehsys40d560.cpp). It opens (after the swapped helper A copy 0x40e1a4,
// helperSet_40e1a4.cpp) with the constructor of PartBC (two objects, Vehicle +0xab0 and +0xac0) and ends with the static pair 0x40e4ac/0x40e4cc (the
// Vector of records at BSS 0x71d410 and a Random at 0x71d420 seeded 0x8377), the type descriptor 0x40e4dc and the SimDamageEvent destructor 0x40e534
// (slot 9 of the event vtable 0x6b5818, which 0x40e204's local event builds). The next file is ecm_p1.cpp (0x40e550).
// The class is vehicle_p.h CapacitorState (was PartBC through the overlay PartBCMem of vehsys40d5_p.h; headers109 2026-11-29), its record
// mountable_p.h CapacitorDefinition (was PartRec), `def` the Damage::Component (was PartDefn: f18 = maxHealth, f1c = health). All names GUESSES.
#include "vehicle_p.h"
#include <simDamageEv.h>

VectorPtr<CapacitorDefinition *> partRecs;                    // BSS 0x71d410 (static pair 0x40e4ac / 0x40e4cc) (external, not static: ~DatPlugin 0x4188d4 clears it, 2026-11-29)
static Random partRandom;                                // BSS 0x71d420 (seed 0x8377)

CapacitorState::CapacitorState()                                   // 0x40e1bc
{
   rec = 0;
   def = 0;
   energy = 0.0f;
   scale = 1.0f;
}

void CapacitorState::limit()                                  // 0x40e1d4
{
   if (def->health * scale * rec->f0b4 < energy)
      energy = def->health * scale * rec->f0b4;
}

bool CapacitorState::sub_40e204(float *f, Vehicle *v, float val, bool server)   // 0x40e204 (vehicle_p.h; GUESS 0.2)
{
   // (no local pointer: one changes the register use)
   if (rec == 0 || def == 0)
      return true;
   {
      limit();
      if (energy + *f > val)
      {
         energy = energy - (val - *f);
         *f = val;
      }
      else
      {
         *f = energy + *f;
         energy = 0.0f;
      }
      if (server)
      {
         if (partRandom.getFloat(0.0f, 1.0f) < rec->f0bc)
         {
            SimDamageEvent ev;
            ev.damageValue = -(*f + energy) * 0.3f;
            ev.damageType = 6;
            ev.collisionInfo = 0;
            v->processEvent(&ev);
            *f = 0.0f;
            energy = 0.0f;
            return false;
         }
      }
   }
   return true;
}

float CapacitorState::sub_40e338()                            // 0x40e338 (GUESS 0.2: the stored energy as a fraction of its cap; called by the HUD meter 0x51fea8)
{
   if (rec == 0 || rec->f0b4 == 0.0f || def == 0)
      return 0.0f;
   limit();
   return energy / rec->f0b4;
}

void CapacitorState::sub_40e37c(int id, int extra, Obj9c8 *o)    // 0x40e37c (vehicle_p.h; GUESS 0.2: setData; `extra` is a Damage::Component pointer, int there)
{
   CapacitorState *m = this;
   m->rec = 0;
   m->def = 0;
   m->scale = (extra != 0 && ((Damage::Component *) extra)->health > 0.0f) ? 1.0f / ((Damage::Component *) extra)->maxHealth : 1.0f;
   for (int i = 0; i < partRecs.size(); i++)
      if (id == partRecs[i]->id)
      {
         m->rec = partRecs[i];
         m->def = (Damage::Component *) extra;
         m->energy = m->rec->f0b4;
         o->add(&m->energy, 0, m->rec->f0b4, m->rec->f0b8);
         return;
      }
}

CapacitorDefinition *findCapacitorDefinition(int id)      // 0x40e420 (GUESS 0.2; was findPartRec; the creator, not in the brief's list)
{
   for (int i = 0; i < partRecs.size(); i++)
      if (id == partRecs[i]->id)
         return partRecs[i];
   CapacitorDefinition *r = new CapacitorDefinition;
   partRecs.push_back(r);
   return r;
}
