// Reconstruction (partial file p1b of esNavMarker.cpp, retail 1.000 from 0x48861c): ESNavMarker shapeOn (0x4885a8, the thread step, stays out: vehicle_m5d calls it as sub_4885a8).
// See esNavMarker.cpp for the file bounds, the evidence and esNavMarker_p.h for the layout. Names are GUESSES.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esNavMarker_p.h"
#include <string.h>
#include <m_mul.h>
#include <m_dot.h>

// 0x48861c (slot 52): the marker's shape is translucent, with one running thread
void ESNavMarker::shapeOn()
{
   SimMarker::shapeOn();
   TS::Material *mat = const_cast<TS::Material *>(&inst->getMaterialList().getMaterial(0));
   mat->fParams.fFlags |= TS::Material::TextureTransparent;
   GFXBitmap *bmp = const_cast<GFXBitmap *>(mat->getTextureMap());
   bmp->attribute |= BMA_TRANSPARENT;
   mat->resolveRender();
   inst->CreateThread();
   inst->getThread(0)->setTimeScale(-1.0f);
   image.itype = SimRenderImage::Translucent;
}

inline float navRatio(float limit, float d)
{
   if (limit < d)
      return limit / d;
   return 1.0f;
}
