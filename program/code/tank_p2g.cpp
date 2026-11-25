// Reconstruction (partial file of the middle of the Tank sources, Starsiege-only; retail 1.000 0x430df4-0x430eac: getEyeTransform (was written 0x430df8-0x430eaa until 2026-11-25)). Exact
// since the AimObj Vector<TMat3F> member (quirk C40, 2026-11-21). A function of tank_p2.cpp (read that file for the bounds and the
// evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"
#include <m_mul.h>

// 0x430df4 (vtable slot 62, scripting-table name getEyeTransform): the eye transform: the aim rotation at the eye offset, times the
// node transform, times the vehicle transform
void Tank::getEyeTransform(TMat3F *out)
{
   obj594->setDetailLevel(0);
   obj594->updateDetail();
   TMat3F node;
   node = obj594->xformAt(nodeIndex);
   TMat3F rm(*(EulerF *)&aimBlock, eyePos);
   TMat3F tmp;
   m_mul(rm, node, &tmp);
   m_mul(tmp, xform, out);
}
