// Reconstruction (Starsiege-only; partial file p1 of the SimCameraOrbit source, retail 1.000 0x404968-0x404988). All the functions of this part are exact (EXACT in port_file).
// The class, its members and the free functions are declared in simCameraOrbit.h (names are GUESSES, see there); bounds and evidence of the whole file: simCameraOrbit.cpp.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraOrbit.h"
#include <string.h>

// 0x404968 (GUESS name 0.3; the Vehicle file calls it): the three orbit values as the constructor sets them
void SimCameraOrbit::resetView()
{
   dist = 20.0f;
   azimuth = 3.14159274f;
   elevation = 0;
}

