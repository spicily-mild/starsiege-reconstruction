// Reconstruction (retail 1.000), Starsiege-only: esDamage part q1 (ESDamage::setHealth 0x463cfc), cut from the draft esDamage_p2.cpp (we_damage, 2026-12-03). Names are GUESSES (0.3), see esDamage_p2.cpp / esDamage.h.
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

// 0x463cfc (slot 6): sets a part's health from a byte fraction
void ESDamage::setHealth(Component *c, unsigned char v)
{
   if ((unsigned char)v == 0)
   {
      c->health = 0;
      if (!c->destroyed)
      {
         Component *p = c;
         destroyedParts.push_back(p);
         c->destroyed = true;
      }
   }
   else
   {
      c->destroyed = false;
      c->health = (1.0L / 255.0L) * (long double)(int)(unsigned char)v * (long double)c->maxHealth;
   }
}

