// Reconstruction (UNSWAPPED draft of esBeamRenderImage.cpp, retail 1.000 0x49328c-0x493360: ESBeam onMessageEvent (212 B, DIFF: our register choice caches manager in esi, retail reloads it; stop rule)).
// File bounds and evidence: esBeamRenderImage_p1.cpp, layout esBeamRenderImage_p.h. Names are GUESSES. 0x493170 (processEvent) is the
// twin recon/twins/int/code/ESBeam2_493170.cpp (swapped by itself); its code is copied here and the twin line is to be dropped.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esBeamRenderImage_p.h"

// 0x49328c (guess onMessageEvent): message 0 (server) schedules message 1 a second later, a client only notes it; message 1 deletes the beam
bool ESBeam::onMessageEvent(const SimMessageEvent *ev)
{
   switch (ev->message)
   {
      case 0:
         if (SimGame::get()->getManager(SimGame::SERVER) == getManager())
         {
            SimMessageEvent::post(this, getManager()->getCurrentTime() + 1.0f, 1);
            f50a = true;
         }
         else
            f545 = true;
         break;
      case 1:
         deleteObject();
         break;
   }
   return true;
}

