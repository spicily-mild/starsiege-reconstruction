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
// @@BSS-BEGIN
RadarConsts radarConsts[2];           // retail 0x722cdc (static constructor 0x5190ec; its 296-byte group of functions is the end of the file)
// @@BSS-END

extern bool teamPlay;                 // 0x6b76b8 (PlayerManager.cpp; the same name as guiScoreList.h)
void drawTicks(GFXSurface *sfc, const RadarBlip *b, int mode, RectI box, float t);   // 0x518650 (defined below)

// 0x5148cc
HudMtrRadar::HudMtrRadar()
{
   blips = 0;
   resourceSets[0].tag0 = 0x24a46;
   resourceSets[1].tag0 = 0x24a47;
   setIds.push_back(8);
   setIds.push_back(7);
   lastSide = -1;
   if (!constsMade)
   {
      radarConsts[0].v00 = 150.0f;
      radarConsts[0].radius = 0x1c;
      radarConsts[0].width = 0x5a;
      radarConsts[0].yAdjust = -15;
      radarConsts[0].titlePos.x = 0x2f;
      radarConsts[0].titlePos.y = -7;
      radarConsts[0].speedPos.x = 2;
      radarConsts[0].speedPos.y = 0x1e;
      radarConsts[0].originX = 0xc;
      radarConsts[0].originY = 7;
      radarConsts[0].f28 = 8.0f;
      radarConsts[0].segA = 0xf;
      radarConsts[0].segB = 6;
      radarConsts[0].segC = 7;
      radarConsts[0].segD = 3;
      radarConsts[0].segE = 6;
      radarConsts[0].segF = (float)m_sqrt_(radarConsts[0].segA * radarConsts[0].segA - (radarConsts[0].segB >> 1) * (radarConsts[0].segB >> 1));
      radarConsts[0].segG = (float)m_sqrt_(radarConsts[0].segC * radarConsts[0].segC - (radarConsts[0].segD >> 1) * (radarConsts[0].segD >> 1));
      radarConsts[0].ringA[0] = 0xf; radarConsts[0].ringA[1] = 4; radarConsts[0].ringA[2] = 0x2b; radarConsts[0].ringA[3] = 0x4a; radarConsts[0].ringA[4] = 0x2a; radarConsts[0].ringA[5] = 0x67; radarConsts[0].ringA[6] = 0x32;
      radarConsts[0].ringF[0] = 3.009f; radarConsts[0].ringF[1] = 0.84f;
      radarConsts[0].arcA[0] = 6; radarConsts[0].arcA[1] = 2; radarConsts[0].arcA[2] = 0x26;
      radarConsts[0].barA[0] = 3; radarConsts[0].barA[1] = 3; radarConsts[0].barA[2] = 0x1f;
      radarConsts[0].gaugeA[0] = 0xb; radarConsts[0].gaugeA[1] = 4; radarConsts[0].gaugeA[2] = 0x2b;
      radarConsts[0].gaugeF[0] = 4.3f; radarConsts[0].gaugeF[1] = 5.4f;
      radarConsts[0].tail[0] = 10; radarConsts[0].tail[1] = 0x2a; radarConsts[0].tail[2] = 10; radarConsts[0].tail[3] = 0x32;
      radarConsts[1].v00 = 300.0f;
      radarConsts[1].radius = 0x42;
      radarConsts[1].width = 0xce;
      radarConsts[1].yAdjust = -32;
      radarConsts[1].titlePos.x = 0x5b;
      radarConsts[1].titlePos.y = -10;
      radarConsts[1].speedPos.x = -12;
      radarConsts[1].speedPos.y = 0x1c;
      radarConsts[1].originX = 0x23;
      radarConsts[1].originY = 10;
      radarConsts[1].f28 = 0;
      radarConsts[1].segA = 0x1f;
      radarConsts[1].segB = 0xb;
      radarConsts[1].segC = 0xe;
      radarConsts[1].segD = 6;
      radarConsts[1].segE = 0xc;
      radarConsts[1].segF = (float)m_sqrt_(radarConsts[1].segA * radarConsts[1].segA - (radarConsts[1].segB >> 1) * (radarConsts[1].segB >> 1));
      radarConsts[1].segG = (float)m_sqrt_(radarConsts[1].segC * radarConsts[1].segC - (radarConsts[1].segD >> 1) * (radarConsts[1].segD >> 1));
      radarConsts[1].ringA[0] = 0x1e; radarConsts[1].ringA[1] = 8; radarConsts[1].ringA[2] = 0x5f; radarConsts[1].ringA[3] = 0x99; radarConsts[1].ringA[4] = 0x69; radarConsts[1].ringA[5] = 0xbe; radarConsts[1].ringA[6] = 0x74;
      radarConsts[1].ringF[0] = 3.032f; radarConsts[1].ringF[1] = 0.84f;
      radarConsts[1].arcA[0] = 0xd; radarConsts[1].arcA[1] = 4; radarConsts[1].arcA[2] = 0x56;
      radarConsts[1].barA[0] = 7; radarConsts[1].barA[1] = 6; radarConsts[1].barA[2] = 0x48;
      radarConsts[1].gaugeA[0] = 0x17; radarConsts[1].gaugeA[1] = 9; radarConsts[1].gaugeA[2] = 0x5e;
      radarConsts[1].gaugeF[0] = 4.3f; radarConsts[1].gaugeF[1] = 5.4f;
      radarConsts[1].tail[0] = 0xf; radarConsts[1].tail[1] = 0x69; radarConsts[1].tail[2] = 0xf; radarConsts[1].tail[3] = 0x74;
   }
}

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

