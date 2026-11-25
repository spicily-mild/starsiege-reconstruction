// Reconstruction (partial file of the HudMtrRadar file, retail 1.000 0x5176e4-0x517874). Cut from recon/program/code/simGuiHudRadar.cpp (the work draft with the evidence).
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

}; // namespace SimGui
