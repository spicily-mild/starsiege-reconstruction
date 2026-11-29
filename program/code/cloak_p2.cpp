// Reconstruction (Starsiege-only; run vehsys40f644, 2026-11-29). File name: PLACEHOLDER (GUESS 0.1; see cloak_p1.cpp). PARTIAL file, second part:
// retail 0x40f8d4-0x40fab0: the stop 0x40f8d4, the constructor 0x40f8f0, the mass setter 0x40f910, setData 0x40f924, the find-or-create 0x40fa04 (new 0xc8)
// and the static pair 0x40fa90 / 0x40faa0 (the Vector of records at BSS 0x71e044: count 0x71e044, max 0x71e048, array 0x71e050). No _DATA (the floats are
// in code). 0x40fab0 is the next file's helper A copy. All names GUESSES. Layout: vehsys40f644_p.h.
#include "vehsys40f644_p.h"

static VectorPtr<CloakRec *> cloakRecs;                  // BSS 0x71e044 (static pair 0x40fa90 / 0x40faa0)

void C3ac::sub_40f8d4(float t)                           // 0x40f8d4 (vehicle_p.h; GUESS 0.2: stops the cloak unless it is locked)
{
   if (!((CloakMem *) this)->locked)
   {
      ((CloakMem *) this)->armed = false;
      ((CloakMem *) this)->b30 = false;
      ((CloakMem *) this)->lastStop = t;
   }
}

CloakMem::CloakMem()                                     // 0x40f8f0 (GUESS 0.1)
{
   rec = 0;
   b14 = false;
   def = 0;
   f34 = 0;
   b30 = false;
   locked = false;
   lastStop = 0;
}

void C3ac::sub_40f910(VehicleDef *def, float mass)       // 0x40f910 (vehicle_p.h; veh10 GUESS 0.3: as 0x40fae8 for the object at +0x3ac)
{
   ((CloakMem *) this)->b14 = true;
   ((CloakMem *) this)->mass = mass;
   ((CloakMem *) this)->vdef = def;
}

void C3ac::sub_40f924(int id, int extra)                 // 0x40f924 (vehicle_p.h; GUESS 0.1: setData; `extra` is a CloakDef pointer, int there)
{
   CloakMem *m = (CloakMem *) this;
   m->rec = 0;
   m->def = 0;
   m->scale = 0;
   for (int i = 0; i < cloakRecs.size(); i++)
      if (id == cloakRecs[i]->id)
      {
         m->rec = cloakRecs[i];
         m->def = (CloakDef *) extra;
         if (m->def != 0 && m->def->f18 > 0.0f)
            m->scale = 1.0f / m->def->f18;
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

CloakRec *findCloakRec(int id)                           // 0x40fa04 (GUESS 0.2: lookup, else create and append)
{
   for (int i = 0; i < cloakRecs.size(); i++)
      if (id == cloakRecs[i]->id)
         return cloakRecs[i];
   CloakRec *r = new CloakRec;
   cloakRecs.push_back(r);
   return r;
}
