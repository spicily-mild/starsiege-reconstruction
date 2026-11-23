// Reconstruction (Starsiege-only; partial file p3 of the SimCameraOrbit source, retail 1.000 0x4053d4-0x4054ac). All the functions of this part are exact (EXACT in port_file).
// The class, its members and the free functions are declared in simCameraOrbit.h (names are GUESSES, see there); bounds and evidence of the whole file: simCameraOrbit.cpp.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraOrbit.h"
#include <string.h>

// inline in the 1999 source (GUESS): clears a vector through a reference (retail: lea + stores through the pointer)
static inline void zero3(Point3F &p) { p.x = p.y = p.z = 0.0f; }

// 0x4053d4 (GUESS name 0.1; the Tank/Herc files call it): seed the three axes
void sub_4053d4(SimObject *o)
{
   SimCameraOrbit *c = (SimCameraOrbit *)o;
   c->axisB.sub_4843b0(0.1f, 0.25f);
   c->axisA.sub_4843b0(0.06f, 0.25f);
   c->axisC.sub_4843b0(0.02f, 0.25f);
}

// 0x405418 (GUESS name 0.3): called when the camera is mounted
void SimCameraOrbit::initAxes()
{
   zero3(accel);
   zero3(speed2);
   axisA.sub_484428();
   axisA.sub_4843b0(0, 0.25f);
   axisB.sub_484428();
   axisB.sub_4843b0(0, 0.25f);
   axisC.sub_484428();
   axisC.sub_4843b0(0, 0.25f);
   lastTime = manager->getCurrentTime();
}

