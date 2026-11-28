// Reconstruction (partial file p4 of esBeamRenderImage.cpp, retail 1.000 0x493360-0x4933c8: ESBeam onTimeEvent, processQuery).
// File bounds and evidence: esBeamRenderImage_p1.cpp, layout esBeamRenderImage_p.h. Names are GUESSES. 
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esBeamRenderImage_p.h"

// 0x493360 (guess onTimeEvent): steps the simulation when more than 0.0001 s passed
bool ESBeam::onTimeEvent(const SimEvent *)
{
   float now = manager->getCurrentTime();
   float dt = now - lastTime;
   if (dt > 0.0001)
   {
      lastTime = now;
      step(dt);
   }
   return true;
}

// 0x4933b0 (twin left2: processQuery); 0x402 is the image query handled by 0x4933c8 (1744 B, not written)
bool ESBeam::processQuery(SimQuery *q)
{
   switch (q->type) {
      case 0x402: return sub_4933c8((SimRenderQueryImage *)q);
   }
   return SimObject::processQuery(q);
}
