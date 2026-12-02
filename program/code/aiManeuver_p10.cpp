// Reconstruction (partial file p10 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file). Retail 1.000 0x42d800-0x42d834: 0x42d800.
// Read aiManeuver.cpp for the file bounds, the evidence and the guessed names.
#include "aiManeuver_p.h"

// 0x42d800 (GUESS 0.2: copy the target's transform (13 dwords at +0x94 of the object at +0x78) and take pos80 through it)
void Navigator::sub_42d800(TMat3F *out, Point3F *res)
{
   *out = ((SimMovement *)tgt.target)->getTransform();
   m_mul(tgt.pos80, ((SimMovement *)tgt.target)->getTransform(), res);
}
