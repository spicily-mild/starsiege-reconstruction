// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x443054 processArguments, 64 B). Names are GUESSES (turret_q.h).
// Retail ORs 0x10000 into SimObject::flags (+0x48); StaticShape's own `flags` (+0x164) hides it, so the base member is named with its class.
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
   flags.set(0x10000);   // NOT exact: see note; hits StaticShape::flags (+0x164)
   return true;
}
