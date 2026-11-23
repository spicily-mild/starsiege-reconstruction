// Reconstruction (partial file of the StaticShape head, Starsiege-only; retail 1.000 0x450fbc-0x451100: unloadingResources, loadedResources). Exact functions of staticShape_p1.cpp (see there; names are GUESSES, see staticShape_p.h). No literals.
#include "staticShape_p.h"
#include <string.h>
#include <stdarg.h>
#include <tString.h>

// 0x450fbc (slot 61): the shape resources are going away
void StaticShape::unloadingResources()
{
   image.shape = 0;
   collImage.shapeInst = 0;
   if (shapeInst)
   {
      for (int i = 0; i < getMaxAnimations(); i++)
      {
         if (anim[i].thread)
         {
            shapeInst->DestroyThread(anim[i].thread);
            anim[i].thread = 0;
         }
         anim[i].startTime = -1.0f;
      }
   }
   delete shapeInst;
   delete hulkInst;
   shapeInst = 0;
   hulkInst = 0;
}

// (inline in retail, GUESS 0.2) the resource manager held by the sim object with id 2
static inline ResourceManager *ssResMan(SimManager *m)
{
   ResHolder *rh = (ResHolder *)m->findObject(2);
   return rh ? rh->rm : 0;
}

// 0x45104c (slot 62): the shape resources were (re)loaded
void StaticShape::loadedResources()
{
   ResourceManager *rm = ssResMan(manager);
   if (bool(m_resShape) == true)
      shapeInst = new ESShapeInstance(m_resShape, *rm);
   if (bool(m_resHulk) != true && hasHulk)
      setupHulk(rm);
   setupImage();
   initCollision();
}
