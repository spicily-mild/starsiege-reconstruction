// Reconstruction (partial file p2 of hudPalModCtrl.cpp, retail 1.000 0x50bf9c-0x50c0bc: sub_50bf9c, onAction, onRender). See hudPalModCtrl.cpp for the bounds and evidence.
#include "hudMeterCheckBox_p.h"
#include "simGame.h"
#include "simWorld.h"
#include <g_pal.h>

namespace SimGui
{

// 0x50bf9c (GUESS 0.2; no caller found): palette entries 0xec-0xfb to a grey ramp 14, 28, 42 ...
void HudPalModCtrl::sub_50bf9c()
{
   Resource<GFXPalette> pal = SimGame::get()->getWorld(SimGame::CLIENT)->getPalette();
   if ((bool) pal)
   {
      unsigned char step = 14;
      unsigned char v = step;
      for (int i = 0xec; i < 0xfc; i++)
      {
         pal->palette[0].color[i].peRed = v;
         pal->palette[0].color[i].peGreen = v;
         pal->palette[0].color[i].peBlue = v;
         v += step;
      }
      SimGame::get()->getWorld(SimGame::CLIENT)->setPalette(pal, -1);
      pal->notePaletteChanged();
   }
}

// 0x50c040 (slot 52): the next palette mode
void HudPalModCtrl::onAction()
{
   setPalMode(palMode + 1);
}

// 0x50c050 (slot 30): the text, in the font of the state (0x1ad set: the second font)
void HudPalModCtrl::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   Resource<GFXFont> *res;
   if (stateOver)
      res = &sets[hudMode].bitmap;   // 169th: cast dropped, the member is Resource<GFXFont> (pertag8_xt)
   else
      res = &sets[hudMode].font;
   GFXFont *font = *res;
   if (font)
      sfc->drawText_p(font, &offset, text);
}

}
