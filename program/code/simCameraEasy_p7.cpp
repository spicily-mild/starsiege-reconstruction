// Reconstruction (Starsiege-only; partial file p7 of the SimCameraEasy source, retail 1.000 0x40a514-0x40a51c: mode 5 reuses mode 4's step 0x40a1f8 (its look-at body, draft in simCameraEasy.cpp, is DIFF); no literals).
// The class is declared in simCameraEasy_p.h (names are GUESSES, see there); bounds and evidence of the whole file: simCameraEasy.cpp.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraEasy_p.h"

// 0x40a514 (GUESS name 0.3): the mode 5 step is the mode 4 step
void SimCameraEasy::tickMode5()
{
   tickMode4();
}
