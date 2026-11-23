// Reconstruction (retail 1.000, Starsiege-only; NOT recovered source), PART 4 of the Navigation file (retail 0x484464-0x4882f0; the whole draft is
// navigation.cpp, which holds the bounds evidence and the notes; names are GUESSES, see navigation.h). Retail range 0x485fe8-0x486210.
#include <grdBlock.h>
#include <grdFile.h>
#include "navigation.h"
#include <string.h>
#include <m_base.h>
#include <console.h>
#include <math.h>

// 0x485fe8 (GUESS 0.4): an edge between two nodes
void Navigation::addEdge(int a, int b)
{
   SpecialPoint *pa = &points[a];
   SpecialPoint *pb = &points[b];
   NavEdge *e = new NavEdge;
   float len = dist2(pa->pos, pb->pos);
   e->length = len;
   if (len > 0.00001f)
      e->slope = NAVABS(pa->height - pb->height) / e->length;
   else
      e->slope = 0.0f;
   e->a = a;
   e->b = b;
   pa->edges.push_back(e);
   pb->edges.push_back(e);
}

// 0x486114 (GUESS 0.4): the node linked to this cell that is nearest to p (squared distance, only below *bestD)
void Navigation::nearest(Point2F *p, Point2I *cell, float *bestD, int *bestNode)
{
   NavCell *nc = &cells[wrap64(cell->y) * 0x40 + wrap64(cell->x)];
   if (nc->links)
   {
      int idx = (cell->y >> 6) * 3 + (cell->x >> 6);
      VectorPtr<NavLink *> *l = nc->links;
      for (int i = 0; i < l->size(); i++)
      {
         if ((*l)[i]->cell == idx)
         {
            int id = (*l)[i]->node;
            Point2F *q = &points[id].pos;
            float d = (p->x - q->x) * (p->x - q->x) + (p->y - q->y) * (p->y - q->y);
            if (d < *bestD)
            {
               *bestD = d;
               *bestNode = id;
            }
         }
      }
   }
}
