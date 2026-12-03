// Reconstruction (retail 1.000), Starsiege-only: esDamage_rk2, Damage::Damage() 0x462f60 (guess 0.3), cut from the draft (wf_damage).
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
struct DamageName { int id; const char *name; };
extern char partNodeNames[0x37][32];   // esDamage_p1.cpp (0x6c5138)

// 0x462f60
Damage::Damage()
{
   needsLink = true;
   lookupDirty = true;
   changedCount = 0;
   flag4 = false;
   flag5 = false;
   sink = 0;
}

