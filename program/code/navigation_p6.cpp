// Reconstruction (retail 1.000, Starsiege-only; NOT recovered source), PART 6 of the Navigation file (retail 0x484464-0x4882f0; the whole draft is
// navigation.cpp, which holds the bounds evidence and the notes; names are GUESSES, see navigation.h). Retail range 0x486bb0-0x486c18.
#include <grdBlock.h>
#include <grdFile.h>
#include "navigation.h"
#include <string.h>
#include <m_base.h>
#include <console.h>
#include <math.h>

// 0x486bb0 (GUESS 0.4): mark the cells of a rectangle as blocked
void Navigation::blockRect(Point2F *a, Point2F *b)
{
   Point2I ca, cb;
   worldToCell(*a, &ca);
   worldToCell(*b, &cb);
   for (int y = ca.y; y <= cb.y; y++)
      for (int x = ca.x; x <= cb.x; x++)
         blocked.set(y * 0xc0 + x);
}
