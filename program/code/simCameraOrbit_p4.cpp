// Reconstruction (Starsiege-only; partial file p4 of the SimCameraOrbit source, retail 1.000 0x4055c8-0x405610). All the functions of this part are exact (EXACT in port_file).
// The class, its members and the free functions are declared in simCameraOrbit.h (names are GUESSES, see there); bounds and evidence of the whole file: simCameraOrbit.cpp.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraOrbit.h"
#include <string.h>

// 0x4055c8
bool SimCameraOrbit::onSimObjectTransformQuery(SimObjectTransformQuery *query)
{
   query->tmat = transform;
   return true;
}

// 0x4055e0 (GUESS name 0.2): limits *v to [-limit, limit]; an inline of the 1999 source that is emitted out of line here (no caller in the part written so far)
void clampSymmetric(float *v, float limit)
{
   if (*v > limit)
      *v = limit;
   else if (*v < -limit)
      *v = -limit;
}

