// Part 2 of vehsys40d560.cpp: retail 0x40d7ec-0x40da84 (everything after the 0x40d570 tick, which stays at its stop rule in the main file).
// Reconstruction (Starsiege-only; run vehsys40d5, 2026-11-29). File name: PLACEHOLDER (the 1999 file is not known; GUESS 0.1: the armor
// component of the vehicle).
// Retail 1.000 _TEXT 0x40d560-0x40da84: the first of four files of the Vehicle subsystem objects (recon/notes/reports/inputconfigp_2026-11-27.md,
// section "Correction"). It opens (after the swapped helper A copy, helperSet_40d548.cpp) with the constructor of the object at Vehicle +0xaa8 and ends
// with the static pair 0x40da64/0x40da74 of the Vector of armor records at BSS 0x71d3e0; the next file begins with its own helper A copy at 0x40da84.
// Evidence: sources.py C44 / DamageSink: vehicle_p.h C44 (+0xaa8, ctor 0x40d560, sub_40d954 from initComponentState case 0x1) and esDamage.h
// DamageSink (sub_40d7ec, `ready` = the record pointer at +0) are ONE class (retail: ESDamage tests sink->ready and the Vehicle constructor
// gives the sink the object at +0xaa8): a request for the headers owner. The record (0x160 B) is found by id in the Vector. All names GUESSES.
// 0x40d9d8 (not in the brief's function list: it follows the literal 0x40d9d4) is the lookup-or-create of the record.
#include "esDamage.h"

VectorPtr<ArmorDefinition *> armorRecs;                 // BSS 0x71d3e0 (static pair 0x40da64 / 0x40da74) (external, not static: ~DatPlugin 0x4188d4 clears it, 2026-11-29)

// 0x40d7ec (esDamage.h DamageSink::sub_40d7ec, GUESS 0.2; defined as ArmorState's here because retail returns a float (st0), esDamage.h declares void: request):
// the armor takes `*amount` of a hit: the weights a..d scale the record's factors (the limit entry with the hit's id adds a * its first factor), e is
// the armor's current value, f the cap. Returns what is left over the cap (0 when none; the old amount when there is no record).
float ArmorState::sub_40d7ec(float *amount, int id, float f, float e, float d, float c, float b, float a)   // declared order: stack arguments go left to right, so retail's first stack slot is the LAST parameter (a)
{
   float rest;
   if (rec == 0)
   {
      rest = *amount;
      *amount = 0.0f;
      return rest;
   }
   int i = 0;
   int *p = &rec->limits[0].id;
   for (; i < rec->limitCount; i++, p += 3)
      if (id == *p)
         break;
   bool found = i < rec->limitCount;
   float div = d * rec->f0b8 + c * rec->f0d0 + b * rec->f0c4;
   if (found)
      div = a * rec->limits[i].b + div;
   else
      div = a * rec->damage + div;
   if (div < 0.1f)
      div = 0.1f;
   float num = d * rec->f0b4 + c * rec->f0cc + b * rec->f0c0;
   if (found)
      num = a * rec->limits[i].a + num;
   e = (e + 1.0f) * 0.5f;
   num = e * num;
   *amount -= num;
   if (*amount < 0.0f)
      *amount = 0.0f;
   *amount /= div;
   if (*amount > f)
   {
      rest = (*amount - f) * div;
      *amount = f;
   }
   else
      rest = 0.0f;
   return rest;
}

// 0x40d954 (vehicle_p.h C44::sub_40d954, GUESS 0.1 name; defined as ArmorState's here: vehicle_p.h cannot be included with esDamage.h, both forward-declare Damage differently): looks the record of a component up by id; the two flags tell whether the record can move armor
void ArmorState::sub_40d954(int id)
{
   ArmorState *m = this;
   m->rec = 0;
   for (int i = 0; i < armorRecs.size(); i++)
      if (id == armorRecs[i]->id)
      {
         m->rec = armorRecs[i];
         break;
      }
   if (m->rec != 0)
   {
      m->fillOn = m->rec->fillRate > 0.0001f;
      m->shiftOn = m->rec->shiftRate > 0.0001f;
   }
   else
   {
      m->fillOn = false;
      m->shiftOn = false;
   }
}

// 0x40d9d8 (GUESS 0.2): the record of an id; a new one (flag24 cleared, flagb0 set by its inline constructor) is appended when there is none
ArmorDefinition *findArmorDefinition(int id)
{
   for (int i = 0; i < armorRecs.size(); i++)
      if (id == armorRecs[i]->id)
         return armorRecs[i];
   ArmorDefinition *r = new ArmorDefinition;
   armorRecs.push_back(r);
   return r;
}
