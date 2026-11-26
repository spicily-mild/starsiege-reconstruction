// Reconstruction (Starsiege-only; part 2 of the SimCameraFly source, retail 1.000 0x48c948-0x48ca0c; every name is a GUESS, see simCameraFly_p.h).
// File bounds and evidence: simCameraFly.cpp (camfly, 2026-11-26). This part holds clampNear and sub_48c98c (exact).
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraFly_p.h"
#include <string.h>
#include "simAction.h"
#include <math.h>

// 0x48c948 (GUESS name 0.3): keeps *v within range of center
void clampNear(float *v, float center, float range)
{
   if (*v > center)
   {
      if (*v - center > range)
         *v = center + range;
   }
   else if (*v - center < -range)
      *v = center - range;
}

// 0x48c98c (GUESS name 0.3, as playerPacketStream_p.h: a free function): records the flight state
void sub_48c98c(SimObject *cam, StreamIO *s)
{
   SimCameraFly *c = (SimCameraFly *)cam;
   c->updateAxes();
   s->write(0xc, &c->inLin);
   s->write(0xc, &c->inAng);
   s->write(0xc, &c->lin.pos);
   s->write(0xc, &c->lin.vel);
   s->write(0x10, &c->ang.q);
   s->write(0xc, &c->ang.vel);
}
