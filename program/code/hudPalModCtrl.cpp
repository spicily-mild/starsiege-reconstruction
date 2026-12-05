// Reconstruction (retail 1.000 0x50bdd0-0x50c118, Starsiege-only class SimGui::HudPalModCtrl, RTTI 636 B; the file name hudPalModCtrl.cpp is a
// GUESS 0.3). Names are GUESSES, see include/hudMeterCheckBox_p.h. The queue called this class's constructor HudPopList (simGuiHud.h) and
// HudPalModCtrl (mapViewDelegate_p.h, playDelegate_p1.cpp): retail's RTTI (tables/rtti_classes_retail.csv: 0x4ca334 SimGui::HudPalModCtrl,
// 636 B, vtable 0x6dd358) says HudPalModCtrl, so simGuiHud.h's HudPopList is the wrong name (a guess 0.2 there).
//
// FILE BOUNDS (evidence, metercheckbo 2026-12-01):
//  * start 0x50bdd0 = this class's constructor, the first and only user of vtable 0x6dd358 and of the Responder vtable 0x6dd46c. The ten 8-byte
//    Responder thunks 0x50bd80-0x50bdc8 before it (this+-0x6c, ending with 0x50bdc8 -> 0x50c528) belong to HudMeterCheckBox (vtable 0x6dd140),
//    the file before; HudMeterCheckBox's own data (vtables 0x6dd02c-0x6dd184) lies before this file's data (0x6dd184).
//  * contents: ctor 0x50bdd0, onAdd 0x50be2c (slot 13), setPalMode 0x50be7c, sub_50bf9c, onAction 0x50c040 (slot 52), onRender 0x50c050 (slot 30),
//    the two inline virtuals 0x50c0bc/0x50c0c0, the Responder thunks 0x50c0c8-0x50c110 (nine, the GUI class end marker). 0x50c118 is the next
//    class's constructor (vtable 0x6dd...: HudSimpleText's file, simGuiHud.h).
//  * data 0x6dd184-0x6dd34c: the two palette tables setPalMode reads (8 base entries, then 8 modes x 6 entries of {palette index, r, g, b, 0}),
//    then ".sae" (simAction.h literal, C38) and the vtables 0x6dd358/0x6dd46c.
#include "simAction.h"         // for its literal only (C38)
#include "hudMeterCheckBox_p.h"
#include "simGame.h"
#include "simWorld.h"
#include <g_pal.h>

