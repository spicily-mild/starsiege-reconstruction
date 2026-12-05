// Reconstruction (flyerw8 run, part 3; Flyer, Starsiege-only; retail 1.000 0x43c410). Names are GUESSES (see flyer_w8_p.h).
// File bounds (evidence, flyerw8): see flyer_w8_p2.cpp; the 1999 Flyer file runs 0x43b080 .. past 0x43e59c, 0x43b1c4 (clampedScale) is a swapped twin.
#include <grdBlock.h>
#include <grdFile.h>
#include "code/flyer_w8_p.h"
#include <m_mul.h>

float __stdcall clampedScale(float a, float b);   // 0x43b1c4 (recon/twins/int/code/clampedScale_43b1c4.cpp, swapped)

// 0x43c410 (GUESS 0.2: the angular velocity from the three steering inputs: clamp each to -1..1, add the noise vCA0, scale by the definition's
// rates (0x43b194, 0x43b1a4, 0x43b1b4 through clampedScale) and f3a8, build the rotation, express it in the vehicle frame (inverse * rot * transform)
// and set the angular velocity to the angles of the result)
void Flyer::sub_43c410(float a, float b, float c)
{
   a = a >= 1.0f ? 1.0f : (a <= -1.0f ? -1.0f : a);
   b = b >= 1.0f ? 1.0f : (b <= -1.0f ? -1.0f : b);
   c = c >= 1.0f ? 1.0f : (c <= -1.0f ? -1.0f : c);
   a = vCA0.x + a;
   b = vCA0.y + b;
   c = vCA0.z + c;
   a = clampedScale(sub_43b194(), a);
   b = clampedScale(sub_43b1a4(), b);
   c = clampedScale(sub_43b1b4(), c);
   a = f3a8 * a;
   b = f3a8 * b;
   c = f3a8 * c;
   EulerF e(a, b, c);
   RMat3F rm, t1;
   e.makeMatrix(&rm);
   RMat3F inv(getTransform());
   inv.inverse();
   m_mul(inv, rm, &t1);
   m_mul(t1, getTransform(), &rm);
   EulerF out;
   out.set(rm);
   Point3F w(out.x, out.y, out.z);
   setAngulerVelocity(w);
}
