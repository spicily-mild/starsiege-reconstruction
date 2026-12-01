// Reconstruction (retail 1.000): SimGui::GuiPaletteCtrl, 0x4e12e4-0x4e1454 (Tribes: FearGui::FGPaletteCtrl, tribes/program/code/FearGuiPaletteCtrl.cpp).
// Bounds (evidence): 0x4e12e4 follows the swapped simGuiPreviewWin_p2 (ends 0x4e12e4) and is vtable 0x6d4c64 slot 44 (onWake). The
// file's code is onWake and three static helpers (0x4e1334 setCanvasPalette, 0x4e13ac, 0x4e1404). 0x4e1454 is the constructor of
// SimGui::GuiListLabel (SimpleText base, vtable 0x6d7450): the next file. Data 0x6d737c-0x6d7441: the 22-entry colour table (176 B),
// ".sae" (default-argument literal of simAction.h, C38), "GUI::NoPalTrans". Back-port: Tribes has only loadPalette (commented out);
// retail overrides onWake instead and the commented-out colour patch lives in the helpers. Names are GUESSES.
#include "simAction.h"
#include "FearGuiPaletteCtrl_p.h"
#include "simGame.h"
#include "simWorld.h"
#include "console.h"

namespace SimGui
{

// 0x4e12e4 (slot 44)
void GuiPaletteCtrl::onWake()
{
   if (root)
   {
      hPal = SimResource::loadByTag(manager, palTag, true);
      ::setCanvasPalette(root, hPal);
   }
}

};

struct PalFix { int index; PALETTEENTRY color; };

static PalFix palFix[22] = {
   {0xec, {0xff, 0xf4, 0x88, 0}}, {0xed, {0xe1, 0xc1, 0, 0}}, {0xee, {0xa5, 0x86, 0, 0}}, {0xef, {0x67, 0x4d, 0x07, 0}},
   {0xf0, {0x42, 0x36, 0x04, 0}}, {0xf1, {0x87, 0x87, 0x87, 0}}, {0xf2, {0x5d, 0x5d, 0x5d, 0}}, {0xf3, {0x46, 0x46, 0x46, 0}},
   {0xf4, {0, 0, 0, 0}}, {0xf5, {0x1e, 0xac, 0, 0}}, {0xf6, {0x1a, 0x92, 0, 0}}, {0xf7, {0x18, 0x30, 0x3f, 0}},
   {0xf8, {0, 0x28, 0x54, 0}}, {0xf9, {0x11, 0x22, 0x2d, 0}}, {0xfa, {0, 0x4f, 0x9e, 0}}, {0xfb, {0, 0x39, 0x77, 0}},
   {0xeb, {0xff, 0, 0, 0}}, {0xea, {0xff, 0, 0xff, 0}}, {0xe9, {0, 0, 0xff, 0}}, {0xe8, {0xff, 0xff, 0, 0}},
   {0xfc, {0xc0, 0xc0, 0xc0, 0}}, {0xfd, {0x80, 0x80, 0x80, 0}}
};

void fixBlack(Resource<GFXPalette> &pal);
void setShellColors(Resource<GFXPalette> &pal);

// 0x4e1334
void setCanvasPalette(SimGui::Canvas *canvas, Resource<GFXPalette> &pal)
{
   if (canvas && (GFXPalette *)pal)
   {
      setShellColors(pal);
      fixBlack(pal);
      canvas->surfaceChanged();   // vtable slot 142 (0x238) = Canvas::surfaceChanged 0x5b6958
      if (Console->getBoolVariable("GUI::NoPalTrans", false))
         SimGame::get()->getWorld()->setPalette(pal, -1);
      else
         SimGame::get()->getWorld()->setPalette(pal, 0);
   }
}

// 0x4e13ac
void fixBlack(Resource<GFXPalette> &pal)
{
   if ((GFXPalette *)pal)
   {
      for (int i = 1; i < 0xfe; i++)
      {
         if (pal->palette[0].color[i].peRed < 1 && pal->palette[0].color[i].peGreen < 1 && pal->palette[0].color[i].peBlue < 1)
         {
            pal->palette[0].color[i].peRed = 1;
            pal->palette[0].color[i].peGreen = 1;
            pal->palette[0].color[i].peBlue = 1;
         }
      }
   }
}

// 0x4e1404
void setShellColors(Resource<GFXPalette> &pal)
{
   if ((bool)pal)
   {
      int i = 0;
      PalFix *e = palFix;
      for (; i < 22; i++, e++)
      {
         int idx = e->index;
         GFXPalette *gp = pal.operator->();
         gp->palette[0].color[idx].peRed = e->color.peRed;
         gp->palette[0].color[idx].peGreen = e->color.peGreen;
         gp->palette[0].color[idx].peBlue = e->color.peBlue;
      }
   }
}
