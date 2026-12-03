// Reconstruction (partial file, twin integration). Retail 1.000 0x4095a8-0x4095c5 (1 function, 30 B, no _DATA).
// Code from recon/twins/left2.cpp (twin left2: SimCameraEasy::processQuery, verified SAME-SHAPE by scripts/twin_verify.py).
// 2026-12-03 (150th): the stand-in class SimCameraEasy_g (handlers onA/onB, query CQuery_g) is replaced by the real class of
// simCameraEasy_p.h: part simCameraEasy_x4.cpp now holds the 0x401 handler under its real name (onSimObjectTransformQuery 0x409860),
// and the stand-in call `SimCameraEasy_g::onB` was an unresolved external in the relink. was: SimCameraEasy_g::processQuery(CQuery_g*).
// Names are GUESSES (processQuery 0.6: SimObject's virtual, the Tribes cameras' form; the handlers as in the header).
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraEasy_p.h"

// 0x4095a8
bool SimCameraEasy::processQuery(SimQuery *query)
{
   switch (query->type) {
      case 0x400: return onSimCameraQuery((SimCameraQuery *)query);
      case 0x401: return onSimObjectTransformQuery((SimObjectTransformQuery *)query);
      default: return false;
   }
}
