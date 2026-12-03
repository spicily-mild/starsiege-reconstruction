// Reconstruction (Starsiege-only; partial file p3_q of the SimCameraOrbit source, retail 1.000 0x4054ac-0x405518). processQuery: exact (try_func SAME-SHAPE, 152nd); the SimImageTransformQuery copy needs the local pointer (retail loads edi first). Names GUESSES, see simCameraOrbit.h.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraOrbit.h"
#include <string.h>
#include "actionCoordinator.h"   // ActionCoordinator::find, getFade


// 0x4054ac (GUESS name 0.5)
bool SimCameraOrbit::processQuery(SimQuery *query)
{
   switch (query->type)
   {
      case 0x400:
         return onSimCameraQuery(static_cast<SimCameraQuery *>(query));
      case 0x401:
         return onSimObjectTransformQuery(static_cast<SimObjectTransformQuery *>(query));
      case 0x407:
         static_cast<SimCollisionImageQuery *>(query)->count = 1;
         static_cast<SimCollisionImageQuery *>(query)->image[0] = &image;
         image.transform = transform;
         return true;
      case 0x406:
         SimImageTransformQuery *q = static_cast<SimImageTransformQuery *>(query);
         q->transform = transform;
         return true;
   }
   return false;
}