// 0x515694
void HudMtrRadar::makeRing()
{
   for (int m = 0; m < 2; m++)
   {
      Point2F p1, pb, pc;
      float diff, step, ang;
      diff = radarConsts[m].ringF[0] - radarConsts[m].ringF[1];
      step = (1.0L / 59) * diff;
      ang = radarConsts[m].ringF[0];
      int a2 = radarConsts[m].ringA[2];
      int a0 = radarConsts[m].ringA[0];
      p1.set(0, (float)(a2 + a0));
      pb.set((float)(radarConsts[m].ringA[1] >> 1), (float)a2);
      pc.set(-pb.x, pb.y);
      for (int i = 0; i < 60; i++)
      {
         makeTri(&radarConsts[m].ringTri[i], &p1, &pb, &pc, ang, m);
         ang -= step;
      }
   }
}

// 0x5157ac
void HudMtrRadar::makeSweep()
{
   int three = 3;
   Point2F pa, pb, pc;
   float c, s;
   for (int m = 0; m < 2; m++)
   {
      for (int j = 0; j < 120; j++)
      {
         c = cos(j * three * 0.017453292519943295);
         s = sin(j * three * 0.017453292519943295);
         pa.set(0, (float)((radarConsts[m].radius - radarConsts[m].segA) + 2));
         pb.set((float)(radarConsts[m].segB >> 1), radarConsts[m].segF + pa.y);
         pc.set(-pb.x, pb.y);
         makeSegTri(j, 0, c, s, pa, pc, pb, m);
         pa.set((float)((radarConsts[m].radius - radarConsts[m].segC) + 2), 0);
         pb.set(pa.x + radarConsts[m].segG, (float)(radarConsts[m].segD >> 1));
         pc.set(pb.x, -pb.y);
         makeSegTri(j, 1, c, s, pa, pb, pc, m);
         pa.set((float)-radarConsts[m].radius * 0.7071, (float)radarConsts[m].radius * 0.7071);
         pb.set((float)radarConsts[m].segE * 0.7071 + pa.x, pa.y - (float)radarConsts[m].segE * 0.7071);
         makeSegLine(j, m, c, s, pa, pb);
      }
   }
}

// 0x515a6c
void HudMtrRadar::makeArc()
{
   for (int m = 0; m < 2; m++)
   {
      Point2F p1, pb, pc;
      float diff, step, ang;
      diff = radarConsts[m].gaugeF[1] - radarConsts[m].gaugeF[0];
      step = (1.0L / 29) * diff;
      ang = radarConsts[m].gaugeF[0];
      int a2 = radarConsts[m].gaugeA[2];
      int a0 = radarConsts[m].gaugeA[0];
      p1.set(0, (float)(a2 + a0));
      pb.set((float)(radarConsts[m].gaugeA[1] >> 1), (float)a2);
      pc.set(-pb.x, pb.y);
      for (int i = 0; i < 30; i++)
      {
         makeTri(&radarConsts[m].gaugeTri[i], &p1, &pb, &pc, ang, m);
         ang += step;
      }
   }
}

// 0x515b84
void HudMtrRadar::makeBars()
{
   for (int m = 0; m < 2; m++)
   {
      Point2F pc, pb, p1;
      float ang;
      pc.set(0, (float)radarConsts[m].arcA[2]);
      pb.set((float)-radarConsts[m].arcA[1], pc.y - (float)radarConsts[m].arcA[0]);
      p1.set(-pb.x, pb.y);
      int three = 3;
      for (int i = 0; i < 120; i++)
      {
         ang = (float)(i * three) * 0.017453292519943295;
         makeTri(&radarConsts[m].arcTri[i], &p1, &pb, &pc, ang, m);
      }
   }
}

// 0x515c80
void HudMtrRadar::makeGauge()
{
   for (int m = 0; m < 2; m++)
   {
      Point2F pc, pb, p1;
      float ang;
      pc.set(0, (float)radarConsts[m].barA[2]);
      pb.set((float)radarConsts[m].barA[1], (float)radarConsts[m].barA[0] + pc.y);
      p1.set(-pb.x, pb.y);
      int three = 3;
      for (int i = 0; i < 120; i++)
      {
         ang = (float)(i * three) * 0.017453292519943295;
         makeTri(&radarConsts[m].barTri[i], &p1, &pb, &pc, ang, m);
      }
   }
}

