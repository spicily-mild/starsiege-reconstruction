// Reconstruction (retail 1.000), Starsiege-only: esDamage part 2x2, Damage::transfer 0x462b4c (slot 4, retail 0x462b4c-0x462b92), cut from esDamage_p2.new.cpp (wf_462e44, 2026-12-03). Names are GUESSES.
#include <sim.h>
#include <grdBlock.h>
#include <grdFile.h>
#include <simAction.h>
#include <simev.h>
#include <console.h>
#include <string.h>
#include <simTagDictionary.h>
#include <math.h>
#include <ts_CelAnimMesh.h>
#include <ts_material.h>
#include "esDamage.h"

struct DamageName { int id; const char *name; };
extern char partNodeNames[0x37][32];   // esDamage_p1.cpp (0x6c5138)
extern float damageLastRepairRest;
extern bool damageMaterialsReady;
// 0x462b4c (slot 4): moves an amount from a part's armor link into the linked part's health
void Damage::transfer(Component *c, float amount)
{
   c->primary->amount -= amount;
   c->primary->target->health -= amount;
   if (!c->primary->target->changed)
   {
      changedCount++;
      c->primary->target->changed = true;
   }
   if (!c->changed)
   {
      changedCount++;
      c->changed = true;
   }
}

