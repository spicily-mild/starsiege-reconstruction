// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x443054 processArguments, 64 B). Names are GUESSES (turret_q.h).
// Retail ORs 0x10000 into the word at +0x48: SimObject::type (protected; simBase.h), not SimObject::flags (+0x10) nor StaticShape::flags (+0x164). 154th.
#include "code/turret_q.h"
#include "console.h"
#include <stdlib.h>

bool Turret::processArguments(int argc, const char **argv)
{
   if (argc != 1)
   {
      Console->printf("Turret: one argment required (base tag)");
      return false;
   }
   setDef(atoi(argv[0]));
   type.set(0x10000);   // +0x48 is SimObject::type (protected), not flags (154th R44: simBase.h SimObject::flags is +0x10)
   return true;
}
