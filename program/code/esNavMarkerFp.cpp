// Reconstruction (Starsiege-only; draft of the second 1999 file of retail 1.000 0x489a10-0x48b5a8: Footprints and Footprints::Image; the first file,
// ESNavMarker, is esNavMarker.cpp, 0x4882f0-0x489a10). All names are GUESSES (see esNavMarker_p.h).
// Bounds (evidence, navm 2026-11-22): 0x4899c0/0x4899e8 are the deleting destructors of TaggedClass<ESNavMarker>/<ESNavMarkerEvent> (the previous file's
// end block); 0x489a10 is the Footprints constructor (first user of the vtable 0x6c6e98) and has no helper copy before it. The file's own end:
// the template instances Vector<Point3F> (destructor 0x48b288, constructor 0x48b2b8, setSize 0x48b2d4) and Vector<Box3F> (0x48b370/0x48b3a0/0x48b3bc),
// the Image's deleting destructor (0x48b4b4, an inline virtual) and the type descriptors (0x48b458, 0x48b4d0); 0x48b5a8 starts SimCameraFly.
// The static constructor 0x48b23c fills the texture-coordinate table 0x6c6e58 ({0,0},{1,0},{1,1},{0,1}).
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esNavMarker_p.h"
#include <m_mul.h>
#include <m_dot.h>
#include <m_point.h>

float Footprints::fade = 0;                                    // 0x6c6e34
int Footprints::quad[8] = { 0, 0, 1, 1, 2, 2, 3, 3 };          // 0x6c6e38
Point2F Footprints::texCoords[4] = { Point2F(0, 0), Point2F(1, 0), Point2F(1, 1), Point2F(0, 1) };   // 0x6c6e58 (static constructor 0x48b23c)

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

// 0x489c3c (GUESS 0.3, called from Herc::processEvent 0x49b460): the trail is in the root container while it holds quads.
// DIFF (stop rule): retail compares `first == -1` and `container != 0` with memory operands (cmp [mem],-1 / cmp [mem],0) in the first test but loads
// both (inc edx / test ecx) in the second; if/else, two ifs, isEmpty() and `!= 0`/`== 0` spellings all give the load form twice (71 B, 71%; retail 70 B).
void Footprints::updateContainer()
{
   if (first == -1 && getContainer())
      getContainer()->removeObject(this);
   else if (first != -1 && !getContainer())
      findObject(manager, 7, this)->addObject(this);
}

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

// 0x48ac3c (GUESS 0.3). DIFF (stop rule): 412 B like retail, 57-70% by variants; retail keeps g in eax, copies it to edx for the wrap test and walks the groups
// with a pointer register; setMin/setMax (Tribes Point3F) give the right compare shapes, the register allocation of the loops differs.
void Footprints::rebuildBounds()
{
   int g = first >> 3;
   int lg = last >> 3;
   Box3F box = boxes[g];
   int i = g + 1;
   if (lg < g)
   {
      for (; i < boxes.size(); i++)
      {
         box.fMin.setMin(boxes[i].fMin);
         box.fMax.setMax(boxes[i].fMax);
      }
      i = 0;
   }
   for (; i <= lg; i++)
   {
      box.fMin.setMin(boxes[i].fMin);
      box.fMax.setMax(boxes[i].fMax);
   }
   setBoundingBox(box);
}

// 0x48add8 (DIFF, stop rule: 1116 B against 1108, 92%; the differences are the order of the three context pointers, the spills of the ring count and
// the order of a few stores; see the variants in recon/program/tools_navm/): draws the live quads (a flat textured, alpha-faded polygon each) of the trail: the number drawn and the distance beyond which
// a quad is skipped shrink with the static `fade` (0x6c6e34, a detail setting, probably 0..1), the newest fifth fades in
void Footprints::render(TSRenderContext &rc)
{
   TS::Camera *cam = rc.getCamera();
   GFXSurface *srf = rc.getSurface();
   TS::PointArray *pa = rc.getPointArray();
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
   float pix = cam->projectRadius(radius, 1.0f);
   float lim = pix / ((1.0f - fade) * 6.0f + 2.0f * fade);
   lim = lim * lim;
   int size = corner0.size();
   int n = count();
   int maxN = (int)(fade * 100.0f);
   int start = first;
   if (maxN < n)
   {
      int skip = n - maxN;
      n = maxN;
      start += skip;
      if (start > size)
         start -= size;
   }
   int fadeN = (int)((float)maxN * 0.2f);
   int solid = maxN - fadeN;
   int fadeFrom = n - solid;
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
            int next = (start & ~7) + 7;
            if (next >= size)
               next = size - 1;
            i += next - start;
            start = next;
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

// 0x489c84 (3,684 B, NOT WRITTEN; called from ESPluginInstance 0x4a0a0c; GUESS name addQuad 0.3): appends one quad to the ring: (this, Point3F *pos, Point3F *dir,
// CollisionSurface *surf) with the ground surface's normal at +0x10. Outline from the code: limit = (int)(fade*100) (0 = nothing); the ring needs
// limit+8 slots: when corner0.size() is smaller, all four corner vectors and the box vector ((limit+8-1)/8+1) are grown with setSize and, when the ring
// is wrapped (last < first), the wrapped part is moved to the end of the new arrays through four temporary vectors (memcpy at 0x6a66a4); then
// right = normalise(dir x normal) * halfB(0xa4), fwd = normal * scaleA(0xa8), pos += dir * 0.05, the four corners are pos +- right +- fwd, the ring end
// advances (first is set to the new slot when the ring was empty) and the group box (one per eight quads) is started (slot & 7 == 0) or enlarged by
// the quad plus a margin of scaleA*2 and the container's box is rebuilt (rebuildBounds / setBoundingBox). Not transcribed: the growth code alone is ~1 KB.

// 0x48b230
void Footprints::Image::render(TSRenderContext &rc)
{
   owner->render(rc);
}