// 0x515d70 (GUESS 0.2: the corners of the view wedge for the spread and heading angles; cached by the angles and the size mode)
void HudMtrRadar::makeWedge(float spread, float heading)
{
   if (wedgeB != spread || wedgeA != heading || wedgeMode != hudMode)
   {
      wedgeB = spread;
      wedgeA = heading;
      wedgeMode = hudMode;
      Point2F o;
      o.set(0, (float)(radarConsts[hudMode].width >> 1));
      Point2F p1, p2;
      p1.x = -sin(spread + heading) * radarConsts[hudMode].radius;
      p1.y = cos(spread + heading) * radarConsts[hudMode].radius;
      p2.x = -sin(-spread + heading) * radarConsts[hudMode].radius;
      p2.y = cos(-spread + heading) * radarConsts[hudMode].radius;
      p1.x = o.x + p1.x;
      p1.y = o.y + p1.y;
      p2.x = o.x + p2.x;
      p2.y = o.y + p2.y;
      radarConsts[hudMode].corner[0] = toScreen(hudMode, p1);
      radarConsts[hudMode].corner[1] = toScreen(hudMode, p2);
      radarConsts[hudMode].corner[2] = toScreen(hudMode, o);
   }
}

// 0x515fec (slot 76)
void HudMtrRadar::hudSlot76()
{
   if (target)
   {
      blips = (Vector<RadarBlip> *)&vehicle()->sensor.contacts;
      markers = (Vector<RadarBlip> *)reinterpret_cast<Vehicle *>(target)->sub_469174(true);
      range = veh()->sensor.getRange();
   }
}

// 0x516030 (slot 66)
void HudMtrRadar::hudSlot66()
{
   HudMtrCtrl::hudSlot66();
   if (target)
   {
      blips = (Vector<RadarBlip> *)&vehicle()->sensor.contacts;
      markers = (Vector<RadarBlip> *)reinterpret_cast<Vehicle *>(target)->sub_469174(true);
      range = veh()->sensor.getRange();
   }
}

// 0x51607c (GUESS 0.2: the two edges of the view wedge)
void HudMtrRadar::drawWedge(GFXSurface *sfc, Point2I off)
{
   Point2I p0 = radarConsts[hudMode].corner[0];
   Point2I p1 = radarConsts[hudMode].corner[1];
   Point2I p2 = radarConsts[hudMode].corner[2];
   p0.x += off.x;
   p0.y += off.y;
   p1.x += off.x;
   p1.y += off.y;
   p2.x += off.x;
   p2.y += off.y;
   sfc->drawLine2d(&p0, &p2, 0xf5);
   sfc->drawLine2d(&p2, &p1, 0xf5);
}

// 0x516150 (GUESS 0.2: the sweeping needle line; its angle follows the sensor's timer)
void HudMtrRadar::drawNeedle(GFXSurface *sfc, Point2I off)
{
   Point2F o;
   o.set(0, (float)(radarConsts[hudMode].width >> 1));
   RadarSensorView *sn = &veh()->sensor;
   Point2F p;
   double ang = (1.0f - sn->timer.getElapsed() * sn->f0c) * 6.283185307179586;
   p.x = -sin(ang) * radarConsts[hudMode].radius;
   p.y = cos(ang) * radarConsts[hudMode].radius;
   p.x = o.x + p.x;
   p.y = o.y + p.y;
   Point2I a = toScreen(hudMode, p);
   Point2I b = toScreen(hudMode, o);
   a.x += off.x;
   a.y += off.y;
   b.x += off.x;
   b.y += off.y;
   sfc->drawLine2d(&a, &b, 0xf8);
}

// 0x5162ac (GUESS 0.2: the radar sweep: four triangles of the sweep table, 30 degrees apart, and four lines; ang is the sweep angle in radians)
void HudMtrRadar::drawSweep(GFXSurface *sfc, Point2I off, float ang)
{
   float deg = ang * 57.29577951308232;
   while (deg > 360.0f)
      deg -= 360.0f;
   while (deg < 0.0f)
      deg += 360.0f;
   int three = 3;
   int idx = (int)(deg / three);
   int step = 90 / three;
   sfc->setFillColor(0xf6, -1);
   Point3F v0, v1, v2;
   v0.set((float)off.x + radarConsts[hudMode].sweep[idx].tri[0].p[0].x, (float)off.y + radarConsts[hudMode].sweep[idx].tri[0].p[0].y, 1.0f);
   v1.set((float)off.x + radarConsts[hudMode].sweep[idx].tri[0].p[1].x, (float)off.y + radarConsts[hudMode].sweep[idx].tri[0].p[1].y, 1.0f);
   v2.set((float)off.x + radarConsts[hudMode].sweep[idx].tri[0].p[2].x, (float)off.y + radarConsts[hudMode].sweep[idx].tri[0].p[2].y, 1.0f);
   sfc->addVertex(&v0);
   sfc->addVertex(&v1);
   sfc->addVertex(&v2);
   sfc->emitPoly();
   sfc->setFillColor(0xf4, -1);
   int k = idx;
   for (int n = 1; n < 4; n++)
   {
      v0.set((float)off.x + radarConsts[hudMode].sweep[k].tri[1].p[0].x, (float)off.y + radarConsts[hudMode].sweep[k].tri[1].p[0].y, 1.0f);
      v1.set((float)off.x + radarConsts[hudMode].sweep[k].tri[1].p[1].x, (float)off.y + radarConsts[hudMode].sweep[k].tri[1].p[1].y, 1.0f);
      v2.set((float)off.x + radarConsts[hudMode].sweep[k].tri[1].p[2].x, (float)off.y + radarConsts[hudMode].sweep[k].tri[1].p[2].y, 1.0f);
      sfc->addVertex(&v0);
      sfc->addVertex(&v1);
      sfc->addVertex(&v2);
      sfc->emitPoly();
      k += step;
      if (k > 0x77)
         k -= 0x78;
   }
   for (int n = 0; n < 4; n++)
   {
      Point2I a, b;
      a.x = radarConsts[hudMode].sweep[idx].lineA.x + off.x;
      a.y = radarConsts[hudMode].sweep[idx].lineA.y + off.y;
      b.x = radarConsts[hudMode].sweep[idx].lineB.x + off.x;
      b.y = radarConsts[hudMode].sweep[idx].lineB.y + off.y;
      sfc->drawLine2d(&a, &b, 0xf4);
      idx += step;
      if (idx > 0x77)
         idx -= 0x78;
   }
}

