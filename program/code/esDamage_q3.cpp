// Reconstruction (retail 1.000), Starsiege-only: esDamage part q3 (ESDamage::resolve 0x463aac), cut from the draft esDamage_p2.cpp (we_damage, 2026-12-03). Names are GUESSES (0.3), see esDamage_p2.cpp / esDamage.h.
// Uses esDamage_q.h: a copy of esDamage.h with setHealth/setHealthColor taking `unsigned char fraction` (retail tests cl directly, `mov cl, 0x3f`; HEADER REQUEST in the report).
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
#include "code/esDamage_q.h"

extern bool damageMaterialsReady;

// 0x463aac (slot 0)
void ESDamage::resolve()
{
   if (!flag4)
      for (int i = 0; i < parts.size(); i++)
         parts[i]->factor = 1.0f;
   linkedParts = 0;
   for (int i = 0; i < parts.size(); i++)
      if (parts[i]->primary)
         linkedParts++;
   Damage::resolve();
}

