// Reconstruction (Starsiege-only; part x4 of the SimCameraEasy source, retail 1.000 0x409860: onSimObjectTransformQuery; draft of wa_cameasy 2026-12-03). Class: simCameraEasy_p.h (names are GUESSES).
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraEasy_p.h"

// 0x409860 (processQuery case 0x401): hands out the camera transform
bool SimCameraEasy::onSimObjectTransformQuery(SimObjectTransformQuery *q)
{
   q->tmat = tmat;
   q->tmat.flags |= 3;
   return true;
}