// 0x5166b0 (GUESS 0.2: the outer ring gauge: one triangle of the ring table for the value v (0..1), its label and the percentage)
void HudMtrRadar::drawRing(GFXSurface *sfc, Point2I off, float v)
{
   float pos = (radarConsts[hudMode].ringF[0] - radarConsts[hudMode].ringF[1]) * v;
   float step = (1.0L / 59) * (radarConsts[hudMode].ringF[0] - radarConsts[hudMode].ringF[1]);
   int idx = (int)(pos / step);
   if (idx > 0x3b)
      idx = 0;
   sfc->setFillColor(0xf8, -1);
   Point3F v0, v1, v2;
   v0.set((float)off.x + radarConsts[hudMode].ringTri[idx].p[0].x, (float)off.y + radarConsts[hudMode].ringTri[idx].p[0].y, 1.0f);
   v1.set((float)off.x + radarConsts[hudMode].ringTri[idx].p[1].x, (float)off.y + radarConsts[hudMode].ringTri[idx].p[1].y, 1.0f);
   v2.set((float)off.x + radarConsts[hudMode].ringTri[idx].p[2].x, (float)off.y + radarConsts[hudMode].ringTri[idx].p[2].y, 1.0f);
   sfc->addVertex(&v0);
   sfc->addVertex(&v1);
   sfc->addVertex(&v2);
   sfc->emitPoly();
   Point2I at;
   at.x = off.x + radarConsts[hudMode].ringA[3];
   at.y = off.y + radarConsts[hudMode].ringA[4];
   sfc->drawText_p(resourceSets[hudMode].res0, &at, SimTagDictionary::getString(manager, 0x1fbf9));
   char buf[0xec];
   v = v * 100.0f;
   if (v > 99.9f)
      v = 100.0f;
   sprintf(buf, "%0.0f%%", v);
   at.x = off.x + radarConsts[hudMode].ringA[5];
   at.y = off.y + radarConsts[hudMode].ringA[6];
   at.x -= resourceSets[hudMode].res0->getStrWidth(buf);
   sfc->drawText_p(resourceSets[hudMode].res0, &at, buf);
}

// 0x5169a8 (GUESS 0.2: the second arc gauge)
void HudMtrRadar::drawArc(GFXSurface *sfc, Point2I off, float v)
{
   float pos = (v + 1.0f) * (radarConsts[hudMode].gaugeF[1] - radarConsts[hudMode].gaugeF[0]) * 0.5f;
   float step = (1.0L / 29) * (radarConsts[hudMode].gaugeF[1] - radarConsts[hudMode].gaugeF[0]);
   int idx = (int)(pos / step);
   if (idx > 0x1d)
      idx = 0;
   sfc->setFillColor(0xf8, -1);
   Point3F v0, v1, v2;
   v0.set((float)off.x + radarConsts[hudMode].gaugeTri[idx].p[0].x, (float)off.y + radarConsts[hudMode].gaugeTri[idx].p[0].y, 1.0f);
   v1.set((float)off.x + radarConsts[hudMode].gaugeTri[idx].p[1].x, (float)off.y + radarConsts[hudMode].gaugeTri[idx].p[1].y, 1.0f);
   v2.set((float)off.x + radarConsts[hudMode].gaugeTri[idx].p[2].x, (float)off.y + radarConsts[hudMode].gaugeTri[idx].p[2].y, 1.0f);
   sfc->addVertex(&v0);
   sfc->addVertex(&v1);
   sfc->addVertex(&v2);
   sfc->emitPoly();
}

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

// 0x517170 (GUESS 0.2: the distance of a contact from the vehicle)
float HudMtrRadar::distance(const RadarBlip *b)
{
   Point3F d = b->pos;
   d -= veh()->transform.p;
   return d.lenf();
}

