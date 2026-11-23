// Reconstruction (Starsiege-only; partial file p2 of the SimCameraOrbit source, retail 1.000 0x405090-0x405174). All the functions of this part are exact (EXACT in port_file).
// The class, its members and the free functions are declared in simCameraOrbit.h (names are GUESSES, see there); bounds and evidence of the whole file: simCameraOrbit.cpp.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraOrbit.h"
#include <string.h>

// 0x405090 (slot 14)
void SimCameraOrbit::onRemove()
{
   if (target)
      clearNotify(target);
   if (target2)
      clearNotify(target2);
   Parent::onRemove();
}

// 0x4050c4 (slot 18)
void SimCameraOrbit::onDeleteNotify(SimObject *object)
{
   if (object == target)
   {
      target = 0;
      if (!isRemoved())
      {
         if (hasSaved)
         {
            clearNotify(savedTarget);
            restoreTarget(savedTarget, savedAngles.x, savedAngles.y, savedAngles.z);
            hasSaved = false;
            savedTarget = 0;
         }
         else
            nextTarget(1);
      }
   }
   if (object == target2)
      target2 = 0;
   if (hasSaved && object == savedTarget)
   {
      hasSaved = false;
      savedTarget = 0;
   }
}
