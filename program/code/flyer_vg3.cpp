// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x439368-0x439438: getEyeTransform, vtable slot 62, 208 B).
// Twin of Tank::getEyeTransform (tank_p2g.cpp, 0x430df4) with one addition: when the vehicle belongs to the server manager the result is taken
// with the transform at +0xc0c instead of the vehicle transform (GUESS 0.2 name xformC0c). Names GUESSES (0.2).
#include "code/flyer_vg.h"
#include "simGame.h"
#include <m_mul.h>

void Flyer::getEyeTransform(TMat3F *out)
{
   TMat3F node;
   node = obj594->xformAt(nodeIndex);
   TMat3F rm(*(EulerF *)&aimBlock, eyePos);
   TMat3F tmp;
   m_mul(rm, node, &tmp);
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      m_mul(tmp, xformC0c, out);
   else
      m_mul(tmp, xform, out);
}
