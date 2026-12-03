// Reconstruction (partial file x2 of esNavMarkerFp.cpp, retail 1.000 0x48add8): Footprints::render and Footprints::Image::render (the inline forwarder).
// See esNavMarkerFp.cpp for the file bounds and esNavMarker_p.h for the layout (the statics fade, quad, texCoords are declared there). Names are GUESSES.
// Compiler notes: the cam/pa/srf context pointers are loaded in that order; projectRadius(1.0f, radius) pushes the constant first (the header names the
// parameters dist, radius); the lim divisor is its own float temp; count() is spelled out with the cached ring size; the skipped-group jump advances `start`
// in place and adds start - old to i; fadeFrom = n - (maxN - fadeN) has no temp for the solid count.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esNavMarker_p.h"
#include <m_mul.h>
#include <m_dot.h>
#include <m_point.h>


// 0x48add8 (DIFF, stop rule: 1116 B against 1108, 92%; the differences are the order of the three context pointers, the spills of the ring count and
// the order of a few stores; see the variants in recon/program/tools_navm/): draws the live quads (a flat textured, alpha-faded polygon each) of the trail: the number drawn and the distance beyond which
// a quad is skipped shrink with the static `fade` (0x6c6e34, a detail setting, probably 0..1), the newest fifth fades in
void Footprints::render(TSRenderContext &rc)
{
   TS::Camera *cam = rc.getCamera();
   TS::PointArray *pa = rc.getPointArray();
   GFXSurface *srf = rc.getSurface();
   pa->useTextures(true);
   pa->useTextures(texCoords);
   pa->useIntensities(false);
   pa->useBackFaceTest(true);
   srf->setFillMode((GFXFillMode)1);
   srf->setHazeSource((GFXHazeSource)8);
   srf->setShadeSource((GFXShadeSource)1);
   srf->setTexturePerspective(false);
   srf->setTransparency(false);
   srf->setAlphaSource((GFXAlphaSource)3);
   srf->setTextureMap(hTexture);
   int vis = -1;
   Point3F camPos = cam->getTCW().p;
   float pix = cam->projectRadius(1.0f, radius);
   float den = (1.0f - fade) * 6.0f + 2.0f * fade;
   float lim = pix / den;
   lim = lim * lim;
   int size = corner0.size();
   int n = first <= last ? last - first + 1 : last - first + size + 1;
   int maxN = (int)(fade * 100.0f);
   int start = first;
   if (maxN < n)
   {
      start += n - maxN;
      n = maxN;
      if (start > size)
         start -= size;
   }
   int fadeN = (int)((float)maxN * 0.2f);
   int fadeFrom = n - (maxN - fadeN);
   float slope = 1.0f / (float)fadeN;
   float alpha0 = 1.0f - (float)fadeFrom * slope;
   if (alpha0 < 0.0f)
      alpha0 = 0;
   srf->setZTest(2);
   for (int i = 0; i < n; i++, start++)
   {
      if (start == size)
         start = 0;
      if (i == 0 || (start & 7) == 0)
      {
         vis = cam->testVisibility(boxes[start >> 3], -1.0f);
         if (vis == 0x80)
         {
            int old = start;
            start = (start & ~7) + 7;
            if (start >= size)
               start = size - 1;
            i += start - old;
            continue;
         }
      }
      Point3F d = corner0[start] - camPos;
      if (m_dot(d, d) > lim)
         continue;
      cam->pushVisibility(vis);
      pa->setVisibility(vis);
      pa->reset();
      pa->addPoints(1, &corner0[start]);
      pa->addPoints(1, &corner1[start]);
      pa->addPoints(1, &corner2[start]);
      pa->addPoints(1, &corner3[start]);
      if (i <= fadeFrom)
         srf->setConstantAlpha((float)i * slope + alpha0);
      pa->drawPoly(4, (const TS::VertexIndexPair *)quad, 0);
      cam->popVisibility();
   }
   srf->setZTest(1);
   srf->setAlphaSource((GFXAlphaSource)0);
   srf->setConstantAlpha(1.0f);
}

// 0x48b230
void Footprints::Image::render(TSRenderContext &rc)
{
   owner->render(rc);
}