// 0x5171d0 (GUESS 0.2: draws one contact as a small box and returns the box; c and s are the cosine and sine of the heading)
RectI HudMtrRadar::drawBlip(GFXSurface *sfc, const RadarBlip *b, Point2I off, float c, float s)
{
   Point2F d = *reinterpret_cast<const Point2F *>(b);     // retail copies the first two floats of the contact as a Point2F
   const Point3F *tp = &veh()->transform.p;
   d.x -= tp->x;
   d.y -= tp->y;
   Point2F r;
   r.set(d.x / range * radarConsts[hudMode].radius, d.y / range * radarConsts[hudMode].radius);
   Point2F q;
   q.set(r.x * c + r.y * s, -r.x * s + r.y * c);
   q.y = (float)(radarConsts[hudMode].width >> 1) + q.y;
   Point2I p = toScreen(hudMode, q);
   p.x += off.x;
   p.y += off.y;
   int grow = 1;
   if (hudMode != 1)
      grow = 0;
   int bottom = p.y + grow;
   int right = p.x + grow;
   BitSet32 f = b->type;
   bool plain;
   if (!(f & 0x200) && !(f & 0x800000) && !(f & 0x80000))
      plain = true;
   else
      plain = false;
   unsigned kindCode;
   if (plain)
      kindCode = 0;
   else
      kindCode = b->team;
   int color;
   switch (kindCode)
   {
      case 0:
         color = 0xf9;
         break;
      case 1:
         color = 0xf0;
         break;
      case 2:
         color = 0xf1;
         break;
      case 4:
         color = 0xf2;
         break;
      case 8:
         color = 0xf3;
   }
   RectI box(p.x, p.y, right, bottom);
   if (((b->type >> 16) & 8) != 0)
   {
      box.upperL.x -= grow;
      box.upperL.y -= grow;
      box.lowerR.x += grow;
      box.lowerR.y += grow;
   }
   sfc->drawRect2d(&box, color);
   return box;
}

// 0x5173ec (GUESS 0.2: draws the contacts and the navigation markers and frames the selected ones)
void HudMtrRadar::drawBlips(GFXSurface *sfc, Point2I off, float c, float s)
{
   bool foundB = false;
   bool foundA = false;
   if (blips)
   {
      RadarTarget *tg = veh()->target604;
      int selId = tg ? tg->getId() : 0;
      RadarMarker *mk = reinterpret_cast<RadarMarker *>(vehicle()->sub_4690b8());
      int markId = mk ? mk->id : 0;
      RectI selA, selB;
      for (int i = blips->size() - 1; i >= 0; i--)
      {
         RadarBlip *e = &(*blips)[i];
         if (distance(e) < range)
         {
            RectI r = drawBlip(sfc, e, off, c, s);
            if (e->type & 0x4000000)
               drawTicks(sfc, e, hudMode, r, manager->getCurrentTime());
            if (e->id == selId)
            {
               selA = r;
               foundA = true;
            }
         }
      }
      for (int i = 0; i < markers->size(); i++)
      {
         RadarBlip *e = &(*markers)[i];
         if (distance(e) < range)
         {
            RectI r = drawBlip(sfc, e, off, c, s);
            if (e->id == markId)
            {
               selB = r;
               foundB = true;
            }
         }
      }
      if (foundA)
      {
         selA.upperL.x -= 1;
         selA.upperL.y -= 1;
         selA.lowerR.x += 1;
         selA.lowerR.y += 1;
         Point2I a(selA.upperL.x, selA.lowerR.y);
         Point2I b(selA.upperL.x, selA.upperL.y);
         sfc->drawLine2d(&b, &a, 0xfa);
         b.x = selA.lowerR.x;
         a.x = selA.lowerR.x;
         sfc->drawLine2d(&b, &a, 0xfa);
         b.x = selA.upperL.x;
         b.y = selA.upperL.y;
         a.x = selA.lowerR.x;
         a.y = selA.upperL.y;
         sfc->drawLine2d(&b, &a, 0xfa);
         b.y = selA.lowerR.y;
         a.y = selA.lowerR.y;
         sfc->drawLine2d(&b, &a, 0xfa);
      }
      if (foundB)
      {
         selB.upperL.x -= 1;
         selB.upperL.y -= 1;
         selB.lowerR.x += 1;
         selB.lowerR.y += 1;
         Point2I a(selB.upperL.x, selB.lowerR.y);
         Point2I b(selB.upperL.x, selB.upperL.y);
         sfc->drawLine2d(&b, &a, 0xfa);
         b.x = selB.lowerR.x;
         a.x = selB.lowerR.x;
         sfc->drawLine2d(&b, &a, 0xfa);
         b.x = selB.upperL.x;
         b.y = selB.upperL.y;
         a.x = selB.lowerR.x;
         a.y = selB.upperL.y;
         sfc->drawLine2d(&b, &a, 0xfa);
         b.y = selB.lowerR.y;
         a.y = selB.lowerR.y;
         sfc->drawLine2d(&b, &a, 0xfa);
      }
   }
}

// 0x5176e4 (GUESS 0.2: re-colours the frame bitmaps when the side of the vehicle changes (palette indices 0xf0-0xf3 and 0xf9))
void HudMtrRadar::recolour(GFXSurface *sfc)
{
   int side = veh()->kind;
   if (lastSide != side)
   {
      int col;
      switch (side)
      {
         case 1:
            col = 0xf0;
            break;
         case 2:
            col = 0xf1;
            break;
         case 4:
            col = 0xf2;
            break;
         case 8:
            col = 0xf3;
            break;
         default:
            col = 0xf9;
      }
      for (int i = 0; i < 3; i++)
      {
         int sz = bmps[hudMode]->getBitmap(i)->imageSize;
         unsigned char *p = bmps[hudMode]->getBitmap(i)->pBits;
         unsigned char *end = p + sz;
         for (; p != end; p++)
         {
            unsigned char v = *p;
            if ((v >= 0xf0 && v <= 0xf3) || v == 0xf9)
               *p = col;
         }
         sfc->flushTexture(bmps[hudMode]->getBitmap(i), true);
      }
      lastSide = side;
   }
}

