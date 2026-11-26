// Reconstruction (partial file, head of the Flyer sources; retail 1.000 0x43705c-0x437094: findDef). Names are GUESSES (see flyer_p.h).
#include "flyer_p.h"

// retail: a global Vector of the Flyer definitions (count 0x71e4a0, array 0x71e4b0; its static constructor and destructor are in the end block of the first file). GUESS name, as tankDefs.
extern Vector<VehicleDef *> flyerDefs;

// 0x43705c (static; GUESS name Flyer::findDef, 0.5: the same shape as Tank::findDef)
VehicleDef *Flyer::findDef(int id)
{
   for (int i = 0; i < flyerDefs.size(); i++) { VehicleDef *d = flyerDefs[i]; if (id == d->id) return flyerDefs[i]; }
   return 0;
}
