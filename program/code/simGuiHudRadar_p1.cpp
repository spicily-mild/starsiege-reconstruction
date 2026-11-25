// Reconstruction (partial file of the HudMtrRadar file, retail 1.000 0x514d70-0x515694). Cut from recon/program/code/simGuiHudRadar.cpp (the work draft with the evidence).
// Reconstruction (retail 1.000, Starsiege-only; the HudMtrRadar file, 0x5148cc-0x519350; work draft with the evidence). Names are GUESSES
// (confidence 0.2-0.3), see include/simGuiHudRadar.h. Class run `radar` of 2026-11-25.
// Bounds (evidence): the file starts with the HudMtrRadar constructor 0x5148cc (vtable 0x6de170, RTTI 772 B) and ends with the static
// constructor 0x5190ec of the constants array (RadarConsts consts[2] at 0x722cdc; element constructor 0x519114, Seg40 constructor 0x5191ec,
// Tri constructor 0x519210), the Resource constructor 0x51910c, the nine Responder thunks 0x519214-0x51924c / 0x519254 and the 252-byte block of
// inline functions 0x51925c-0x51934f (the same bytes as the block 0x5147d0 of the previous file); Shields (0x519350) is the next file.
// Data: 0x6de128 four statics (bool, float, float, int), ".dtb .dtf .sae" (C38 light headers), "%0.0f%%" "%s %0.0fm" "%0.0fKph", the RTTI/vtable.
#include "grdBlock.h"          // for their literals only (C38): retail _DATA after the statics: ".dtb" ".dtf" ".sae"
#include "grdFile.h"
#include "simAction.h"
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHudRadar.h"
#include "simTagDictionary.h"
#include "inspect.h"
#include "simResource.h"
#include <math.h>
#include <string.h>
#include <stdio.h>

extern "C" Int32 __cdecl m_sqrt_(const Int32);     // m_base.h (retail 0x64f3b8, recon/ml/code/m_sqrt.asm)

