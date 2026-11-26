// Reconstruction (Starsiege-only; partial file p1 of the SimCameraEasy source, retail 1.000 0x40898c-0x4089ac: the out-of-line copy of the inline test isLive; no literals).
// The class is declared in simCameraEasy_p.h (names are GUESSES, see there); bounds and evidence of the whole file: simCameraEasy.cpp.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraEasy_p.h"

// 0x40898c (GUESS name 0.3): true unless a recording plays back and the camera stream is live
bool SimCameraEasy::isLive()
{
   return !playback || recordOnly;
}
