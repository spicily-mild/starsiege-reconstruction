// Reconstruction (Starsiege-only; run vehsys40d5, 2026-11-29). File name: PLACEHOLDER (GUESS 0.1: the system at Vehicle +0xaf8, component type 0x20).
// Retail 1.000 _TEXT 0x40ded8-0x40e1a4: the third of four files (see vehsys40d560.cpp). It opens (after the swapped helper A copy 0x40dec0,
// helperSet_40dec0.cpp) with the constructor of the object at Vehicle +0xaf8 (C0af8 of vehicle_p.h) and ends with the static pair 0x40e184/0x40e194
// (the Vector of 0xcc-byte records at BSS 0x71d400). No _DATA (float constants in code). 0x40e0f8 (not in the brief's list) is the lookup-or-create.
// The class is vehicle_p.h ComputerState (was C0af8 through the overlay C0af8Mem of vehsys40d5_p.h; headers109 2026-11-29), its record
// mountable_p.h ComputerDefinition (was C0Rec), `def` the Damage::Component (was C0Def: f18 = maxHealth, f1c = health, dead = destroyed). All names GUESSES.
#include "vehicle_p.h"

static VectorPtr<ComputerDefinition *> c0Recs;                        // BSS 0x71d400 (static pair 0x40e184 / 0x40e194)

ComputerState::ComputerState()                                     // 0x40ded8
{
   rec = 0;
   def = 0;
}

char ComputerState::sub_40dee4()                                 // 0x40dee4 (vehicle_p.h; GUESS 0.1)
{
   // (no local pointer: one changes the register use)
   return usable() && def->health * scale > rec->f0c8;
}

bool ComputerState::sub_40df28()                              // 0x40df28
{
   return usable() && def->health * scale > rec->f0bc;
}

bool ComputerState::sub_40df6c()                              // 0x40df6c
{
   return usable() && def->health * scale > rec->f0c0;
}

bool ComputerState::sub_40dfb0()                              // 0x40dfb0
{
   return usable() && def->health * scale > rec->f0c4;
}

float ComputerState::sub_40dff4()                             // 0x40dff4
{
   if (rec == 0 || def == 0 || def->destroyed)
      return 0.0f;
   return def->health * scale * rec->f0b8;
}

float ComputerState::sub_40e028()                                // 0x40e028 (vehicle_p.h; GUESS 0.1): a blend of 0.2 and 0.6 by the strength
{
   ComputerState *m = this;
   if (m->rec == 0 || m->def == 0 || m->def->destroyed)
      return 0.6f;
   float x = m->def->health * m->scale * m->rec->f0b4;
   return x * 0.2f + (1.0f - x) * 0.6f;
}

void ComputerState::sub_40e084(int id, int extra)                // 0x40e084 (vehicle_p.h; GUESS 0.1: setData; `extra` is a Damage::Component pointer, int there)
{
   ComputerState *m = this;
   m->rec = 0;
   m->def = 0;
   m->scale = 0.0f;
   for (int i = 0; i < c0Recs.size(); i++)
      if (id == c0Recs[i]->id)
      {
         m->rec = c0Recs[i];
         m->def = (Damage::Component *) extra;
         if (m->def && m->def->maxHealth > 0.01f)
            m->scale = 1.0f / m->def->maxHealth;
         return;
      }
}

ComputerDefinition *findComputerDefinition(int id)        // 0x40e0f8 (GUESS 0.2; was findC0Rec)
{
   for (int i = 0; i < c0Recs.size(); i++)
      if (id == c0Recs[i]->id)
         return c0Recs[i];
   ComputerDefinition *r = new ComputerDefinition;
   c0Recs.push_back(r);
   return r;
}
