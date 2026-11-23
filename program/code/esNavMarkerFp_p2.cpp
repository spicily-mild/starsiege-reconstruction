// Reconstruction (partial file p2 of esNavMarkerFp.cpp, retail 1.000 from 0x48aae8): Footprints processQuery and dropFirst.
// See esNavMarkerFp.cpp for the file bounds and evidence, esNavMarker_p.h for the layout. Names are GUESSES.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esNavMarker_p.h"
#include <m_mul.h>
#include <m_dot.h>
#include <m_point.h>

// 0x48aae8 (slot 9)
bool Footprints::processQuery(SimQuery *query)
{
   if (query->type == SimRenderQueryImageType)
   {
      SimRenderQueryImage *q = static_cast<SimRenderQueryImage *>(query);
      q->count = 1;
      q->image[0] = image;
      SimContainer *c = getContainer();
      if (c)
      {
         const Box3F &bb = getBoundingBox();
         Point3F center = bb.fMin + bb.fMax;
         center *= 0.5f;
         image->hazeValue = c->getHazeValue(*q->renderContext, center);
      }
      image->sortValue = 0;
      image->itype = SimRenderImage::Translucent;
      return true;
   }
   else
   {
      return Parent::processQuery(query);
   }
}

// 0x48abc0 (GUESS 0.3)
void Footprints::dropFirst(int n)
{
   if (n == count())
   {
      first = last = -1;
      return;
   }
   int old = first;
   first += n;
   if (first >= corner0.size())
      first -= corner0.size();
   if ((first & ~7) != (old & ~7))
      rebuildBounds();
}
