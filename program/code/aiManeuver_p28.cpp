// Reconstruction (partial file p28 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): retail 0x42a574 (retail 0x42a574-0x42a724; the
// constant 0x42a724 is 0.0). GUESS name sub_42a574 0.2: "is the target ahead?" test. Read aiManeuver.cpp for the file bounds.
// Evidence: the transform of the target (+0x94, 0x28 bytes of flags+rotation then p at +0xbc) is copied (rep movsd of 9 dwords), for a type
// 0x200000 target (unk9e) turned by its angle at +0xc88 (Tribes' RMat3F::preRotateZ, the sincos call 0x64f485), row 1 (forward) of it;
// the answer is the 2D dot product of (target position - vehicle position) with that row, > 0.
#include "aiManeuver_p.h"
#include <m_trig.h>

// 0x42a574
bool Navigator::sub_42a574()
{
   Point3F fwd;
   if (tgt.unk9e)
   {
      TMat3F m = ((SimMovement *)tgt.target)->getTransform();
      m.preRotateZ(((NavShapeObj *)tgt.target)->angleC88);
      m.getRow(1, &fwd);
   }
   else
      ((SimMovement *)tgt.target)->getTransform().getRow(1, &fwd);
   Point3F d = ((SimMovement *)tgt.target)->getTransform().p;
   d -= self.vehicle->getTransform().p;
   return d.x * fwd.x + d.y * fwd.y > 0.0f;
}
