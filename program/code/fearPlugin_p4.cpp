// Reconstruction (partial file 4, DropPod file; retail 1.000 0x4ae184-0x4ae1b4: processQuery and processEvent). See fearPlugin_p3.cpp.
// The twin job07 (DropPod_g::processEvent) has the same shape; event type 0x40a runs 0x4ae1b4 (the landing/trigger step, GUESS name 0.2).
#include "fearPlugin_p.h"

bool DropPod::processQuery(SimQuery *query)
{
   switch (query->type)
   {
      case 0x402:
         return getRenderImage(query);
   }
   return SimNetObject::processQuery(query);
}

bool DropPod::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case 0x40a:
         return onTrigger();
   }
   return SimNetObject::processEvent(event);
}
