// Reconstruction (Starsiege-only; run filec40eec8, 2026-11-29). File name: PLACEHOLDER (GUESS 0.1: the system at Vehicle +0xae4).
// Retail 1.000 _TEXT 0x40eec8-0x40f14c: after the swapped helper A copy 0x40eeb0 (helperSet_40eeb0.cpp), the constructor of the 0x14-byte object at
// Vehicle +0xae4 (C0ae4 of vehicle_p.h), a damage routine (0x40eedc: builds a SimDamageEvent of type 6 and applies it through the damage list), setData
// 0x40f000 (C0ae4::sub_40f000, component-type case 0x1000 of initComponentState) and the static pair 0x40f12c/0x40f13c (the Vector of records at
// BSS 0x71e034). No _DATA (float constants in code). Same shape as the sibling files vehsys40da9c / vehsys40ded8 / vehsys40e1bc.
// Layout in filec40eec8_p.h (overlay C0ae4Mem). All names GUESSES.
#include <esDamage.h>
#include <simDamageEv.h>
#include "filec40eec8_p.h"

extern float damageLastRepairRest;                         // 0x6c5818 (esDamage_p1.cpp)

C0ae4Mem::C0ae4Mem()                                       // 0x40eec8
{
   rec = 0;
   def = 0;
   flag = true;
   scale = 0.0f;
}

// TEMPORARY view: retail's slot 2 takes (comp, src, amount, kind, count) (Borland pushes the stack parameters left to right; the callee reads the float at
// [ebp+8]); esDamage.h declares (count, kind, amount): header change request in the report.
struct DamageView { virtual void v0(); virtual void v1(); virtual void damage(Component *, DamageSource *, float amount, int kind, int count); };

// 0x40eedc (GUESS 0.1)
int C0ae4Mem::sub_40eedc(ESDamage *dm, SimObject *target, float dt, bool *changed)
{
   *changed = false;
   if (rec == 0 || !flag || def == 0)
      return 0;
   unsigned before = dm->computeStates();
   float amount = rec->f0b4 * dt * def->f1c * scale;
   if (amount > def->f1c)
      return 0;
   SimDamageEvent ev;
   ev.damageType = 6;
   ev.damageValue = amount;
   ev.collisionInfo = 0;
   damageLastRepairRest = 0.0f;
   target->processEvent(&ev);
   float left = amount - damageLastRepairRest;
   ((DamageView *) dm)->damage((Component *) def, 0, left, 0, 1);
   *changed = dm->computeStates() != before;
   return 0;
}
