// Reconstruction (Turret, Starsiege-only; retail 1.000 0x443020-0x443054: findDef). NOT exact, not in the swaps: retail loads the table address from 0x71e4d0 into ebx per iteration and uses plain shl/add index arithmetic (no scaled lea); 4 spellings tried (Vector global, int+int arrays, cast arithmetic), best 65% raw. Names are GUESSES (turret_p.h).
#include "turret_p.h"

extern int  turretDefCount;      // 0x71e4c4 (GUESS 0.3: the number of turret definitions)
extern int  turretDefArray;      // 0x71e4d0 (GUESS 0.3: the address of their table; an int, as the retail index arithmetic shows)

// 0x443020 (GUESS name): the definition whose id (its first field) is `id`, or 0
TurretDef *Turret::findDef(int id)
{
   for (int i = 0; i < turretDefCount; i++)
   {
      int t = turretDefArray;
      if (id == (*(TurretDef **)(i * 4 + t))->id)
         return *(TurretDef **)(i * 4 + t);
   }
   return 0;
}
