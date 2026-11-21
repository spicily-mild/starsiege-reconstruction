// Reconstruction (partial file of the StaticShape head, Starsiege-only; retail 1.000 0x450408-0x4504cc: onDeleteNotify, setupImage). A contiguous run of the
// exact functions of staticShape_p1.cpp (read that file for the file bounds and the evidence; all names are GUESSES, see staticShape_p.h). No literals, no data.
#include "staticShape_p.h"

// 0x450408 (vtable slot 18): forget the explosion object that was deleted
void StaticShape::onDeleteNotify(SimObject *obj)
{
   if (obj == explObj[0])
      explObj[0] = 0;
   else if (obj == explObj[1])
      explObj[1] = 0;
   else if (obj == explObj[2])
      explObj[2] = 0;
   SimTSShape::onDeleteNotify(obj);
}

// 0x450448 (GUESS name 0.2): points the render image at the live or the destroyed shape and copies the transform
void StaticShape::setupImage()
{
   image.owner = this;
   bool dead = (getShapeFlags() & SFIsDestroyed) != 0;
   if (!dead)
   {
      image.shape = shapeInst;
      if (translucent == 1)
         image.itype = SimRenderImage::Translucent;
      else
         image.itype = SimRenderImage::Normal;
   }
   else
      image.shape = hulkInst;
   if (image.shape)
      image.transform = getTransform();
   image.resetShadow();
}
