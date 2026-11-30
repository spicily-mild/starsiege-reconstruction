// Reconstruction (partial file of the Herc sources after the constructor file, Starsiege-only; retail 1.000 0x4a2f4c-0x4a3354, one exact function).
// Its literals "orbitCamera" / "focusCamera(...)" end mid-dword at 0x6c7c5f: the mid-dword _DATA device (docs/HARNESS.md; lead 2026-11-30).
// Read herc_p2.cpp for the bounds and the evidence; all names are GUESSES, see herc_p.h.
#include "herc_p.h"
#include <string.h>
#include <m_mul.h>
#include "console.h"
#include "bitstream.h"
#include "streamio.h"
#include <lzhstrm.h>
#include <stdlib.h>

extern void vehicleAttachCamera(SimObject *cam, Vehicle *v);   // 0x406cc0 (GUESS 0.2)
extern void sub_4053d4(SimObject *o);                          // 0x4053d4 (GUESS 0.1)

// 0x4a2f4c (GUESS 0.2; Tank twin 0x431064): build the eye transform for the camera: mode 1 follows the part's transform (or hands the
// camera to the orbit camera), otherwise the eye node's transform (y translation cleared) or the vehicle's own node is used; then the aim
// rotation times it times the vehicle transform, with the columns made orthonormal
void Herc::sub_4a2f4c()
{
   TMat3F base;
   TMat3F rm;
   TMat3F t1;
   if (mode == 1)
   {
      if (part69c)
      {
         base = xform6a0;
         xform = part69c->xf94;
         Point3F v = part69c->vel194;
         float t = manager->getCurrentTime() - part69c->t308;
         v.x = t * v.x;
         v.y = t * v.y;
         v.z = t * v.z;
         xform.p += v;
      }
      else
      {
         SimObject *cam = manager->findObject("orbitCamera");
         if (cam)
         {
            vehicleAttachCamera(cam, this);
            Console->evaluate("focusCamera(\"orbitCamera\");");
            sub_4053d4(cam);
         }
         return;
      }
   }
   else if (nodeA != -1 && nodeB != -1)
   {
      obj594->animateDetail(nodeB);
      base = obj594->xformAt(nodeA);
      base.p.y = 0;
   }
   else
      base = obj594->xformAt(nodeIndex);
   rm.set(*(EulerF *)&aimVec, eyePos);
   m_mul(rm, base, &t1);
   m_mul(t1, xform, &xform2);
   xform2.normalize();
}

