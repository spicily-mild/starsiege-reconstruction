// Reconstruction (partial file p17 of esBeamRenderImage.cpp, retail 1.000 0x4909f8-0x491394: ESBeamRenderImage::render, 2460 B). Pass 6 (beam6, 2026-11-28).
// File bounds: see esBeamRenderImage.cpp. Names GUESSES (0.2). What the code shows: the beam segment is a quad of four points: the two ends (prev, next) each
// +/- a half-width vector lerped from v34 (weight 1 - f) to v40 (weight f), f = f4c / f50; they are added with the inline PointArray::addPoint and drawn as two
// triangles (index lists 0x6c7538 {3,2,1} and 0x6c7550 {1,0,3}); textured (the material's bitmap, texture coordinates 0x6c7568) when b70, else a flat fill colour.
// sources.py (2026-11-28): Footprints::render (esNavMarkerFp.cpp) and Snowfall::Image::render are the same pattern (surface calls through the function table at
// surface+4: slot 0x48 setShadeSource, 0x4c setHazeSource, 0x50 setAlphaSource, 0x58 setFillColor(index, palette), 0x68 setConstantShade(float), 0x70 setConstantAlpha,
// 0x74 setTransparency, 0x78 setTextureMap, 0x7c setFillMode, 0x80 setTexturePerspective).
#define ESBEAM_CTOR_PART
#define ESBEAM_RENDER_PART
#include <g_surfac.h>
#include <g_bitmap.h>
#include <ts.h>
#include "esBeamRenderImage_p.h"

static TS::VertexIndexPair beamTri1[3] = { { 3, 3 }, { 2, 2 }, { 1, 1 } };   // 0x6c7538
static TS::VertexIndexPair beamTri2[3] = { { 1, 1 }, { 0, 0 }, { 3, 3 } };   // 0x6c7550
// 0x6c7568: retail's file image holds 32 zero bytes here; the static initialiser 0x494040 (p14) writes the texture coordinates (0,0) (0,1) (1,1) (1,0) (as p14's
// Point3F beamZero / Point4F beamOne / int beamWord, which are the same 8 words). Defined here as zero-initialised floats so that this object's _DATA is retail's
// 80 bytes (0x6c7538-0x6c7588) and the reference from render resolves inside the object; p14 refers to the same words. Read through a Point2F cast (GUESS 0.3 for the type).
struct BeamTexTable { float v[8]; };
BeamTexTable beamTexTable = { { 0, 0, 0, 0, 0, 0, 0, 0 } };

void ESBeamRenderImage::render(TSRenderContext &rc)
{
   Point3F b, d, c, a;
   a = v40;
   a *= f4c;
   b = v34;
   b *= 1.0f - f4c;
   b += a;
   a = b;
   b *= -1.0f;
   b += prev;
   a += prev;
   c = v40;
   c *= f50;
   d = v34;
   d *= 1.0f - f50;
   d += c;
   c = d;
   d *= -1.0f;
   d += next;
   c += next;
   TS::PointArray *pa = rc.getPointArray();
   GFXSurface *srf = rc.getSurface();
   pa->reset();
   pa->addPoint(b);
   pa->addPoint(d);
   pa->addPoint(c);
   pa->addPoint(a);
   int matType = mat.fParams.fFlags & TS::Material::MatFlags;
   int texType = mat.fParams.fFlags & TS::Material::TextureFlags;
   if (b70)
   {
      if (texType & TS::Material::TextureTransparent)
         srf->setTransparency(1);
      else
         srf->setTransparency(0);
      if (texType & TS::Material::TextureTranslucent)
         srf->setAlphaSource((GFXAlphaSource)3);
      else
         srf->setAlphaSource((GFXAlphaSource)0);
      pa->useTextures((const Point2F *)&beamTexTable);
      pa->useTextures(true);
      srf->setTexturePerspective(true);
      srf->setTextureMap(mat.getTextureMap());
      srf->setFillMode((GFXFillMode)1);
   }
   else
   {
      pa->useTextures(false);
      srf->setFillMode((GFXFillMode)0);
      if (bc4)
      {
         srf->setAlphaSource((GFXAlphaSource)1);
         srf->setConstantAlpha(fc0);
      }
      else
         srf->setAlphaSource((GFXAlphaSource)0);
      srf->setFillColor(fill6c, 0xFFFFFFFF);
      srf->setTransparency(0);
   }
   pa->useBackFaceTest(false);
   if (texType & TS::Material::TextureTranslucent)
      srf->setShadeSource((GFXShadeSource)1);
   else
   {
      srf->setShadeSource((GFXShadeSource)2);
      srf->setConstantShade(1.0f);
   }
   pa->useIntensities(false);
   pa->drawPoly(3, beamTri1, 0);
   pa->drawPoly(3, beamTri2, 0);
   bc5 = bc4;
   srf->setAlphaSource((GFXAlphaSource)0);
}
