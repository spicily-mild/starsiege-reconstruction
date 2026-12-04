// Reconstruction (partial file of the Flyer; retail 1.000 0x43ea20). Names are GUESSES (see flyer_rc.h / flyer_vh.h).
#include "grdBlock.h"
#include "grdFile.h"
#include "code/flyer_vh.h"
#include <m_dot.h>
#include <math.h>

// 0x43ea20 (GUESS 0.1: with the vehicle's second matrix row nearly vertical it falls back to 0x43f4f4; else levels the row, stores its
// third-row z at +0xd44 and a limited correction at +0xd40)
void Flyer::sub_43ea20(float f)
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
   vD40.y = r0.z;
   if (cos > 0) {
      r2.z *= ((FlyerDef *)def)->f22c;
      if (m_dot(r2, r2) > 0.01f)
         r2.normalize();
      if (f > ((FlyerDef *)def)->f218) f = ((FlyerDef *)def)->f218;
      float q = ((FlyerDef *)def)->f21c * f / ((FlyerDef *)def)->f218;
      vD40.x = (m_dot(r1, r2) - q) * 3.0f;
   }
   if (z > ((FlyerDef *)def)->f230 + 0.1f)
      vD40.x = ((FlyerDef *)def)->f230 - z;
   else if (z < -((FlyerDef *)def)->f230 - 0.1f)
      vD40.x = -z - ((FlyerDef *)def)->f230;
}
