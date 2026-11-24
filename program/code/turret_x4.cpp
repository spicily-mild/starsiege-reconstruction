// Reconstruction (Turret, Starsiege-only; retail 1.000 0x445c2c-0x445c9c: distanceTo). NOT exact, not in the swaps: retail subtracts the position components through chained fst/fstp st(0) with the two pointers kept in registers (an inline Point3F operator in another spelling); `d -= pos` gives the plain fstp form; 1 variant round. Names are GUESSES (turret_p.h).
#include "turret_p.h"
#include <m_point.h>

// 0x445c2c (GUESS name): the distance to the object `o` (0 for none); the float constant of the code is the 0 returned
float Turret::distanceTo(SimObject *o)
{
   if (o)
   {
      Point3F d = ((PosPeek *)o)->pos;
      d -= ((PosPeek *)this)->pos;
      return d.len();
   }
   return 0.0f;
}
