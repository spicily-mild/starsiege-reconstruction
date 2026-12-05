// Reconstruction (partial file of the middle of the Tank sources, Starsiege-only; retail 1.000 0x430eac-0x431414: sub_430eac and sub_430f70 (the turret controls)). A contiguous run of the exact
// functions of tank_p2.cpp (read that file for the bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"
#include <string.h>
#include <m_mul.h>
#include "console.h"
extern void sub_4053d4(SimObject *o);                          // 0x4053d4 (GUESS 0.1)
extern void vehicleAttachCamera(SimObject *cam, Vehicle *v);   // 0x406cc0 (GUESS 0.2)

// 0x430eac (GUESS 0.2): the turn that eases the turret back when the turn control is released (the degree-size test ends the easing)
float Tank::sub_430eac()
{
   if ((unkC88 > 0.0f ? unkC88 : -unkC88) < 0.017453292f)
   {
      flagC3c = 0;
      return 0.0f;
   }
   float rate = -unkC88 / stepDelta;
   float lim = def->aimRate;
   if ((rate > 0.0f ? rate : -rate) > lim)
   {
      if (unkC88 > 0.0f)
         return -lim * stepDelta;
      return lim * stepDelta;
   }
   return -unkC88;
}

// 0x430f70 (GUESS 0.2): the turret controls: the pitch target from the pitch axis, the turn target from the turn axis (wrapped to +-pi)
void Tank::sub_430f70()
{
   Axis *a = axisD;
   unkCb0 = a->get() * a->scale * v450.x;
   Axis *b = axisC;
   float d = b->get() * b->scale;
   if (flagC3c)
   {
      if (d == unkC44)
         d = sub_430eac();
      else
         flagC3c = 0;
   }
   if (d != 0.0f)
   {
      axisC->clear();
      float c = unkC88 + d;
      if (c > 3.14159265358979323846)
         c -= 6.2831855f;
      else if (c < -3.14159265358979323846)
         c = 6.2831855f + c;
      unkCb4 = c;
      flagCac = 1;
   }
}

// 0x431064 (GUESS 0.2): build the eye transform for the camera: mode 1 follows the part's transform (or hands the camera to the orbit camera),
// otherwise the node's matrix is used; then the aim rotation times it times the vehicle transform, with the columns made orthonormal
void Tank::sub_431064()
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
   else
   {
      // 181st: no `int i = nodeIndex` local: retail reads the index before the instance (strict SAME-SHAPE; the local gave 98.2%)
      TS::ShapeInstance::NodeInstance *n = obj594->getNode(nodeIndex);   // was (ShapeNode *) obj594->getNode(i), a stand-in for NodeInstance (W-014)
      n->animateThis(obj594);   // was sub_61ac10(n) (stand-in), 2026-12-04
      base = *n->fpTransform;
   }
   rm.set(*(EulerF *)&aimVec, eyePos);
   m_mul(rm, base, &t1);
   m_mul(t1, xform, &xform2);
   xform2.normalize();
}
