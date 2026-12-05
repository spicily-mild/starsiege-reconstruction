// Reconstruction (partial file of the HudMtrRadar file, retail 1.000 0x515d70-0x5162ac; makeWedge added 183rd). Cut from recon/program/code/simGuiHudRadar.cpp (the work draft with the evidence).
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

// 0x515d70 (GUESS 0.2: the corners of the view wedge for the spread and heading angles; cached by the angles and the size mode)
void HudMtrRadar::makeWedge(float spread, float heading)
{
   if (wedgeB != spread || wedgeA != heading || wedgeMode != hudMode)
   {
      wedgeB = spread;
      wedgeA = heading;
      Point2F o;
      wedgeMode = hudMode;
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

}; // namespace SimGui
