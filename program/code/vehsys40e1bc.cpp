// Reconstruction (Starsiege-only; run vehsys40d5, 2026-11-29). File name: PLACEHOLDER (GUESS 0.1: the energy parts at Vehicle +0xab0 / +0xac0).
// Retail 1.000 _TEXT 0x40e1bc-0x40e550: the fourth of four files (see vehsys40d560.cpp). It opens (after the swapped helper A copy 0x40e1a4,
// helperSet_40e1a4.cpp) with the constructor of PartBC (two objects, Vehicle +0xab0 and +0xac0) and ends with the static pair 0x40e4ac/0x40e4cc (the
// Vector of records at BSS 0x71d410 and a Random at 0x71d420 seeded 0x8377), the type descriptor 0x40e4dc and the SimDamageEvent destructor 0x40e534
// (slot 9 of the event vtable 0x6b5818, which 0x40e204's local event builds). The next file is ecm_p1.cpp (0x40e550).
// PartBC's declared members (sub_40e204, sub_40e37c) are defined as PartBC's through the overlay PartBCMem (vehsys40d5_p.h). All names GUESSES.
#include "vehicle_p.h"
#include <simDamageEv.h>
#include "vehsys40d5_p.h"

static VectorPtr<PartRec *> partRecs;                    // BSS 0x71d410 (static pair 0x40e4ac / 0x40e4cc)
static Random partRandom;                                // BSS 0x71d420 (seed 0x8377)

PartBCMem::PartBCMem()                                   // 0x40e1bc
{
   rec = 0;
   def = 0;
   energy = 0.0f;
   scale = 1.0f;
}

void PartBCMem::limit()                                  // 0x40e1d4
{
   if (def->f1c * scale * rec->f0b4 < energy)
      energy = def->f1c * scale * rec->f0b4;
}

bool PartBC::sub_40e204(float *f, Vehicle *v, float val, bool server)   // 0x40e204 (vehicle_p.h; GUESS 0.2)
{
   // (the overlay is spelled out each time: a local pointer changes the register use)
   if (((PartBCMem *) this)->rec == 0 || ((PartBCMem *) this)->def == 0)
      return true;
   {
      ((PartBCMem *) this)->limit();
      if (((PartBCMem *) this)->energy + *f > val)
      {
         ((PartBCMem *) this)->energy = ((PartBCMem *) this)->energy - (val - *f);
         *f = val;
      }
      else
      {
         *f = ((PartBCMem *) this)->energy + *f;
         ((PartBCMem *) this)->energy = 0.0f;
      }
      if (server)
      {
         if (partRandom.getFloat(0.0f, 1.0f) < ((PartBCMem *) this)->rec->f0bc)
         {
            SimDamageEvent ev;
            ev.damageValue = -(*f + ((PartBCMem *) this)->energy) * 0.3f;
            ev.damageType = 6;
            ev.collisionInfo = 0;
            v->processEvent(&ev);
            *f = 0.0f;
            ((PartBCMem *) this)->energy = 0.0f;
            return false;
         }
      }
   }
   return true;
}

float PartBCMem::sub_40e338()                            // 0x40e338 (GUESS 0.2: the stored energy as a fraction of its cap; called by the HUD meter 0x51fea8)
{
   if (rec == 0 || rec->f0b4 == 0.0f || def == 0)
      return 0.0f;
   limit();
   return energy / rec->f0b4;
}

void PartBC::sub_40e37c(int id, int extra, Obj9c8 *o)    // 0x40e37c (vehicle_p.h; GUESS 0.2: setData; `extra` is a PartDefn pointer, int there)
{
   PartBCMem *m = (PartBCMem *) this;
   m->rec = 0;
   m->def = 0;
   m->scale = (extra != 0 && ((PartDefn *) extra)->f1c > 0.0f) ? 1.0f / ((PartDefn *) extra)->f18 : 1.0f;
   for (int i = 0; i < partRecs.size(); i++)
      if (id == partRecs[i]->id)
      {
         m->rec = partRecs[i];
         m->def = (PartDefn *) extra;
         m->energy = m->rec->f0b4;
         o->add(&m->energy, 0, m->rec->f0b4, m->rec->f0b8);
         return;
      }
}

PartRec *findPartRec(int id)                             // 0x40e420 (GUESS 0.2; the creator, not in the brief's list)
{
   for (int i = 0; i < partRecs.size(); i++)
      if (id == partRecs[i]->id)
         return partRecs[i];
   PartRec *r = new PartRec;
   partRecs.push_back(r);
   return r;
}