namespace SimGui
{

// @@DEFS-BEGIN
bool constsMade = false;              // 0x6de128 (GUESS 0.3: set by makeTables, cleared by the inspector read)
float wedgeB = 0;                     // 0x6de12c (the cache key of makeWedge)
float wedgeA = 1.2321432e+09f;        // 0x6de130 (an impossible first value)
int wedgeMode = 0;                    // 0x6de134
// @@DEFS-END

extern bool teamPlay;                 // 0x6b76b8 (PlayerManager.cpp; the same name as guiScoreList.h)
void drawTicks(GFXSurface *sfc, const RadarBlip *b, int mode, RectI box, float t);   // 0x518650 (defined below)

// 0x514d70 (GUESS 0.2: projects a point of the radar plane to screen coordinates of the HUD size mode `mode`)
Point2I HudMtrRadar::toScreen(int mode, Point2F pt)
{
   float ys = pt.y * 0.707106781;
   Point3F p(pt.x, ys, ys + radarConsts[mode].v00);
   if (p.z < 0.1f)
      p.z = 0.1f;
   Point2I r;
   r.x = (int)(p.x / p.z * radarConsts[mode].v00);
   r.y = (int)(p.y / p.z * radarConsts[mode].v00);
   r.x += radarConsts[mode].width >> 1;
   r.y = bmps[mode]->getBitmap(0)->height - r.y + radarConsts[mode].yAdjust;
   return r;
}

// 0x514ebc (GUESS 0.2: the blink animation of the radar frame, one step per state 0-6; states 4-6 end by clearing mtrInt204 at 5)
void HudMtrRadar::drawCentre(GFXSurface *sfc, Point2I at)
{
   GFXBitmap *bmp = bmps[hudMode]->getBitmap(0);
   switch ((unsigned)mtrInt208)
   {
      case 0:
      case 1:
      {
         Point2I p((bmp->width >> 1) + at.x, (bmp->height >> 1) + at.y);
         sfc->drawPoint2d(&p, 0xf5);
         break;
      }
      case 2:
      case 3:
      {
         Point2I a(at.x + 0x14, (bmp->height >> 1) + at.y);
         Point2I b(bmp->width + at.x - 0x14, a.y);
         sfc->drawLine2d(&a, &b, 0xf5);
         break;
      }
      case 4:
      case 5:
      {
         Point2I a(at.x + 10, at.y + 0x14);
         Point2I stretch(bmp->width - 0x14, bmp->height - 0x28);
         sfc->drawBitmap2d(bmp, &a, &stretch, GFX_FLIP_NONE);
      }
      case 6:
         if (mtrInt208 == 5)
            mtrInt204 = 0;
         break;
   }
}

// 0x514fe4 (GUESS 0.2: the same animation, drawn from the bitmap array of the set `hudMode` named by mtrInt204 (+0x1cc is the first index))
void HudMtrRadar::drawEdge(GFXSurface *sfc, Point2I at)
{
   GFXBitmap *bmp = bmps[hudMode]->getBitmap(0);
   switch ((unsigned)mtrInt208)
   {
      case 0:
      case 1:
      {
         Point2I a(at.x + 10, at.y + 0x14);
         Point2I stretch(bmp->width - 0x14, bmp->height - 0x28);
         sfc->drawBitmap2d(bmp, &a, &stretch, GFX_FLIP_NONE);
         break;
      }
      case 2:
      case 3:
      {
         Point2I a(at.x + 0x14, (bmp->height >> 1) + at.y);
         Point2I b(bmp->width + at.x - 0x14, a.y);
         sfc->drawLine2d(&a, &b, 0xf5);
         break;
      }
      case 4:
      case 5:
      {
         Point2I p((bmp->width >> 1) + at.x, (bmp->height >> 1) + at.y);
         sfc->drawPoint2d(&p, 0xf5);
         break;
      }
      case 6:
         mtrInt204 = 0;
         setVisible(false);
         break;
   }
}

// 0x515114 (GUESS 0.2: builds the five tables once)
void HudMtrRadar::makeTables()
{
   if (!constsMade)
   {
      constsMade = true;
      makeSweep();
      makeRing();
      makeArc();
      makeBars();
      makeGauge();
   }
}

// 0x51514c (GUESS 0.2: three points rotated by `ang`, as screen coordinates of the size mode `mode`)
void HudMtrRadar::makeTri(RadarTri *out, const Point2F *p1, const Point2F *pb, const Point2F *pc, float ang, int mode)
{
   Point2F q1, qb, qc;
   Point2I a, b, d;
   float c = cos(ang);
   float s = sin(ang);
   q1.set(p1->x * c + p1->y * s, -p1->x * s + p1->y * c);
   qb.set(pb->x * c + pb->y * s, -pb->x * s + pb->y * c);
   qc.set(pc->x * c + pc->y * s, -pc->x * s + pc->y * c);
   int half = radarConsts[mode].width >> 1;
   q1.y = (float)half + q1.y;
   qb.y = (float)half + qb.y;
   qc.y = (float)half + qc.y;
   a = toScreen(mode, q1);
   b = toScreen(mode, qb);
   d = toScreen(mode, qc);
   out->p[0].set((float)a.x, (float)a.y);
   out->p[1].set((float)b.x, (float)b.y);
   out->p[2].set((float)d.x, (float)d.y);
}

// 0x51534c (GUESS 0.2)
void HudMtrRadar::makeSegTri(int seg, int tri, float c, float s, Point2F p3, Point2F p2, Point2F p1, int mode)
{
   Point2F q3, q2, q1;
   Point2I a, b, d;
   q3.set(p3.x * c + p3.y * s, -p3.x * s + p3.y * c);
   q2.set(p2.x * c + p2.y * s, -p2.x * s + p2.y * c);
   q1.set(p1.x * c + p1.y * s, -p1.x * s + p1.y * c);
   int half = radarConsts[mode].width >> 1;
   q3.y = (float)half + q3.y;
   q2.y = (float)half + q2.y;
   q1.y = (float)half + q1.y;
   a = toScreen(mode, q3);
   b = toScreen(mode, q2);
   d = toScreen(mode, q1);
   radarConsts[mode].sweep[seg].tri[tri].p[0].set((float)a.x, (float)a.y);
   radarConsts[mode].sweep[seg].tri[tri].p[1].set((float)b.x, (float)b.y);
   radarConsts[mode].sweep[seg].tri[tri].p[2].set((float)d.x, (float)d.y);
}

// 0x515578 (GUESS 0.2)
void HudMtrRadar::makeSegLine(int seg, int mode, float c, float s, Point2F pB, Point2F pA)
{
   Point2F qB, qA;
   qB.set(pB.x * c + pB.y * s, -pB.x * s + pB.y * c);
   qA.set(pA.x * c + pA.y * s, -pA.x * s + pA.y * c);
   int half = radarConsts[mode].width >> 1;
   qB.y = (float)half + qB.y;
   qA.y = (float)half + qA.y;
   radarConsts[mode].sweep[seg].lineA = toScreen(mode, qB);
   radarConsts[mode].sweep[seg].lineB = toScreen(mode, qA);
}

}; // namespace SimGui
