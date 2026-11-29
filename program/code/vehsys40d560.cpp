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

ArmorState::ArmorState()                                    // 0x40d560
{
   rec = 0;
   fillOn = false;
   shiftOn = false;
}

// 0x40d570 (GUESS 0.2): moves armor amount between the links of the main parts. `room` of a part is link limit - link amount. The part with the most
// room (best) gets fillRate * dt through the Damage's transfer; then the part with the highest amount below the lowest ones (second) gives shiftRate * dt
// to it; *changed tells whether the state word of the Damage changed. The unnamed second argument of transfer is not passed by retail (ecx holds the
// vtable): request to the headers owner, transfer(Component *, float).
bool ArmorState::sub_40d570(ESDamage *dm, bool *changed, float dt)
{
   *changed = false;
   if (!fillOn && !shiftOn)
      return false;
   float secondAmount = -1.0f;
   float bestAmount = 1e11f;
   float lowAmount = 1e11f;
   float maxRoom = -1e11f;
   Damage::Component *second = 0, *lowPart = 0;
   Damage::Component *best = 0;
   VectorPtr<Damage::Component *> &list = dm->mainList();
   int i;
   for (i = 0; i < list.size(); i++)
   {
      Damage::Component *c = list[i];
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
      {
         dm->transfer(best, -step);
         did = true;
      }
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
         dm->transfer(best, -step);
         dm->transfer(second, step);
         did = true;
      }
   }
   *changed = before != dm->computeStates();
   return did;
}

// 0x40d7ec onward (absorb, init from id, findArmorDefinition, static pair): see vehsys40d560_p2.cpp (swapped part 2).
