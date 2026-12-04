// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x4394a8-0x439854: sub_4394a8, the eye transform, 940 B).
// Copy of the Tank twin (tank_p2.cpp Tank::sub_431064, 0x431064): the same code at the same member offsets. Names GUESSES (0.2).
#include "code/flyer_vg.h"
#include <string.h>
#include <m_mul.h>
#include "console.h"

extern void vehicleAttachCamera(SimObject *cam, Vehicle *v);   // 0x406cc0 (GUESS 0.2)
extern void sub_4053d4(SimObject *o);                          // 0x4053d4 (GUESS 0.1)
extern void sub_61ac10(TS::ShapeInstance::NodeInstance *n);    // 0x61ac10 (GUESS 0.1)

// 0x4394a8 (GUESS 0.2): build the eye transform for the camera: mode 1 follows the part's transform (or hands the camera to the orbit camera),
// otherwise the node's matrix is used; then the aim rotation times it times the vehicle transform, with the columns made orthonormal
void Flyer::sub_4394a8()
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
            sub_4053d4(cam);
         }
         Console->evaluate("focusCamera(\"orbitCamera\");");
         return;
      }
   }
   else
   {
      base = obj594->getTransform(nodeIndex);
   }
   rm.set(*(EulerF *)&aimVec, eyePos);
   m_mul(rm, base, &t1);
   m_mul(t1, xform, &xform2);
   xform2.normalize();
}

