// Reconstruction (Starsiege-only; partial file p3 of the SimCameraEasy source, retail 1.000 0x409878-0x4098cc: the mode switch of the tick (the transform query 0x409860 is exact but stays in simCameraEasy.cpp: the swapped twin SimCameraEasy_g_4095a8 calls it as SimCameraEasy_g::onB, name_conflicts UNRESOLVED-AFTER-SWAP); no literals).
// The class is declared in simCameraEasy_p.h (names are GUESSES, see there); bounds and evidence of the whole file: simCameraEasy.cpp.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraEasy_p.h"

// 0x409878 (GUESS name 0.3): one step of the current mode (0: speeds from the axes, 1: orbit about a point, 2/3: follow, 4, 5: ...; the callees are written apart)
void SimCameraEasy::tick(float dt)
{
   switch (mode)
   {
      case 0:
         tickMode0(dt);
         break;
      case 1:
         tickMode1();
         break;
      case 2:
      case 3:
         tickMode23();
         break;
      case 4:
         tickMode4();
         break;
      case 5:
         tickMode5();
   }
}
