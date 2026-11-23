// Reconstruction (partial file p1 of esNavMarkerFp.cpp, retail 1.000 from 0x489a10): Footprints constructor, destructor and onAdd (the constructor/destructor emit the class vtable).
// See esNavMarkerFp.cpp for the file bounds and evidence, esNavMarker_p.h for the layout. Names are GUESSES.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esNavMarker_p.h"
#include <m_mul.h>
#include <m_dot.h>
#include <m_point.h>

// 0x489a10
Footprints::Footprints(int _tag, float a, float b)
{
   tag = _tag;
   halfB = 0.5f * a;
   scaleA = 0.4f * b;
   hTexture = 0;
   image = 0;
   first = last = -1;
   radius = m_sqrt(b * b + a * a);
   type = 0x40000000;
}

// 0x489b08 (slot 7)
Footprints::~Footprints()
{
   if (image)
      delete image;
}

// 0x489bc0 (slot 13)
bool Footprints::onAdd()
{
   hTexture = SimResource::loadByTag(manager, tag, true);
   image = new Image(this);
   return Parent::onAdd();
}
