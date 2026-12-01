// Reconstruction (retail 1.000): SimGui::GuiPaletteCtrl, 0x4e1404-0x4e1454 (part 2 of FearGuiPaletteCtrl.cpp: setShellColors and its 176 B colour table at 0x6d737c; no simAction.h here: its .sae literal follows the table) (Tribes: FearGui::FGPaletteCtrl, tribes/program/code/FearGuiPaletteCtrl.cpp).
// Bounds (evidence): 0x4e12e4 follows the swapped simGuiPreviewWin_p2 (ends 0x4e12e4) and is vtable 0x6d4c64 slot 44 (onWake). The
// file's code is onWake and three static helpers (0x4e1334 setCanvasPalette, 0x4e13ac, 0x4e1404). 0x4e1454 is the constructor of
// SimGui::GuiListLabel (SimpleText base, vtable 0x6d7450): the next file. Data 0x6d737c-0x6d7441: the 22-entry colour table (176 B),
// ".sae" (default-argument literal of simAction.h, C38), "GUI::NoPalTrans". Back-port: Tribes has only loadPalette (commented out);
// retail overrides onWake instead and the commented-out colour patch lives in the helpers. Names are GUESSES.
#include "FearGuiPaletteCtrl_p.h"

struct PalFix { int index; PALETTEENTRY color; };

static PalFix palFix[22] = {
   {0xec, {0xff, 0xf4, 0x88, 0}}, {0xed, {0xe1, 0xc1, 0, 0}}, {0xee, {0xa5, 0x86, 0, 0}}, {0xef, {0x67, 0x4d, 0x07, 0}},
   {0xf0, {0x42, 0x36, 0x04, 0}}, {0xf1, {0x87, 0x87, 0x87, 0}}, {0xf2, {0x5d, 0x5d, 0x5d, 0}}, {0xf3, {0x46, 0x46, 0x46, 0}},
   {0xf4, {0, 0, 0, 0}}, {0xf5, {0x1e, 0xac, 0, 0}}, {0xf6, {0x1a, 0x92, 0, 0}}, {0xf7, {0x18, 0x30, 0x3f, 0}},
   {0xf8, {0, 0x28, 0x54, 0}}, {0xf9, {0x11, 0x22, 0x2d, 0}}, {0xfa, {0, 0x4f, 0x9e, 0}}, {0xfb, {0, 0x39, 0x77, 0}},
   {0xeb, {0xff, 0, 0, 0}}, {0xea, {0xff, 0, 0xff, 0}}, {0xe9, {0, 0, 0xff, 0}}, {0xe8, {0xff, 0xff, 0, 0}},
   {0xfc, {0xc0, 0xc0, 0xc0, 0}}, {0xfd, {0x80, 0x80, 0x80, 0}}
};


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
