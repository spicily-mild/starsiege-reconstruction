// Reconstruction (Starsiege-only; part 5 of the SimCameraFly source, retail 1.000 0x48d1c0-0x48d238; every name is a GUESS, see simCameraFly_p.h).
// File bounds and evidence: simCameraFly.cpp (camfly, 2026-11-26). This part holds FlyAngular ctor and set (exact).
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraFly_p.h"
#include <string.h>
#include "simAction.h"
#include <math.h>

// 0x48d1c0
FlyAngular::FlyAngular()
{
   EulerF e(0, 0, 0);
   q.set(e);
   c10 = 0;
   c14 = 0;
   Point3F *v = &vel;
   c1c = 0;
   c18 = 0;
   v->set(0, 0, 0);
}

// 0x48d210
void FlyAngular::set(float a, float b, float c)
{
   c10 = a;
   c14 = b;
   c1c = c;
   c18 = c14 / (c10 * c10);
}
