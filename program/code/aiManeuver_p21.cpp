// Reconstruction (partial file p21 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): retail 0x427ca0. GUESS name 0.2.
// Read aiManeuver.cpp for the file bounds and the evidence. The two constants at 0x427d28/0x427d2c are -500.0f and 500.0f.
#include "aiManeuver_p.h"
#include <m_trig.h>

// 0x427ca0 (GUESS 0.2: set the probe end point 500 units out along angle v (x = sin*-500, y = cos*500, z = +0x16c) and test it)
bool Navigator::sub_427ca0(NavRay *a, void *b, float v, void *d)
{
   a->p.set(m_sin(v) * -500.0f, m_cos(v) * 500.0f, st100.unk16c);
   return sub_428668(a, b, true, d);
}
