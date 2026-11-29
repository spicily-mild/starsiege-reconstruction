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
#include "vehsys40d5_p.h"

static VectorPtr<ArmorRec *> armorRecs;                 // BSS 0x71d3e0 (static pair 0x40da64 / 0x40da74)

ArmorMem::ArmorMem()                                    // 0x40d560
{
   rec = 0;
   fillOn = false;
   shiftOn = false;
}

// 0x40d570 (GUESS 0.2): moves armor amount between the links of the main parts. `room` of a part is link limit - link amount. The part with the most
// room (best) gets fillRate * dt through the Damage's transfer; then the part with the highest amount below the lowest ones (second) gives shiftRate * dt
// to it; *changed tells whether the state word of the Damage changed. The unnamed second argument of transfer is not passed by retail (ecx holds the
// vtable): request to the headers owner, transfer(Component *, float).
bool ArmorMem::sub_40d570(ESDamage *dm, bool *changed, float dt)
{
   *changed = false;
   if (!fillOn && !shiftOn)
      return false;
   EsdAccess *d = (EsdAccess *)dm;
   float secondAmount = -1.0f;
   float bestAmount = 1e11f;
   float lowAmount = 1e11f;
   float maxRoom = -1e11f;
   Damage::Component *second = 0, *lowPart = 0;
   Damage::Component *best = 0;
   int i;
   for (i = 0; i < d->mainList().size(); i++)
   {
      Damage::Component *c = d->mainList()[i];
      if (c->destroyed)
         break;
      if (c->primary == 0)
         break;
      if (c->primary->limit - c->primary->amount > maxRoom)
      {
         bestAmount = c->primary->amount;
         maxRoom = c->primary->limit - c->primary->amount;
         best = c;
      }
      else if (c->primary->amount < lowAmount)
      {
         if (lowPart && secondAmount < lowAmount)
         {
            secondAmount = lowAmount;
            second = lowPart;
         }
         lowAmount = c->primary->amount;
         lowPart = c;
      }
      else if (secondAmount < c->primary->amount)
      {
         secondAmount = c->primary->amount;
         second = c;
      }
   }
   if (best == 0)
      return false;
   bool did = false;
   unsigned before = dm->computeStates();
   float step;
   if (fillOn)
   {
      step = rec->fillRate * dt;
      if (best->primary->limit < bestAmount + step)
         step = best->primary->limit - bestAmount;
      bestAmount = step + bestAmount;
      if (step > 0.001f)
         dm->transfer(best, 0, -step);
      did = step > 0.001f;
      if (lowAmount < bestAmount)
      {
         bestAmount = lowAmount;
         best = lowPart;
      }
   }
   if (second != 0 && shiftOn)
   {
      step = rec->shiftRate * dt;
      if (best->primary->limit < bestAmount + step)
         step = best->primary->limit - bestAmount;
      if ((second->primary->amount - best->primary->amount) * 0.5f < step)
         step = (second->primary->amount - best->primary->amount) * 0.5f;
      if (step > 0.001f)
      {
         dm->transfer(best, 0, -step);
         dm->transfer(second, 0, step);
         did = true;
      }
   }
   *changed = before != dm->computeStates();
   return did;
}

// 0x40d7ec (esDamage.h DamageSink::sub_40d7ec, GUESS 0.2; defined as ArmorMem's here because retail returns a float (st0), esDamage.h declares void: request):
// the armor takes `*amount` of a hit: the weights a..d scale the record's factors (the limit entry with the hit's id adds a * its first factor), e is
// the armor's current value, f the cap. Returns what is left over the cap (0 when none; the old amount when there is no record).
float ArmorMem::sub_40d7ec(float *amount, int id, float f, float e, float d, float c, float b, float a)   // declared order: stack arguments go left to right, so retail's first stack slot is the LAST parameter (a)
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
      div = a * rec->f0c + div;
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

// 0x40d954 (vehicle_p.h C44::sub_40d954, GUESS 0.1 name; defined as ArmorMem's here: vehicle_p.h cannot be included with esDamage.h, both forward-declare Damage differently): looks the record of a component up by id; the two flags tell whether the record can move armor
void ArmorMem::sub_40d954(int id)
{
   ArmorMem *m = this;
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
ArmorRec *findArmorRec(int id)
{
   for (int i = 0; i < armorRecs.size(); i++)
      if (id == armorRecs[i]->id)
         return armorRecs[i];
   ArmorRec *r = new ArmorRec;
   armorRecs.push_back(r);
   return r;
}
