// Reconstruction (partial file of the Flyer; retail 1.000 0x438d0c-0x438dc8: processQuery). Twin of Tank::processQuery 0x430674 (tank_p1e.cpp).
// Names are GUESSES (see flyer_q.h).
#include "flyer_p.h"   // was code/flyer_q.h (merged into flyer_p.h, 154th R10)

// 0x438d0c (vtable slot 9): the case bodies follow the retail order (0x402, 0x401, 0x495, 0x400, 0x492, 0x406)
bool Flyer::processQuery(SimQuery *q)
{
   if (isRemoved())
      return false;
   switch (q->type)
   {
   case SimRenderQueryImageType:
      return onSimRenderQueryImage((SimRenderQueryImage *)q);
   case SimObjectTransformQueryType:
      return sub_438f94(q);
   case 0x495:
      return sub_43b020(q);
   case SimCameraQueryType:
      return sub_438dc8((SimCameraQuery *)q);
   case 0x492:
      setMaskBits(0x80);
      return weapons->processQuery(q);
   case SimImageTransformQueryType:
      {
         SimImageTransformQuery *iq = (SimImageTransformQuery *)q;
         iq->transform = getTransform();
      }
      break;
   default:
      return Vehicle::processQuery(q);
   }
   return true;
}
