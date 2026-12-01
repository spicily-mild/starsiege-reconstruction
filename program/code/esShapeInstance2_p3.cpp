// Reconstruction (retail 1.000), Starsiege-only: PART 3 of the object-helper file esShapeInstance2.cpp (bounds and evidence there), retail 0x4bd5bc-0x4bd620 (Vehicle::getZoneClass). Names are GUESSES (0.2).
#include "esShapeInstance_p.h"
#include "simCollision.h"
#include "simContainer.h"

// 0x4bd5bc (GUESS 0.3, as vehicleOrders.h Vehicle::getZoneClass): the slot of this vehicle's id in the list of its target (the vector of a Vehicle, or a
// StaticShape's target table), 0 without a target or when not found
int Vehicle::getZoneClass()
{
   TargetObj *t = attackTarget;
   if (t == 0)
      return 0;
   if (t->getType().test(0x200))
   {
      int r = ((Vehicle *)t)->sub_46fc80(id);
      if (r != -1)
         return r;
   }
   else if (t->getType().test(0x1000))
   {
      int r = ((StaticShape *)t)->findTarget(id);
      if (r != -1)
         return r;
   }
   return 0;
}
