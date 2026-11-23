// Reconstruction (retail 1.000, Starsiege-only; NOT recovered source), PART 1 of the Navigation file (retail 0x484464-0x4882f0; the whole draft is
// navigation.cpp, which holds the bounds evidence and the notes; names are GUESSES, see navigation.h). Retail range 0x484624-0x48473c.
#include <grdBlock.h>
#include <grdFile.h>
#include "navigation.h"
#include <string.h>
#include <m_base.h>
#include <console.h>
#include <math.h>

// 0x484624 (GUESS 0.5): take the best entry
bool NavOpenList::pop(int *out)
{
   if (count == 0)
      return false;
   if (nodeCount == 0x3fff)
      return false;
   *out = heap[1];
   heap[1] = heap[count--];
   sift(1);
   return true;
}

// 0x484658 (GUESS 0.4): distance of two cells in 256-unit steps: diagonal steps cost 362 (256 * sqrt 2), straight ones 256
float cellDistance(Point2I *a, Point2I *b)
{
   int dx = a->x - b->x;
   int ax = dx > 0 ? dx : -dx;
   int dy = a->y - b->y;
   int ay = dy > 0 ? dy : -dy;
   int mn = ax < ay ? ax : ay;
   int mx = ax > ay ? ax : ay;
   return (float)mn * 362.0f + (float)(mx - mn) * 256.0f;
}

// 0x4846c0 (GUESS 0.4): distance of two positions; the kind 99 (the random points) counts half
float pointDistance(Point2F *a, Point2F *b, int kind)
{
   if (kind == 99)
      return dist2(*a, *b) * 0.5f;
   return dist2(*a, *b);
}
