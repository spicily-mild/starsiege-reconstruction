// Reconstruction (Starsiege-only; partial file p5 of the SimCameraOrbit source, retail 1.000 0x4064c0-0x406504). All the functions of this part are exact (EXACT in port_file).
// The class, its members and the free functions are declared in simCameraOrbit.h (names are GUESSES, see there); bounds and evidence of the whole file: simCameraOrbit.cpp.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraOrbit.h"
#include <string.h>

// 0x4064c0 (GUESS name 0.3): keeps *v within `range` of `center`
void clampAround(float *v, float center, float range)
{
   if (*v > center)
   {
      if (range < *v - center)
         *v = center + range;
   }
   else if (*v - center < -range)
      *v = center - range;
}

