// Reconstruction (Starsiege-only; run vehsys40d5, 2026-11-29). File name: PLACEHOLDER (GUESS 0.1: the toggled energy system at Vehicle +0xad0).
// Retail 1.000 _TEXT 0x40da9c-0x40dec0: the second of four files (see vehsys40d560.cpp). It opens (after the swapped helper A copy 0x40da84,
// helperSet_40da84.cpp) with the constructor of the object at Vehicle +0xad0 (ToggleB of vehicle_p.h) and runs to the static pair 0x40dcd0/0x40dce0
// (the Vector of records at BSS 0x71d3f0), then the Vector<T> template instances (dtor, ctor, setSize) of two element types, 20 B and 12 B, that the
// next file's neighbours (VehicleDefinition 0x418b7c) call: GUESS Vector<PartDef> and Vector<LinkDef> (esDamage.h, the same sizes). No _DATA (float
// constants in code). 0x40dc44 (not in the brief's list) is the lookup-or-create of the record.
// The class is vehicle_p.h BoosterState (was ToggleB through the overlay ToggleBMem of vehsys40d5_p.h; headers109 2026-11-29), its record
// mountable_p.h BoosterDefinition (was ToggleRec), `def` the Damage::Component (was ToggleDef: f18 = maxHealth, f1c = health); all names are GUESSES.
#include "vehicle_p.h"

VectorPtr<BoosterDefinition *> toggleRecs;                // BSS 0x71d3f0 (static pair 0x40dcd0 / 0x40dce0) (external, not static: ~DatPlugin 0x4188d4 clears it, 2026-11-29)

BoosterState::BoosterState()                                 // 0x40da9c
{
   rec = 0;
   def = 0;
   energy = 0.0f;
   on = false;
}

bool BoosterState::toggle()                                // 0x40dab0 (GUESS 0.2)
{
   sub_40dacc(!on);
   return on;
}

void BoosterState::sub_40dacc(bool b)                         // 0x40dacc (GUESS 0.2: switch on/off; refuses to switch on below the drain)
{
   if (rec && b != on)
   {
      if (!on && energy < rec->drain)
         b = false;
      on = b;
   }
}

float BoosterState::getFactor()                            // 0x40daf8 (GUESS 0.2)
{
   if (rec == 0 || !on)
      return 1.0f;
   return (rec->f0b4 - 1.0f) * def->health * scale + 1.0f;
}

float BoosterState::getFraction()                          // 0x40db2c (GUESS 0.2: the stored energy as a fraction of the capacity)
{
   if (rec == 0 || rec->capacity == 0.0f)
      return 0.0f;
   return energy / rec->capacity;
}

void BoosterState::tick(float dt)                          // 0x40db5c (GUESS 0.2)
{
   if (rec)
   {
      if (on)
         energy -= rec->drain * dt;
      if (energy < 0.0f)
      {
         sub_40dacc(false);
         energy = 0.0f;
      }
   }
}

void BoosterState::sub_40dba0(int id, int extra, Obj9c8 *o)   // 0x40dba0 (GUESS 0.2: setData; `extra` is a Damage::Component pointer, int in vehicle_p.h)
{
   BoosterState *m = this;
   m->rec = 0;
   m->def = 0;
   for (int i = 0; i < toggleRecs.size(); i++)
      if (id == toggleRecs[i]->id)
      {
         m->rec = toggleRecs[i];
         m->def = (Damage::Component *) extra;
         if (m->def && m->def->maxHealth > 0.0f)
            m->scale = 1.0f / m->def->maxHealth;
         m->energy = m->rec->capacity;
         o->add(&m->energy, 0, m->rec->capacity, m->rec->resource);
         return;
      }
}

BoosterDefinition *findBoosterDefinition(int id)          // 0x40dc44 (GUESS 0.2; was findToggleRec)
{
   for (int i = 0; i < toggleRecs.size(); i++)
      if (id == toggleRecs[i]->id)
         return toggleRecs[i];
   BoosterDefinition *r = new BoosterDefinition;
   toggleRecs.push_back(r);
   return r;
}
