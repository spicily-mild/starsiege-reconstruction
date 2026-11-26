// Reconstruction (Starsiege-only; part 1 of the SimCameraFly source, retail 1.000 0x48c300-0x48c330; every name is a GUESS, see simCameraFly_p.h).
// File bounds and evidence: simCameraFly.cpp (camfly, 2026-11-26). This part holds SimCameraFly::onSimObjectTransformQuery (exact).
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraFly_p.h"
#include <string.h>
#include "simAction.h"
#include <math.h>

// 0x48c300 (GUESS name)
bool SimCameraFly::onSimObjectTransformQuery(SimObjectTransformQuery *query)
{
   TMat3F &tm = query->tmat;
   QuatF *qp = &ang.q;
   const Point3F *pp = &lin.pos;
   tm.p = *pp;
   qp->makeMatrix(&tm);
   tm.flags |= 2;
   return true;
}
