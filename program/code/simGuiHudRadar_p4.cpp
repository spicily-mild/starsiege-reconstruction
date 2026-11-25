// Reconstruction (partial file of the HudMtrRadar file, retail 1.000 0x516b84-0x517170). Cut from recon/program/code/simGuiHudRadar.cpp (the work draft with the evidence).
// Reconstruction (retail 1.000, Starsiege-only; the HudMtrRadar file, 0x5148cc-0x519350; work draft with the evidence). Names are GUESSES
// (confidence 0.2-0.3), see include/simGuiHudRadar.h. Class run `radar` of 2026-11-25.
// Bounds (evidence): the file starts with the HudMtrRadar constructor 0x5148cc (vtable 0x6de170, RTTI 772 B) and ends with the static
// constructor 0x5190ec of the constants array (RadarConsts consts[2] at 0x722cdc; element constructor 0x519114, Seg40 constructor 0x5191ec,
// Tri constructor 0x519210), the Resource constructor 0x51910c, the nine Responder thunks 0x519214-0x51924c / 0x519254 and the 252-byte block of
// inline functions 0x51925c-0x51934f (the same bytes as the block 0x5147d0 of the previous file); Shields (0x519350) is the next file.
// Data: 0x6de128 four statics (bool, float, float, int), ".dtb .dtf .sae" (C38 light headers), "%0.0f%%" "%s %0.0fm" "%0.0fKph", the RTTI/vtable.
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

extern bool constsMade;
extern float wedgeB;
extern float wedgeA;
extern int wedgeMode;

extern bool teamPlay;                 // 0x6b76b8 (PlayerManager.cpp; the same name as guiScoreList.h)
void drawTicks(GFXSurface *sfc, const RadarBlip *b, int mode, RectI box, float t);   // 0x518650 (defined below)

// 0x516b84 (GUESS 0.2: a triangle of the 3-degree table `arcTri` for the angle ang, in the colour col)
void HudMtrRadar::drawBars(GFXSurface *sfc, int col, Point2I off, float ang)
{
   float deg = ang * 57.29577951308232;
   while (deg > 360.0f)
      deg -= 360.0f;
   while (deg < 0.0f)
      deg += 360.0f;
   int three = 3;
   int idx = (int)(deg / three);
   if (idx >= 0x78)
      idx = 0;
   sfc->setFillColor(col, -1);
   Point3F v0, v1, v2;
   v0.set((float)off.x + radarConsts[hudMode].arcTri[idx].p[0].x, (float)off.y + radarConsts[hudMode].arcTri[idx].p[0].y, 1.0f);
   v1.set((float)off.x + radarConsts[hudMode].arcTri[idx].p[1].x, (float)off.y + radarConsts[hudMode].arcTri[idx].p[1].y, 1.0f);
   v2.set((float)off.x + radarConsts[hudMode].arcTri[idx].p[2].x, (float)off.y + radarConsts[hudMode].arcTri[idx].p[2].y, 1.0f);
   sfc->addVertex(&v0);
   sfc->addVertex(&v1);
   sfc->addVertex(&v2);
   sfc->emitPoly();
}

// 0x516d10 (GUESS 0.2: the same for the table `barTri`)
void HudMtrRadar::drawGauge(GFXSurface *sfc, int col, Point2I off, float ang)
{
   float deg = ang * 57.29577951308232;
   while (deg > 360.0f)
      deg -= 360.0f;
   while (deg < 0.0f)
      deg += 360.0f;
   int three = 3;
   int idx = (int)(deg / three);
   if (idx >= 0x78)
      idx = 0;
   sfc->setFillColor(col, -1);
   Point3F v0, v1, v2;
   v0.set((float)off.x + radarConsts[hudMode].barTri[idx].p[0].x, (float)off.y + radarConsts[hudMode].barTri[idx].p[0].y, 1.0f);
   v1.set((float)off.x + radarConsts[hudMode].barTri[idx].p[1].x, (float)off.y + radarConsts[hudMode].barTri[idx].p[1].y, 1.0f);
   v2.set((float)off.x + radarConsts[hudMode].barTri[idx].p[2].x, (float)off.y + radarConsts[hudMode].barTri[idx].p[2].y, 1.0f);
   sfc->addVertex(&v0);
   sfc->addVertex(&v1);
   sfc->addVertex(&v2);
   sfc->emitPoly();
}

// 0x516e9c (NEW function start, not in the brief's list; no caller in retail; GUESS 0.2: the drawing twin of makeTri: rotates three points by ang
// and draws them as one polygon at off)
void HudMtrRadar::drawTri(GFXSurface *sfc, const Point2F *p1, Point2I off, const Point2F *pb, const Point2F *pc, float ang)
{
   Point2F q1, qb, qc;
   Point2I a, b, d;
   float c = cos(ang);
   float s = sin(ang);
   q1.set(p1->x * c + p1->y * s, -p1->x * s + p1->y * c);
   qb.set(pb->x * c + pb->y * s, -pb->x * s + pb->y * c);
   qc.set(pc->x * c + pc->y * s, -pc->x * s + pc->y * c);
   int half = radarConsts[hudMode].width >> 1;
   q1.y = (float)half + q1.y;
   qb.y = (float)half + qb.y;
   qc.y = (float)half + qc.y;
   a = toScreen(hudMode, q1);
   b = toScreen(hudMode, qb);
   d = toScreen(hudMode, qc);
   Point3F v0, v1, v2;
   v0.set((float)(a.x + off.x), (float)(a.y + off.y), 1.0f);
   v1.set((float)(b.x + off.x), (float)(b.y + off.y), 1.0f);
   v2.set((float)(d.x + off.x), (float)(d.y + off.y), 1.0f);
   sfc->addVertex(&v0);
   sfc->addVertex(&v1);
   sfc->addVertex(&v2);
   sfc->emitPoly();
}

}; // namespace SimGui
