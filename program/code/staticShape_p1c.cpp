// Reconstruction (partial file of the StaticShape head, Starsiege-only; retail 1.000 0x450fbc-0x451244: unloadingResources, loadedResources, setupHulk (183rd)). Exact functions of staticShape_p1.cpp (see there; names are GUESSES, see staticShape_p.h). No literals.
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

// (inline in retail, GUESS 0.2) two floats are about equal
static inline bool ssNear(float a, float b)
{
   float d = a - b;
   return d * d < 1e-12f;
}

// 0x451100 (GUESS name 0.3): builds the part instance of the destroyed shape from the live shape's details "hulk0", "hulk1", ...
void StaticShape::setupHulk(ResourceManager *rm)
{
   if (shapeInst)
   {
      int n = 0;
      const Vector<TS::Shape::Detail> &dv = shapeInst->getShape().fDetails;
      const TS::Shape::Detail *d = &dv[0];
      for (const float *sz = &d->fSize; n < dv.size() && !ssNear(*sz, 0.0f); sz += 2)
         n++;
      TS::PartInstance *part = new TS::PartInstance(shapeInst, *rm);
      TS::ShapeInstance::NodeInstance *node = 0;
      char *nm = "hulk*";                 // retail 0x6ba3cc "hulk*" (the code writes the digit over the star)
      for (int i = 0; i < n; i++)
      {
         nm[4] = (char)('0' + i);
         int detail = shapeInst->getShape().findDetail(nm);
         if (detail < 0 && i == 0)
         {
            delete part;
            return;
         }
         if (detail >= 0)
         {
            node = shapeInst->getDetail(detail);
            shapeInst->animateDetail(detail);
         }
         part->addDetail(shapeInst, node, *rm);
      }
      part->setBox();
      hulkInst = part;
   }
}