// 0x517874 (slot 30)
void HudMtrRadar::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   recolour(sfc);
   Point2I at(radarConsts[hudMode].originX + offset.x, radarConsts[hudMode].originY + offset.y);
   int bi = 0;
   if (mtrState == 2)
      bi = 1;
   if (mtrState == 4)
      bi = 2;
   GFXBitmap *bmp = bmps[hudMode]->getBitmap(bi);
   if (hudSlot77())
   {
      if (mtrInt204 == 1)
         drawCentre(sfc, at);
      else
         drawEdge(sfc, at);
      return;
   }
   HudMtrCtrl::onRender(sfc, offset, updateRect);
   if (!mtrFlag1e8)
      return;
   if (!target)
      return;
   hudSlot76();
   float heading = tmatHeading(&veh()->transform);
   if (heading < 0.0f)
      heading = 6.2831855f + heading;
   float cn = cos(heading);
   float sn = sin(heading);
   sfc->setAlphaSource(GFX_ALPHA_CONSTANT);
   sfc->setConstantAlpha(0.7f);
   sfc->drawBitmap2d(bmp, &at, GFX_FLIP_NONE);
   sfc->setAlphaSource(GFX_ALPHA_NONE);
   sfc->setHazeSource(GFX_HAZE_NONE);
   sfc->setShadeSource(GFX_SHADE_NONE);
   sfc->setAlphaSource(GFX_ALPHA_NONE);
   sfc->setFillMode(GFX_FILL_CONSTANT);
   int *def = veh()->sensor.def;
   if ((def ? *def : 0) != 0)
   {
      bool idle;
      if (!veh()->sensor.link || veh()->sensor.link->busy != 0)
         idle = true;
      else
         idle = false;
      if (!idle)
      {
         drawSweep(sfc, at, heading);
         const char *label = SimTagDictionary::getString(manager, vehicle()->sensor.sub_54d5d0() ? 0x1fc8e : 0x1fc8d);
         char buf[0x100];
         sprintf(buf, "%s %0.0fm", label, range);
         Point2I tp = radarConsts[hudMode].titlePos;
         tp.x += at.x;
         tp.y += at.y;
         tp.x -= resourceSets[hudMode].res0->getStrWidth(buf) >> 1;
         sfc->drawText_p(resourceSets[hudMode].res0, &tp, buf);
         makeWedge(vehicle()->sub_471734(), veh()->heading());
         drawWedge(sfc, at);
         drawNeedle(sfc, at);
         drawBlips(sfc, at, cn, sn);
         RadarMarker *mk = reinterpret_cast<RadarMarker *>(vehicle()->sub_4690b8());
         if (mk)
         {
            Point3F d = *reinterpret_cast<Point3F *>(reinterpret_cast<char *>(mk) + 0xbc);
            d -= veh()->transform.p;
            float a;
            if (d.x == 0.0f && d.y == 0.0f)
               a = 0.0f;
            else
               a = atan2(d.y, d.x);
            a = (1.5707963267948966 - a) + heading;
            drawBars(sfc, 0xf6, at, a);
         }
         RadarTarget *tg = veh()->target604;
         if (tg)
         {
            Point2F dd = *reinterpret_cast<const Point2F *>(&tg->getTransform().p);
            dd.x -= veh()->transform.p.x;
            dd.y -= veh()->transform.p.y;
            float len = m_sqrt_RealF(dd.x * dd.x + dd.y * dd.y);
            float ang2;
            if (dd.x < len)
               ang2 = acos(dd.x / len);
            else
               ang2 = 0.0f;
            if (dd.y < 0.0f)
               ang2 = 6.283185307179586 - ang2;
            ang2 = ang2 - 1.57f;
            BitSet32 tb = tg->getType();
            unsigned kindTeam;
            switch (tb & 0x220f000)
            {
               case 0x8000:
               case 0x4000:
               case 0x200000:
               case 0x2000000:
                  kindTeam = tg->team428;
                  break;
               case 0x1000:
                  kindTeam = tg->team360;
                  break;
               case 0x2000:
                  kindTeam = tg->interiorTeam;
                  break;
               default:
               {
                  RadarQuery q;
                  q.type = 0x494;
                  q.team = 0;
                  q.pad10 = 0;
                  q.pad14 = 0;
                  tg->processQuery(&q);
                  kindTeam = q.team;
               }
            }
            int col;
            switch (kindTeam)
            {
               case 0:
                  col = 0xf9;
                  break;
               case 1:
                  col = 0xf0;
                  break;
               case 2:
                  col = 0xf1;
                  break;
               case 4:
                  col = 0xf2;
                  break;
               case 8:
                  col = 0xf3;
            }
            if (!teamPlay)
            {
               BitSet32 f1 = tg->getType();
               if (!(f1 & 0x200))
               {
                  BitSet32 f2 = tg->getType();
                  if (!(f2 & 0x800000))
                     col = 0xf9;
               }
               else
                  col = 0xf2;
            }
            else
            {
               BitSet32 f3 = tg->getType();
               if (!(f3 & 0x880200))
                  col = 0xf9;
            }
            drawGauge(sfc, col, at, heading - ang2);
         }
      }
   }
   if (hudSlot75())
   {
      RadarVeh *v = veh();
      if (!v->f50c)
      {
         v->f50c = true;
         v->f508 = 1.0f / (0.93 - (v->speed - 4.0f) * (1.0L / 21) * 0.06);
      }
      float kph = veh()->f504 * 3.6f * v->f508;
      speed.ring[speed.count++ % 4] = kph;
      float sum = speed.ring[0] + speed.ring[1] + speed.ring[2] + speed.ring[3];
      int n = speed.count > 4 ? 4 : speed.count;
      sprintf(speed.text, "%0.0fKph", sum / n);
   }
   Point2I sp = radarConsts[hudMode].speedPos;
   sp.x += at.x;
   sp.y += at.y;
   sp.x -= resourceSets[hudMode].res0->getStrWidth(speed.text) >> 1;
   sfc->drawText_p(resourceSets[hudMode].res0, &sp, speed.text);
   sfc->setFillMode(GFX_FILL_CONSTANT);
   float lvl;
   if (veh()->obj9c8.ref)
      lvl = veh()->obj9c8.ref->level * veh()->obj9c8.scale;
   else
      lvl = 0.0f;
   drawRing(sfc, at, vehicle()->obj9c8.sub_54ca58() * lvl);
   sfc->setFillMode(GFX_FILL_CONSTANT);
   drawArc(sfc, at, veh()->f4fc * veh()->shapeRef->f44);
}

