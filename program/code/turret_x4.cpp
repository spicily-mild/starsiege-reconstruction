// Reconstruction (Turret, Starsiege-only; retail 1.000 0x445c2c-0x445c9c: distanceTo). EXACT since 2026-12-01 (lead): the body is an inline helper taking two `const Point3F &` (retail moves this and o into edi/ebp and takes both references before the copy) that copies the first and returns `(d -= b).len()` (the used compound assignment gives fst + fstp st(0) per component: BORLAND_QUIRKS C54). The helper's name `distBetween` is a GUESS (0.1; no Tribes or fork function of that shape found by grep of ml/inc). Names are GUESSES (turret_p.h).
#include "turret_p.h"
#include <m_point.h>

// 0x445c2c (GUESS name): the distance to the object `o` (0 for none); the float constant of the code is the 0 returned
// GUESS 0.1: name and place of the 1999 helper unknown (an m_point.h inline, or a file static)
static inline float distBetween(const Point3F &a, const Point3F &b)
{
   Point3F d = a;
   return (d -= b).len();
}

float Turret::distanceTo(SimObject *o)
{
   if (o)
      return distBetween(((PosPeek *)o)->pos, ((PosPeek *)this)->pos);
   return 0.0f;
}

