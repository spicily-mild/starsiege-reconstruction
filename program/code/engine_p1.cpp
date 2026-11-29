// Reconstruction (Starsiege-only; run vehsys40f644, 2026-11-29). File name: PLACEHOLDER (GUESS 0.1: the file of the object at Vehicle +0x374, vehicle_p.h
// C374; 1.004 class EngineDefinition is its record, GUESS 0.3). PARTIAL file: retail 0x40fac8-0x40fd30 (the file opens at 0x40fab0 with a copy of the
// header helper A, swapped as helperSet_40fab0.cpp, and ends with the static pair 0x40fd10 / 0x40fd20 (Vector at BSS 0x71e054); 0x40fd30 opens the next
// file with a full helper set). Functions: constructor 0x40fac8, mass setter 0x40fae8 (C374::sub_40fae8, vehicle_p.h), recompute 0x40fb04 (called by the
// constructor and both setters: the three values of the vehicle definition scaled by the record and by 1 / (100 * mass)), setData 0x40fc08
// (C374::sub_40fc08), find-or-create 0x40fc84 (new 0xc0). No _DATA. Evidence: Vehicle::recalcMass 0x467ef8 calls 0x40fae8 (and 0x40f910), Vehicle::initComponentState
// 0x477d44 calls 0x40fc08; the value +0x14 (v14) was Vehicle::unk388 (tank4: a factor of the turn rate). All names GUESSES. Layout: vehicle_p.h EngineState (was the overlay EngineMem of vehsys40f644_p.h; headers109 2026-11-29).
#include "vehicle_p.h"

VectorPtr<EngineDefinition *> engineRecs;                // BSS 0x71e054 (static pair 0x40fd10 / 0x40fd20) (external, not static: ~DatPlugin 0x4188d4 clears it, 2026-11-29)

EngineState::EngineState()                                   // 0x40fac8 (GUESS 0.1)
{
   rec = 0;
   haveVdef = false;
   def = 0;
   failAnnounced = false;
   recompute();
}

void EngineState::sub_40fae8(VehicleDef *def, float mass)       // 0x40fae8 (vehicle_p.h; veh10 GUESS 0.3: Vehicle::recalcMass sets the definition and the mass)
{
   haveVdef = true;
   this->mass = mass;   // (the parameter hides the member)
   vdef = def;
   recompute();
}

void EngineState::recompute()                              // 0x40fb04 (GUESS 0.2)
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
   v4 = vdef->turn7c * rec->f0b4 * k;
   v4 = v4 < vdef->turn7c ? v4 : vdef->turn7c;
   v8 = 1.0f / v4;
   vc = vdef->f70 * rec->f0b8 * k;
   vc = vc < vdef->f70 ? vc : vdef->f70;
   v10 = vdef->f74 * rec->f0b8 * k;
   v10 = v10 < vdef->f74 ? v10 : vdef->f74;
   v14 = k * rec->f0b8;
}

void EngineState::sub_40fc08(int id, int extra)                 // 0x40fc08 (vehicle_p.h; GUESS 0.1: setData; `extra` is a Damage::Component pointer, int there)
{
   EngineState *m = this;
   m->rec = 0;
   m->def = 0;
   m->scale = 0;
   for (int i = 0; i < engineRecs.size(); i++)
      if (id == engineRecs[i]->id)
      {
         m->rec = engineRecs[i];
         m->def = (Damage::Component *) extra;
         if (m->def != 0 && m->def->maxHealth > 0.0f)
            m->scale = 1.0f / m->def->maxHealth;
         break;
      }
   m->recompute();
}

EngineDefinition *findEngineDefinition(int id)           // 0x40fc84 (GUESS 0.2; was findEngineRec: lookup, else create and append)
{
   for (int i = 0; i < engineRecs.size(); i++)
      if (id == engineRecs[i]->id)
         return engineRecs[i];
   EngineDefinition *r = new EngineDefinition;
   engineRecs.push_back(r);
   return r;
}