// 0x51826c (slot 11)
void HudMtrRadar::inspectRead(Inspect *insp)
{
   HudMtrCtrl::inspectRead(insp);
   insp->read(0x10c8f2, radarConsts[hudMode].v00);
   constsMade = false;
   makeTables();
}

// 0x5182c0 (slot 12)
void HudMtrRadar::inspectWrite(Inspect *insp)
{
   HudMtrCtrl::inspectWrite(insp);
   insp->write(0x10c8f2, radarConsts[hudMode].v00);
}

// 0x518310 (slot 13)
bool HudMtrRadar::onAdd()
{
   if (!HudMtrCtrl::onAdd())
      return false;
   bmps[0] = SimResource::loadByTag(manager, 0x29820, true);
   for (int i = 0; i < bmps[0]->getCount(); i++)
      bmps[0]->getBitmap(i)->attribute |= 1;
   bmps[1] = SimResource::loadByTag(manager, 0x29821, true);
   for (int i = 0; i < bmps[1]->getCount(); i++)
      bmps[1]->getBitmap(i)->attribute |= 1;
   resourceSets[0].size.set((int)((float)(bmps[0]->getBitmap(0)->width + radarConsts[0].originX) + radarConsts[0].f28),
                            bmps[0]->getBitmap(0)->height + radarConsts[0].originY);
   resourceSets[1].size.set((int)((float)(bmps[1]->getBitmap(0)->width + radarConsts[1].originX) + radarConsts[1].f28),
                            bmps[1]->getBitmap(0)->height + radarConsts[1].originY);
   hudSlot65(hudMode);
   hudSlot63(hudScale);
   makeTables();
   return true;
}

// 0x518598 (slot 69)
void HudMtrRadar::hudSlot69()
{
   HudMtrCtrl::hudSlot69();
   if (mtrState != 2 && mtrState != 4)
      mtrState = 1;
}

// 0x5185c0 (slot 71)
void HudMtrRadar::hudSlot71(int a)
{
   switch (a)
   {
      case 8:
         mtrState = 2;
         hudSlot70();
         return;
      case 7:
         mtrState = 4;
         hudSlot70();
         return;
      case 0:
         mtrState = 1;
         break;
      case 1:
         mtrState = 1;
         break;
   }
   HudMtrCtrl::hudSlot71(a);
}

// 0x518614 (slot 73)
int HudMtrRadar::hudSlot73()
{
   if (hudSlot68())
   {
      if (mtrState == 2)
         return 8;
      if (mtrState == 4)
         return 7;
      return 0;
   }
   return 1;
}

