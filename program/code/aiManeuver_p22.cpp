// Reconstruction (partial file p22 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): retail 0x42a018. GUESS name 0.2.
// Read aiManeuver.cpp for the file bounds and the evidence.
// Constants: 0x42a0e0/e4 = -0.6f/0.6f, 0x42a0e8/ec = 1.0f/-1.0f, 0x42a0f0 = 0.76794487f (0x3f449809 = 0.76794487f = 44 degrees).
#include "aiManeuver_p.h"
#include <m_trig.h>
#include <math.h>

// 0x42a018 (GUESS 0.2: start a turn: unk00 = -1, unk04 = -/+0.6 by the vehicle's flag 1, and when the angle between the vector at +0xd8 (the
// ints are really a Point3F) and the vehicle transform's row 1 is 0.7679 rad (44 degrees) or more, unkA4 = 2)
void Navigator::sub_42a018()
{
   unk00 = -1.0f;
   unk04 = self.vehicle->bit3c() == 0 ? -0.6f : 0.6f;   // GUESS: the byte at Vehicle +0x3c, bit 1 (member unknown, see aiManeuver_p.h)
   Point3F row;
   self.vehicle->getTransform().getRow(1, &row);
   float ang, d, c;
   d = m_dot(avoid.unkD8, row);
   c = d >= 1.0f ? 1.0f : (d <= -1.0f ? -1.0f : d);
   ang = acos(c);
   if (ang >= 0.76794487f)
      avoid.unkA4 = 2;
}
