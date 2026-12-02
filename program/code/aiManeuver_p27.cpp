// Reconstruction (partial file p27 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): retail 0x42a30c (retail 0x42a30c-0x42a4b4; the
// constants 0x42a4a8-0x42a4b4 are 1e-12 (IsEqual epsilon), 0.0, 5.0). GUESS name sub_42a30c 0.2: "has the goal been reached/passed?" test.
// Read aiManeuver.cpp for the file bounds. Evidence: unk195 flag, unkAc goal kind 2 (an object) with maneuver 0 or maneuver 7 (formation):
// the vector to the object (+0xbc of the target and of the vehicle = the transform's p) against the vehicle's row 1 (forward) and the goal
// point; otherwise the vehicle definition's +0x80 value against unk64 (the planar distance, 0x4267e8) with 5.0.
#include "aiManeuver_p.h"

// 0x42a30c
bool Navigator::sub_42a30c()
{
   if (!unk195 || (unkAc == 2 && !IsZero(((NavShapeObj *)target)->f4f0)))
      return false;
   if ((unkAc == 2 && maneuver != 0) || maneuver == 7)
   {
      Point3F a = ((SimMovement *)target)->getTransform().p;
      const Point3F &vp = vehicle->getTransform().p;
      a -= vp;
      Point3F fwd;
      vehicle->getTransform().getRow(1, &fwd);
      if (m_dot(a, fwd) > 0.0f)
      {
         Point3F c = unk50 ? pos58 : pos44;
         c -= vp;
         if (m_dot(c, a) < 0.0f)
            return true;
      }
      return false;
   }
   float f = vehicle->def->f80;
   if (f == 0.0f)
      return false;
   return unk64 / -f <= 5.0f;
}
