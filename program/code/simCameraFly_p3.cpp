// Reconstruction (Starsiege-only; part 3 of the SimCameraFly source, retail 1.000 0x48cb94-0x48cbf8; every name is a GUESS, see simCameraFly_p.h).
// File bounds and evidence: simCameraFly.cpp (camfly, 2026-11-26). This part holds SimCameraFly::attach (exact).
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraFly_p.h"
#include <string.h>
#include "simAction.h"
#include <math.h>

// 0x48cb94 (GUESS name 0.3): takes over the position and orientation of a target
void SimCameraFly::attach(SimObject *target)
{
   if (target)
   {
      SimObjectTransformQuery q;
      if (target->processQuery(&q))
      {
         lin.pos = q.tmat.p;
         ang.q.set(q.tmat);
      }
   }
   lastTime = manager->getCurrentTime();
}
