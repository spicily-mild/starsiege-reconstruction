// Reconstruction (retail 1.000), Starsiege-only: esDamage part q2 (ESDamage::writeStates, readStates, setStates 0x4646d0-0x4647e4), cut from the draft esDamage_p2.cpp (we_damage, 2026-12-03). Names are GUESSES (0.3), see esDamage_p2.cpp / esDamage.h.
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

// 0x4646d0
void ESDamage::writeStates(BitStream *bs)
{
   bs->writeInt(computeStates(), mainParts.size() * 2);
}

// 0x4646f0
void ESDamage::readStates(BitStream *bs)
{
   setStates(bs->readInt(mainParts.size() * 2));
}

// 0x464710 (slot 8): sets the part states (2 bits each, last main part first) and updates the parts whose state changed
void ESDamage::setStates(unsigned s)
{
   unsigned old;
   if (states != s)
   {
      old = states;
      states = s;
      destroyedParts.clear();
      for (int i = mainParts.size() - 1; i >= 0; i--)
      {
         unsigned st = s & 3;
         if (st != (old & 3))
         {
            switch (st)
            {
            case 0: setHealthColor(mainParts[i], 0, 0); break;
            case 1: setHealthColor(mainParts[i], 0x3f, 0); break;
            case 2: setHealthColor(mainParts[i], 0x7f, 0); break;
            case 3: setHealthColor(mainParts[i], 0xbf, 0); break;
            }
         }
         s = s >> 2;
         old = old >> 2;
      }
   }
}

