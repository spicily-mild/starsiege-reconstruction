// Reconstruction (partial file p5 of esBeamRenderImage.cpp, retail 1.000 0x49234c: ESBeam node-index advance, 24 B). Pass 2 (beam2, 2026-11-27).
// File bounds: see esBeamRenderImage.cpp. Names are GUESSES.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esBeamRenderImage_p.h"

// 0x49234c (guess advanceNode, 0.3): nextNode = (nextNode + 1) % nodeCount. Ghidra shows a returned quotient, but retail's only idiv leaves
// the remainder stored and the quotient in eax unused: the function is void (first try with `return r / nodeCount` compiled a second idiv).
void ESBeam::advanceNode()
{
   nextNode = (nextNode + 1) % nodeCount;
}
