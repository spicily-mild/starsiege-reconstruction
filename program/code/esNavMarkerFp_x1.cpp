// Reconstruction (partial file x1 of esNavMarkerFp.cpp, retail 1.000 0x48ac3c): Footprints::rebuildBounds (guess name 0.3).
// See esNavMarkerFp.cpp for the file bounds, esNavMarker_p.h for the layout. Names are GUESSES.
// Compiler note: a `const Box3F &b = boxes[i]` reference temp gives retail's edx pointer/lea form; the group index is carried as `if (lg < g++)` with the loops
// restarting from g (the wrapped ring walks g+1..size-1, then 0..lg).
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esNavMarker_p.h"
#include <m_mul.h>
#include <m_dot.h>
#include <m_point.h>

// 0x48ac3c (GUESS 0.3). DIFF (stop rule): 412 B like retail, 57-70% by variants; retail keeps g in eax, copies it to edx for the wrap test and walks the groups
// with a pointer register; setMin/setMax (Tribes Point3F) give the right compare shapes, the register allocation of the loops differs.
void Footprints::rebuildBounds()
{
   int g = first >> 3;
   int lg = last >> 3;
   Box3F box = boxes[g];
   int i;
   if (lg < g++)
   {
      for (i = g; i < boxes.size(); i++)
      {
         const Box3F &b = boxes[i];
         box.fMin.setMin(b.fMin);
         box.fMax.setMax(b.fMax);
      }
      g = 0;
   }
   for (i = g; i <= lg; i++)
   {
      const Box3F &b = boxes[i];
      box.fMin.setMin(b.fMin);
      box.fMax.setMax(b.fMax);
   }
   setBoundingBox(box);
}
