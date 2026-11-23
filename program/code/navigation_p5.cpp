// Reconstruction (retail 1.000, Starsiege-only; NOT recovered source), PART 5 of the Navigation file (retail 0x484464-0x4882f0; the whole draft is
// navigation.cpp, which holds the bounds evidence and the notes; names are GUESSES, see navigation.h). Retail range 0x4866d4-0x486818.
#include <grdBlock.h>
#include <grdFile.h>
#include "navigation.h"
#include <string.h>
#include <m_base.h>
#include <console.h>
#include <math.h>

// 0x4866d4 (GUESS 0.4)
void Navigation::unlinkCell(int node, Point2I *cell)
{
   NavCell *nc = &cells[wrap64(cell->y) * 0x40 + wrap64(cell->x)];
   if (nc->links)
   {
      VectorPtr<NavLink *> *l = nc->links;
      NavLink **it = l->begin();
      while (it < l->end())
      {
         if ((*it)->node == node)
            l->erase(it);
         else
            it++;
      }
   }
}

// 0x486788 (GUESS 0.4)
void Navigation::unlinkEdge(int node, int other)
{
   SpecialPoint *sp = &points[other];
   NavEdge **it = sp->edges.begin();
   while (it < sp->edges.end())
   {
      if (node == (*it)->a || node == (*it)->b)
         sp->edges.erase(it);
      else
         it++;
   }
}
