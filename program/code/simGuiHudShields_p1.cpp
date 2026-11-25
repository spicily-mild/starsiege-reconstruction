// Reconstruction (partial file of the HudMtrShields file, retail 1.000 0x5195d8-0x519fc0). Cut from recon/program/code/simGuiHudShields.cpp (the work draft with the evidence).
// Reconstruction (retail 1.000, Starsiege-only; the HudMtrShields file, 0x519350-0x51aed8; work draft with the evidence). Names are GUESSES
// (confidence 0.2-0.3), see include/simGuiHudShields.h. Class run `shields` of 2026-11-25.
// Bounds (evidence): the file starts with the HudMtrShields constructor 0x519350 (vtable 0x6de344, RTTI 1032 B) and ends with the static
// constructor group 0x51ad48 of the constants array (ShieldConsts consts[2] at 0x72a83c; element constructor 0x51ad68, empty Tri constructor
// retail 0x51ad98), the nine Responder thunks 0x51ad9c-0x51add4 and the 252-byte block of inline functions 0x51addc-0x51aed7 (the same bytes as the
// block 0x5147d0 / 0x51925c of the neighbouring files); AimReticle (0x51aed8) is the next file.
// Data: 0x6de304 three statics (bool, int, float), ".dtb .dtf .sae" (C38 light headers), "%0.0f%%" "70" "%0.0f" "%0.0f", the RTTI/vtable.
#include "grdBlock.h"          // for their literals only (C38): retail _DATA after the statics: ".dtb" ".dtf" ".sae"
#include "grdFile.h"
#include "simAction.h"
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHudShields.h"
#include "simTagDictionary.h"
#include "inspect.h"
#include "simResource.h"
#include <math.h>
#include <string.h>
#include <stdio.h>