// 0x518650 (GUESS 0.2: the four little marks around a selected contact's box; a blinking animation driven by the time t; not a member in retail:
// the sfc arrives in eax and the contact in edx, the size mode in ecx)
void drawTicks(GFXSurface *sfc, const RadarBlip *b, int mode, RectI box, float t)
{
   box.upperL.x -= 2;
   box.upperL.y -= 2;
   box.lowerR.x += 2;
   box.lowerR.y += 2;
   int color = ((b->type >> 27) & 3) + 0xf0;
   if (mode == 1)
   {
      int sel = (int)(t * 20.0f) % 5;
      switch (sel)
      {
      case 0:
      {
         {
            Point2I a;
            a.set(box.upperL.x, box.upperL.y);
            Point2I b;
            b.set(box.upperL.x+1, box.upperL.y);
            sfc->drawLine2d(&a, &b, color);
         }
         {
            Point2I a;
            a.set(box.upperL.x+2, box.upperL.y);
            Point2I b;
            b.set(box.upperL.x+3, box.upperL.y);
            sfc->drawLine2d(&a, &b, color);
         }
         {
            Point2I a;
            a.set(box.lowerR.x, box.lowerR.y);
            Point2I b;
            b.set(box.lowerR.x-1, box.lowerR.y);
            sfc->drawLine2d(&a, &b, color);
         }
         {
            Point2I a;
            a.set(box.lowerR.x-3, box.lowerR.y);
            Point2I b;
            b.set(box.lowerR.x-2, box.lowerR.y);
            sfc->drawLine2d(&a, &b, color);
         }
         break;
      }
      case 1:
      {
         {
            Point2I a;
            a.set(box.upperL.x+2, box.upperL.y);
            Point2I b;
            b.set(box.upperL.x+3, box.upperL.y);
            sfc->drawLine2d(&a, &b, color);
         }
         {
            Point2I a;
            a.set(box.upperL.x+4, box.upperL.y);
            Point2I b;
            b.set(box.upperL.x+5, box.upperL.y);
            sfc->drawLine2d(&a, &b, color);
         }
         {
            Point2I a;
            a.set(box.lowerR.x-3, box.lowerR.y);
            Point2I b;
            b.set(box.lowerR.x-2, box.lowerR.y);
            sfc->drawLine2d(&a, &b, color);
         }
         {
            Point2I a;
            a.set(box.lowerR.x-5, box.lowerR.y);
            Point2I b;
            b.set(box.lowerR.x-4, box.lowerR.y);
            sfc->drawLine2d(&a, &b, color);
         }
         break;
      }
      case 2:
      {
         {
            Point2I a;
            a.set(box.upperL.x+4, box.upperL.y);
            Point2I b;
            b.set(box.upperL.x+5, box.upperL.y);
            sfc->drawLine2d(&a, &b, color);
         }
         {
            Point2I a;
            a.set(box.lowerR.x, box.lowerR.y-4);
            Point2I b;
            b.set(box.lowerR.x, box.lowerR.y-3);
            sfc->drawLine2d(&a, &b, color);
         }
         {
            Point2I a;
            a.set(box.lowerR.x-5, box.lowerR.y);
            Point2I b;
            b.set(box.lowerR.x-4, box.lowerR.y);
            sfc->drawLine2d(&a, &b, color);
         }
         {
            Point2I a;
            a.set(box.upperL.x, box.upperL.y+3);
            Point2I b;
            b.set(box.upperL.x, box.upperL.y+4);
            sfc->drawLine2d(&a, &b, color);
         }
         break;
      }
      case 3:
      {
         {
            Point2I a;
            a.set(box.lowerR.x, box.lowerR.y-4);
            Point2I b;
            b.set(box.lowerR.x, box.lowerR.y-3);
            sfc->drawLine2d(&a, &b, color);
         }
         {
            Point2I a;
            a.set(box.lowerR.x, box.lowerR.y-2);
            Point2I b;
            b.set(box.lowerR.x, box.lowerR.y-1);
            sfc->drawLine2d(&a, &b, color);
         }
         {
            Point2I a;
            a.set(box.upperL.x, box.upperL.y+3);
            Point2I b;
            b.set(box.upperL.x, box.upperL.y+4);
            sfc->drawLine2d(&a, &b, color);
         }
         {
            Point2I a;
            a.set(box.upperL.x, box.upperL.y+1);
            Point2I b;
            b.set(box.upperL.x, box.upperL.y+2);
            sfc->drawLine2d(&a, &b, color);
         }
         break;
      }
      case 4:
      {
         {
            Point2I a;
            a.set(box.lowerR.x, box.lowerR.y-2);
            Point2I b;
            b.set(box.lowerR.x, box.lowerR.y-1);
            sfc->drawLine2d(&a, &b, color);
         }
         {
            Point2I a;
            a.set(box.upperL.x, box.upperL.y);
            Point2I b;
            b.set(box.upperL.x+1, box.upperL.y);
            sfc->drawLine2d(&a, &b, color);
         }
         {
            Point2I a;
            a.set(box.upperL.x, box.upperL.y+1);
            Point2I b;
            b.set(box.upperL.x, box.upperL.y+2);
            sfc->drawLine2d(&a, &b, color);
         }
         {
            Point2I a;
            a.set(box.lowerR.x-3, box.lowerR.y);
            Point2I b;
            b.set(box.lowerR.x-2, box.lowerR.y);
            sfc->drawLine2d(&a, &b, color);
         }
         break;
      }
      }
   }
   else
   {
      int sel = (int)(t * 10.0f) % 2;
      switch (sel)
      {
      case 0:
      {
         {
            Point2I a;
            a.set(box.upperL.x, box.upperL.y);
            Point2I b;
            b.set(box.lowerR.x-1, box.upperL.y);
            sfc->drawLine2d(&a, &b, color);
         }
         {
            Point2I a;
            a.set(box.upperL.x+1, box.lowerR.y);
            Point2I b;
            b.set(box.lowerR.x, box.lowerR.y);
            sfc->drawLine2d(&a, &b, color);
         }
         break;
      }
      case 1:
      {
         {
            Point2I a;
            a.set(box.upperL.x, box.upperL.y+1);
            Point2I b;
            b.set(box.upperL.x, box.lowerR.y);
            sfc->drawLine2d(&a, &b, color);
         }
         {
            Point2I a;
            a.set(box.lowerR.x, box.upperL.y);
            Point2I b;
            b.set(box.lowerR.x, box.lowerR.y-1);
            sfc->drawLine2d(&a, &b, color);
         }
         break;
      }
      }
   }
}

}; // namespace SimGui
