// Reconstruction (retail 1.000), Starsiege-only: PART 2 of the object-helper file esShapeInstance2.cpp (bounds and evidence there), retail 0x4bd1e4-0x4bd2a4 (targetHealth, with its two float literals at 0x4bd29c). Names are GUESSES (0.2).
#include "esShapeInstance_p.h"
#include "simCollision.h"
#include "simContainer.h"

// 0x4bd1e4 (GUESS name targetHealth 0.3): 0 for a non-vehicle-like object, the Damage fraction of part 0x40 for a Vehicle, 1 - f210/f20c for a
// StaticShape-like object that is not flagged (1 when f20c is not positive), else 0
float targetHealth(SimObject *obj)
{
   TargetObj *o = (TargetObj *)obj;
   if (!o->getType().test(0x10000))
      return 0.0f;
   if (o->getType().test(0x200))
      return o->obj234.getHealthFraction(0x40);
   if (o->getType().test(0x1000))
   {
      if (o->intact())
      {
         if (o->f20c <= 0.0f)
            return 1.0f;
         return 1.0f - o->f210 / o->f20c;
      }
      return 0.0f;
   }
   return 0.0f;
}

