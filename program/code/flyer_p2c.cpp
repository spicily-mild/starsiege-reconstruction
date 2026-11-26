// Reconstruction (partial file; retail 1.000 0x4386cc-0x4386e4: onSimMessageEvent). Names are GUESSES (see flyer_p.h).
#include "flyer_p.h"

// 0x4386cc (retail name Flyer::onSimMessageEvent, processEvent case 0x401; twin SimMovingInterior::onSimTimerEvent job06)
bool Flyer::onSimMessageEvent(const SimMessageEvent *ev)
{
   switch (ev->message)
   {
   case 1:
      sub_43c3cc();
      break;
   default:
      return baseMessageEvent(ev);
   }
   return true;
}
