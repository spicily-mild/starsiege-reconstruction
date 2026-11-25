// Reconstruction (partial file of the HudMtrRadar file, retail 1.000 0x5157ac-0x515a6c). Cut from recon/program/code/simGuiHudRadar.cpp (the work draft with the evidence).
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

}; // namespace SimGui
