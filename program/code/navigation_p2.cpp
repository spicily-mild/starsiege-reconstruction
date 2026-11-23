// Reconstruction (retail 1.000, Starsiege-only; NOT recovered source), PART 2 of the Navigation file (retail 0x484464-0x4882f0; the whole draft is
// navigation.cpp, which holds the bounds evidence and the notes; names are GUESSES, see navigation.h). Retail range 0x4852b8-0x48536c.
#include <grdBlock.h>
#include <grdFile.h>
#include "navigation.h"
#include <string.h>
#include <m_base.h>
#include <console.h>
#include <math.h>

// 0x4852b8 (GUESS 0.4): squared distance of a cell from the straight line start-goal (lineA, lineB, lineC); *best keeps the smallest, *worst the largest
float Navigation::lineDistance(float *best, float *worst, Point2I *cell)
{
   Point2F p((float)cell->x, (float)cell->y);
   float d = lineA * p.x + lineB * p.y + lineC;
   Point2F f(p.x - d * lineA, p.y - d * lineB);
   float r = (p.x - f.x) * (p.x - f.x) + (p.y - f.y) * (p.y - f.y);
   if (r > *worst)
      *worst = r;
   else if (r < *best)
      *best = r;
   return r;
}
