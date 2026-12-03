// Reconstruction (Starsiege-only; part x1 of the SimCameraEasy source, retail 1.000 0x40b41c-0x40b4c4: startMode4; draft of wa_cameasy 2026-12-03). No literals.
// Class declared in simCameraEasy_p.h (names are GUESSES). Bounds and evidence: simCameraEasy.cpp.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraEasy_p.h"
#include <m_mul.h>

struct XformView { char pad[0x94]; TMat3F tm; };  // as simCameraEasy.cpp
// 0x40b41c (GUESS name 0.3): mode 4: a point in the target's frame (q transformed by the target's transform) clamped above the ground
void SimCameraEasy::startMode4(SimObject *a, Point3F *p, Point3F *q)
{
   float h;
   Point3F *qq = q;  // retail keeps q in edi and spills p: a local copy of q gives that allocation
   if (a != 0)
   {
      unloadSae();
      mode = 4;
      setAims(a, 0);
      aim.pa = *p;
      m_mul(*qq, ((XformView *)a)->tm, &aim.pb);
      if (groundZ(&aim.pb, &h) && aim.pb.z <= h)
         aim.pb.z = h + qq->z;
      recordStart();
   }
}
