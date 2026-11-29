// Reconstruction (Starsiege-only; run vehsys40f644, 2026-11-29). File name: PLACEHOLDER (GUESS 0.1: the file of the object at Vehicle +0x374, vehicle_p.h
// C374; 1.004 class EngineDefinition is its record, GUESS 0.3). PARTIAL file: retail 0x40fac8-0x40fd30 (the file opens at 0x40fab0 with a copy of the
// header helper A, swapped as helperSet_40fab0.cpp, and ends with the static pair 0x40fd10 / 0x40fd20 (Vector at BSS 0x71e054); 0x40fd30 opens the next
// file with a full helper set). Functions: constructor 0x40fac8, mass setter 0x40fae8 (C374::sub_40fae8, vehicle_p.h), recompute 0x40fb04 (called by the
// constructor and both setters: the three values of the vehicle definition scaled by the record and by 1 / (100 * mass)), setData 0x40fc08
// (C374::sub_40fc08), find-or-create 0x40fc84 (new 0xc0). No _DATA. Evidence: Vehicle::recalcMass 0x467ef8 calls 0x40fae8 (and 0x40f910), Vehicle::initComponentState
// 0x477d44 calls 0x40fc08; the value +0x14 is Vehicle::unk388 (tank4: a factor of the turn rate). All names GUESSES. Layout: vehsys40f644_p.h.
#include "vehsys40f644_p.h"

static VectorPtr<EngineRec *> engineRecs;                // BSS 0x71e054 (static pair 0x40fd10 / 0x40fd20)

EngineMem::EngineMem()                                   // 0x40fac8 (GUESS 0.1)
{
   rec = 0;
   haveVdef = false;
   def = 0;
   b2c = false;
   recompute();
}

void C374::sub_40fae8(VehicleDef *def, float mass)       // 0x40fae8 (vehicle_p.h; veh10 GUESS 0.3: Vehicle::recalcMass sets the definition and the mass)
{
   ((EngineMem *) this)->haveVdef = true;
   ((EngineMem *) this)->mass = mass;
   ((EngineMem *) this)->vdef = (EngineVdef *) def;
   ((EngineMem *) this)->recompute();
}

void EngineMem::recompute()                              // 0x40fb04 (GUESS 0.2)
{
   if (rec == 0 || !haveVdef || mass == 0.0f)
   {
      v4 = 0;
      v8 = 0;
      vc = 0;
      v10 = 0;
      v14 = 0;
      return;
   }
   float k = 1.0f / (mass * 100.0f);
   v4 = vdef->f7c * rec->f0b4 * k;
   v4 = v4 < vdef->f7c ? v4 : vdef->f7c;
   v8 = 1.0f / v4;
   vc = vdef->f70 * rec->f0b8 * k;
   vc = vc < vdef->f70 ? vc : vdef->f70;
   v10 = vdef->f74 * rec->f0b8 * k;
   v10 = v10 < vdef->f74 ? v10 : vdef->f74;
   v14 = k * rec->f0b8;
}

void C374::sub_40fc08(int id, int extra)                 // 0x40fc08 (vehicle_p.h; GUESS 0.1: setData; `extra` is an EngineDef pointer, int there)
{
   EngineMem *m = (EngineMem *) this;
   m->rec = 0;
   m->def = 0;
   m->scale = 0;
   for (int i = 0; i < engineRecs.size(); i++)
      if (id == engineRecs[i]->id)
      {
         m->rec = engineRecs[i];
         m->def = (EngineDef *) extra;
         if (m->def != 0 && m->def->f18 > 0.0f)
            m->scale = 1.0f / m->def->f18;
         break;
      }
   m->recompute();
}

EngineRec *findEngineRec(int id)                         // 0x40fc84 (GUESS 0.2: lookup, else create and append)
{
   for (int i = 0; i < engineRecs.size(); i++)
      if (id == engineRecs[i]->id)
         return engineRecs[i];
   EngineRec *r = new EngineRec;
   engineRecs.push_back(r);
   return r;
}
