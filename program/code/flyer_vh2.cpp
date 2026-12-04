// Reconstruction (partial file of the Flyer; retail 1.000 0x43e59c). Names are GUESSES (see flyer_rc.h / flyer_vh.h).
#include "grdBlock.h"
#include "grdFile.h"
#include "code/flyer_vh.h"
#include <m_dot.h>

// 0x43e59c (GUESS 0.1: sibling of 0x43ea20 that steers toward a planar direction p: from the dot of the levelled second row with p it sets the
// roll input +0xd48, the pitch input +0xd44 (limited by def +0x234 against the first row's z) and the input +0xd40 as 0x43ea20 does)
void Flyer::sub_43e59c(const Point2F &p, float f)
{
   float z;
   Point3F r0, r1, r2;
   getTransform().getRow(0, &r0);
   getTransform().getRow(1, &r1);
   getTransform().getRow(2, &r2);
   if (r1.z > 0.9f || r1.z < -0.9f) {
      sub_43f4f4();
      return;
   }
   z = r1.z;
   r1.z = 0;
   r1.normalize();
   float t = m_dot(*(Point2F *)&r1, p);
   vD40.z = (1.0f - t) * 3.0f;
   if (m_dot(*(Point2F *)&r0, p) > 0.0f)
      vD40.z = -1.0f * vD40.z;
   if (t > 0.75f) {
      Point2F v = *(Point2F *)((char *)this + 0x194);
      if (m_dot(v, v) > 0.01) {
         v.normalize();
         float d = m_dot(*(Point2F *)&r1, v);
         vD40.y = (1.0f - d) * -1.5f * 0.5f;
         if (m_dot(*(Point2F *)&r0, v) < 0.0f)
            vD40.y = -1.0f * vD40.y;
         if (r0.z > ((FlyerDef *)def)->f234 + 0.1f)
            vD40.y = r0.z - ((FlyerDef *)def)->f234;
         else if (r0.z < -((FlyerDef *)def)->f234 - 0.1f)
            vD40.y = r0.z + ((FlyerDef *)def)->f234;
      }
   } else {
      vD40.y = (1.0f - t) * -3.0f * 0.5f;
      if (m_dot(*(Point2F *)&r0, p) > 0.0f)
         vD40.y = -1.0f * vD40.y;
      if (r0.z > ((FlyerDef *)def)->f234 + 0.1f)
         vD40.y = r0.z - ((FlyerDef *)def)->f234;
      else if (r0.z < -((FlyerDef *)def)->f234 - 0.1f)
         vD40.y = r0.z + ((FlyerDef *)def)->f234;
   }
   if (t < 0.25f)
      f = 0.5f * f;
   r2.z *= ((FlyerDef *)def)->f22c;
   if (m_dot(r2, r2) > 0.01f)
      r2.normalize();
   if (f > ((FlyerDef *)def)->f218) f = ((FlyerDef *)def)->f218;
   float q = ((FlyerDef *)def)->f21c * f / ((FlyerDef *)def)->f218;
   vD40.x = (m_dot(r2, r1) - q) * 3.0f;
   if (z > ((FlyerDef *)def)->f230 + 0.1f)
      vD40.x = ((FlyerDef *)def)->f230 - z;
   else if (z < -((FlyerDef *)def)->f230 - 0.1f)
      vD40.x = -z - ((FlyerDef *)def)->f230;
}