namespace SimGui
{

// @@DEFS-BEGIN
bool shieldsMade = false;             // 0x6de304 (GUESS 0.3: set by makeTables, cleared by the inspector read)
int highlightPos = 0;                 // 0x6de308 (the position tickHighlight advances, 0..0x30)
float needleAngle = 0;                // 0x6de30c (drawNeedle turns it by -0.1 per call)
// @@DEFS-END

// 0x5195d8 (GUESS 0.2: projects a point of the gauge plane to screen coordinates of the HUD size mode `mode`)
Point2I HudMtrShields::toScreen(int mode, Point2F pt)
{
   float ys = pt.y * 0.707106781;
   Point3F p(pt.x, ys, ys + shieldConsts[mode].v0c);
   Point2I r;
   r.x = (int)(p.x / p.z * shieldConsts[mode].v0c);
   r.y = (int)(p.y / p.z * shieldConsts[mode].v0c);
   r.x += shieldConsts[mode].width >> 1;
   r.y = resourceSets[mode].res1->height - r.y + shieldConsts[mode].yAdjust;
   return r;
}

// 0x5196b8 (slot 71)
void HudMtrShields::hudSlot71(int a)
{
   dirty = true;
   switch (a)
   {
      case 9:
         mtrState = 2;
         hudSlot70();
         return;
   }
   mtrState = 0;
   HudMtrCtrl::hudSlot71(a);
}

// 0x5196e8 (slot 73)
int HudMtrShields::hudSlot73()
{
   return (mtrState == 2) ? 9 : HudMtrCtrl::hudSlot73();
}

// 0x519704 (GUESS 0.2: three points rotated by `ang`, as screen coordinates of the size mode `mode`)
void HudMtrShields::makeTri(ShieldTri *out, const Point2F *p1, const Point2F *pb, const Point2F *pc, float ang, int mode)
{
   Point2F q1, qb, qc;
   Point2I a, b, d;
   float c = cos(ang);
   float s = sin(ang);
   q1.set(p1->x * c + p1->y * s, -p1->x * s + p1->y * c);
   qb.set(pb->x * c + pb->y * s, -pb->x * s + pb->y * c);
   qc.set(pc->x * c + pc->y * s, -pc->x * s + pc->y * c);
   int half = shieldConsts[mode].width >> 1;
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

// 0x519900 (GUESS 0.2: builds the triangle table of both size modes once)
void HudMtrShields::makeTables()
{
   if (!shieldsMade)
   {
      shieldsMade = true;
      Point2F pa, pb, pc;
      for (int m = 0; m < 2; m++)
      {
         float diff = shieldConsts[m].angB - shieldConsts[m].angA;
         float step = (1.0L / 59) * diff;
         float ang = shieldConsts[m].angA;
         pa.set(0, (float)(shieldConsts[m].f10 + shieldConsts[m].f14));
         pb.set((float)(shieldConsts[m].f18 >> 1), (float)shieldConsts[m].f10);
         pc.set(-pb.x, pb.y);
         for (int j = 0; j < 0x3c; ang = step + ang, j++)
            makeTri(&shieldConsts[m].tri[j], &pa, &pb, &pc, ang, m);
      }
   }
}

// 0x519a24 (GUESS 0.2: the blink animation of the gauge frame, one step per state 0-6; the twin of the radar's drawCentre)
void HudMtrShields::drawCentre(GFXSurface *sfc, Point2I at)
{
   switch ((unsigned)mtrInt208)
   {
      case 0:
      case 1:
      {
         Point2I p((resourceSets[hudMode].res1->width >> 1) + at.x, (resourceSets[hudMode].res1->height >> 1) + at.y);
         sfc->drawPoint2d(&p, 0xf5);
         break;
      }
      case 2:
      case 3:
      {
         Point2I a(at.x + 0x14, (resourceSets[hudMode].res1->height >> 1) + at.y);
         Point2I b(resourceSets[hudMode].res1->width + at.x - 0x14, a.y);
         sfc->drawLine2d(&a, &b, 0xf5);
         break;
      }
      case 4:
      case 5:
      {
         Point2I a(at.x + 10, at.y + 0x14);
         Point2I stretch(resourceSets[hudMode].res1->width - 0x14, resourceSets[hudMode].res1->height - 0x28);
         sfc->drawBitmap2d(static_cast<GFXBitmap *>(resourceSets[hudMode].res1), &a, &stretch, GFX_FLIP_NONE);
      }
      case 6:
         if (mtrInt208 == 5)
            mtrInt204 = 0;
         break;
   }
}

// 0x519b88 (GUESS 0.2: the same animation run the other way round)
void HudMtrShields::drawEdge(GFXSurface *sfc, Point2I at)
{
   switch ((unsigned)mtrInt208)
   {
      case 0:
      case 1:
      {
         Point2I a(at.x + 10, at.y + 0x14);
         Point2I stretch(resourceSets[hudMode].res1->width - 0x14, resourceSets[hudMode].res1->height - 0x28);
         sfc->drawBitmap2d(static_cast<GFXBitmap *>(resourceSets[hudMode].res1), &a, &stretch, GFX_FLIP_NONE);
         break;
      }
      case 2:
      case 3:
      {
         Point2I a(at.x + 0x14, (resourceSets[hudMode].res1->height >> 1) + at.y);
         Point2I b(resourceSets[hudMode].res1->width + at.x - 0x14, a.y);
         sfc->drawLine2d(&a, &b, 0xf5);
         break;
      }
      case 4:
      case 5:
      {
         Point2I p((resourceSets[hudMode].res1->width >> 1) + at.x, (resourceSets[hudMode].res1->height >> 1) + at.y);
         sfc->drawPoint2d(&p, 0xf5);
         break;
      }
      case 6:
         mtrInt204 = 0;
         setVisible(false);
         break;
   }
}

// 0x519cf0 (GUESS 0.2: the level gauge: one triangle of the table for the value v (0..1), its title and the percentage)
void HudMtrShields::drawGauge(GFXSurface *sfc, Point2I off, float v)
{
   Point2I deadA, deadB, deadC;     // retail reserves 24 B above pos that no instruction touches (leftover locals of an earlier version of the gauge)
   float pos, step;
   int idx;
   if (v > 0.949f)
      v = 1.0f;
   sfc->setHazeSource(GFX_HAZE_NONE);
   sfc->setShadeSource(GFX_SHADE_NONE);
   sfc->setAlphaSource(GFX_ALPHA_NONE);
   sfc->setFillMode(GFX_FILL_CONSTANT);
   pos = (shieldConsts[hudMode].angB - shieldConsts[hudMode].angA) * v;
   step = (1.0L / 59) * (shieldConsts[hudMode].angB - shieldConsts[hudMode].angA);
   idx = (int)(pos / step);
   if (idx >= 0x3c)
      idx = 0x3c;
   sfc->setFillColor(0xf8, -1);
   const ShieldTri &t = shieldConsts[hudMode].tri[idx];
   Point3F v0, v1, v2;
   v0.set((float)off.x + t.p[0].x, (float)off.y + t.p[0].y, 1.0f);
   v1.set((float)off.x + t.p[1].x, (float)off.y + t.p[1].y, 1.0f);
   v2.set((float)off.x + t.p[2].x, (float)off.y + t.p[2].y, 1.0f);
   sfc->addVertex(&v0);
   sfc->addVertex(&v1);
   sfc->addVertex(&v2);
   sfc->emitPoly();
   Point2I at = off;
   at += shieldConsts[hudMode].titlePos;
   sfc->drawText_p(resourceSets[hudMode].res0, &at, label);
   char buf[0xc8];
   sprintf(buf, "%0.0f%%", v * 100.0f);
   at = off;
   at += shieldConsts[hudMode].valuePos;
   at.x -= resourceSets[hudMode].res0->getStrWidth(buf);
   sfc->drawText_p(resourceSets[hudMode].res0, &at, buf);
}

}; // namespace SimGui