namespace SimGui
{

struct PalEntry
{
   Int32 index;
   unsigned char r, g, b, pad;
};

// 0x6dd184: the eight entries every mode sets (GUESS 0.2: colours of the pop-up's text and frame)
static PalEntry basePal[8] =
{
   { 0xf0, 0xff, 0xff, 0x00, 0 }, { 0xf1, 0x00, 0x00, 0xff, 0 }, { 0xf2, 0xff, 0x00, 0x00, 0 }, { 0xf3, 0x80, 0x00, 0x80, 0 },
   { 0xf9, 0x02, 0xfd, 0xde, 0 }, { 0xfa, 0xfd, 0x8c, 0x31, 0 }, { 0xfc, 0xc0, 0xc0, 0xc0, 0 }, { 0xfd, 0x80, 0x80, 0x80, 0 }
};


// 0x6dd1c4: per mode (0..7) the six entries that change
static PalEntry modePal[8][6] =
{
   { { 0xf4, 0x37, 0x97, 0x20, 0 }, { 0xf5, 0x2b, 0xc6, 0x07, 0 }, { 0xf6, 0x00, 0xfc, 0x20, 0 }, { 0xf7, 0x0a, 0x0a, 0x0a, 0 }, { 0xf8, 0xeb, 0xfa, 0x00, 0 }, { 0xfb, 0x80, 0x80, 0x80, 0 } },
   { { 0xf4, 0xd5, 0xb3, 0x0a, 0 }, { 0xf5, 0xff, 0xda, 0x23, 0 }, { 0xf6, 0xff, 0xf6, 0x00, 0 }, { 0xf7, 0x0a, 0x0a, 0x0a, 0 }, { 0xf8, 0xf0, 0x09, 0xf8, 0 }, { 0xfb, 0x80, 0x80, 0x80, 0 } },
   { { 0xf4, 0x08, 0x79, 0xe1, 0 }, { 0xf5, 0x00, 0xbb, 0xfc, 0 }, { 0xf6, 0x02, 0xd5, 0xfa, 0 }, { 0xf7, 0x0a, 0x0a, 0x0a, 0 }, { 0xf8, 0xff, 0xde, 0x00, 0 }, { 0xfb, 0x80, 0x80, 0x80, 0 } },
   { { 0xf4, 0xcd, 0x84, 0x04, 0 }, { 0xf5, 0xfc, 0x9e, 0x00, 0 }, { 0xf6, 0xfe, 0xc1, 0x06, 0 }, { 0xf7, 0x0a, 0x0a, 0x0a, 0 }, { 0xf8, 0x09, 0x9d, 0xd2, 0 }, { 0xfb, 0x80, 0x80, 0x80, 0 } },
   { { 0xf4, 0xb0, 0x2f, 0x2f, 0 }, { 0xf5, 0xdd, 0x2a, 0x2a, 0 }, { 0xf6, 0xff, 0xda, 0x23, 0 }, { 0xf7, 0x0a, 0x0a, 0x0a, 0 }, { 0xf8, 0xff, 0xda, 0x23, 0 }, { 0xfb, 0x80, 0x80, 0x80, 0 } },
   { { 0xf4, 0x4e, 0x45, 0x45, 0 }, { 0xf5, 0x74, 0x6b, 0x6b, 0 }, { 0xf6, 0x8b, 0x8b, 0x86, 0 }, { 0xf7, 0x0a, 0x0a, 0x0a, 0 }, { 0xf8, 0xf3, 0xed, 0xed, 0 }, { 0xfb, 0x20, 0x20, 0x20, 0 } },
   { { 0xf4, 0x80, 0x1b, 0x8c, 0 }, { 0xf5, 0xaf, 0x2c, 0xbe, 0 }, { 0xf6, 0xe5, 0x02, 0xff, 0 }, { 0xf7, 0x0a, 0x0a, 0x0a, 0 }, { 0xf8, 0xff, 0xd9, 0x20, 0 }, { 0xfb, 0x80, 0x80, 0x80, 0 } },
   { { 0xf4, 0x2f, 0x1e, 0xd5, 0 }, { 0xf5, 0xff, 0x37, 0x01, 0 }, { 0xf6, 0xad, 0xfb, 0x92, 0 }, { 0xf7, 0x0a, 0x0a, 0x0a, 0 }, { 0xf8, 0x00, 0xa2, 0xff, 0 }, { 0xfb, 0x80, 0x80, 0x80, 0 } }
};

// 0x50bdd0
HudPalModCtrl::HudPalModCtrl()
{
   active = true;
   palMode = 0;
   titleTag = 0x1fc04;
   sets[0].fontTag = 0x24a48;
   sets[0].bitmapTag = 0x24a46;
   sets[1].fontTag = 0x24a49;
   sets[1].bitmapTag = 0x24a47;
}

// 0x50be2c (slot 13): takes the id 0x27e and the palette mode saved in the HUD layout (object 0x27b)
bool HudPalModCtrl::onAdd()
{
   if (!Parent::onAdd())
      return false;
   manager->assignId(this, 0x27e);
   Hud::HudLayout *layout = (Hud::HudLayout *) manager->findObject(0x27b);
   int mode = layout ? layout->layoutFlags : 0;
   if (mode >= 8)
      mode = 0;
   palMode = mode;
   return true;
}

// 0x50be7c: sets the palette entries of mode `mode` in the world's palette (and saves the mode in the layout)
void HudPalModCtrl::setPalMode(int mode)
{
   if (mode >= 8)
      mode = 0;
   palMode = mode;
   Resource<GFXPalette> pal = SimGame::get()->getWorld(SimGame::CLIENT)->getPalette();
   if ((bool) pal)
   {
      for (int i = 0; i < 8; i++)
      {
         PalEntry *e = &basePal[i];
         int n = e->index;
         pal->palette[0].color[n].peRed = e->r;
         pal->palette[0].color[n].peGreen = e->g;
         pal->palette[0].color[n].peBlue = e->b;
      }
      for (int j = 0; j < 6; j++)
      {
         PalEntry *e = &modePal[palMode][j];
         int n = e->index;
         pal->palette[0].color[n].peRed = e->r;
         pal->palette[0].color[n].peGreen = e->g;
         pal->palette[0].color[n].peBlue = e->b;
      }
      SimGame::get()->getWorld(SimGame::CLIENT)->setPalette(pal, -1);
      pal->notePaletteChanged();
   }
   Hud::HudLayout *layout = (Hud::HudLayout *) manager->findObject(0x27b);
   if (layout)
      layout->layoutFlags = palMode;
}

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
