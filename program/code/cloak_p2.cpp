// Reconstruction (Starsiege-only; run vehsys40f644, 2026-11-29). File name: PLACEHOLDER (GUESS 0.1; see cloak_p1.cpp). PARTIAL file, second part:
// retail 0x40f8d4-0x40fab0: the stop 0x40f8d4, the constructor 0x40f8f0, the mass setter 0x40f910, setData 0x40f924, the find-or-create 0x40fa04 (new 0xc8)
// and the static pair 0x40fa90 / 0x40faa0 (the Vector of records at BSS 0x71e044: count 0x71e044, max 0x71e048, array 0x71e050). No _DATA (the floats are
// in code). 0x40fab0 is the next file's helper A copy. All names GUESSES. Layout: vehicle_p.h CloakState (was the overlay CloakMem of vehsys40f644_p.h; headers109 2026-11-29).
#include "vehicle_p.h"

VectorPtr<CloakDefinition *> cloakRecs;                  // BSS 0x71e044 (static pair 0x40fa90 / 0x40faa0) (external, not static: ~DatPlugin 0x4188d4 clears it, 2026-11-29)

void CloakState::sub_40f8d4(float t)                           // 0x40f8d4 (vehicle_p.h; GUESS 0.2: stops the cloak unless it is locked)
{
   if (!locked)
   {
      armed = false;
      b30 = false;
      lastStop = t;
   }
}

CloakState::CloakState()                                     // 0x40f8f0 (GUESS 0.1)
{
   rec = 0;
   b14 = false;
   def = 0;
   f34 = 0;
   b30 = false;
   locked = false;
   lastStop = 0;
}

void CloakState::sub_40f910(VehicleDef *def, float mass)       // 0x40f910 (vehicle_p.h; veh10 GUESS 0.3: as 0x40fae8 for the object at +0x3ac)
{
   b14 = true;
   this->mass = mass;   // (the parameter hides the member)
   vdef = def;
}

void CloakState::sub_40f924(int id, int extra)                 // 0x40f924 (vehicle_p.h; GUESS 0.1: setData; `extra` is a Damage::Component pointer, int there)
{
   CloakState *m = this;
   m->rec = 0;
   m->def = 0;
   m->scale = 0;
   for (int i = 0; i < cloakRecs.size(); i++)
      if (id == cloakRecs[i]->id)
      {
         m->rec = cloakRecs[i];
         m->def = (Damage::Component *) extra;
         if (m->def != 0 && m->def->maxHealth > 0.0f)
            m->scale = 1.0f / m->def->maxHealth;
         if (m->rec->f0bc > 0.0f)
            m->f28 = 100.0f / m->rec->f0bc;
         else
            m->f28 = 1e8f;
         if (m->rec->f0c4 > 0.0f)
            m->f2c = 100.0f / m->rec->f0c4;
         else
            m->f2c = 1e8f;
         return;
      }
}

CloakDefinition *findCloakDefinition(int id)             // 0x40fa04 (GUESS 0.2; was findCloakRec: lookup, else create and append)
{
   for (int i = 0; i < cloakRecs.size(); i++)
      if (id == cloakRecs[i]->id)
         return cloakRecs[i];
   CloakDefinition *r = new CloakDefinition;
   cloakRecs.push_back(r);
   return r;
}
