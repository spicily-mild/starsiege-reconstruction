// Reconstruction (Starsiege-only; partial file p6 of the SimCameraEasy source, retail 1.000 0x40b4c4-0x40b570: startMode5 (groundZ 0x40b570 stays in simCameraEasy.cpp: DIFF); no string literals).
// The class is declared in simCameraEasy_p.h (names are GUESSES, see there); bounds and evidence of the whole file: simCameraEasy.cpp.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraEasy_p.h"
#include <m_mul.h>

// 0x40b4c4 (GUESS name 0.3): mode 5: two points, the second clamped above the ground (+2, the constant at 0x40b56c)
void SimCameraEasy::startMode5(SimObject *a, Point3F *p, Point3F *q)
{
   float h;
   if (a != 0)
   {
      unloadSae();
      mode = 5;
      setAims(a, 0);
      aim.pa = *p;
      aim.pb = *q;
      if (groundZ(&aim.pb, &h) && aim.pb.z <= h)
         aim.pb.z = h + 2.0f;
      recordStart();
   }
}
