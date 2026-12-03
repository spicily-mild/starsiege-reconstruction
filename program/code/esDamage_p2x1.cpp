// Reconstruction (retail 1.000), Starsiege-only: esDamage part 2x1, Damage::adjustAll 0x462e44 and Damage::addProfile 0x462f20 (retail 0x462e44-0x462f5e), cut from esDamage_p2.new.cpp (wf_462e44, 2026-12-03). Names are GUESSES, see esDamage_p2.new.cpp.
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

// 0x462e44: repairs (amount > 0) or damages (amount < 0) the main parts in turn; true when something changed
bool Damage::adjustAll(bool flag, int unused, float amount)
{
   if (needsLink)
      resolve();
   destroyedParts.clear();
   repairedParts.clear();
   int i = 0;
   changed = false;
   if (amount > 0.0f)
   {
      float rest = amount;
      while (rest > 0.0f && i < mainParts.size())
      {
         Component *c = mainParts[i++];
         repair(c, &rest, flag);
      }
      damageLastRepairRest = rest;
   }
   if (amount < 0.0f)
   {
      float each = fabs(amount) / mainParts.size();
      for (i = 0; i < mainParts.size(); i++)
         damage(mainParts[i], 0, each, 0, 1);
   }
   return changed;
}

// 0x462f20
void Damage::addProfile(int key, DamageShapeOwner *owner)
{
   profiles.increment();
   CollisionImageProfile &p = profiles.last();
   p.key = key;
   p.owner = owner;
   needsLink = true;
}

