// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x443054 processArguments, 64 B; retail name Turret::processArguments (callee string "Turret: one argment required (base tag)"). Header turret_wb.h = wa_turret_p.h plus the declaration.
#include "code/turret_wb.h"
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
   flags.set(0x10000)   // NOT exact: retail ORs SimObject::flags (+0x48, private in simBase.h; needs friend or accessor), this hits the +0x164 member;
   return true;
}
