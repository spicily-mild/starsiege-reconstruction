// Reconstruction (retail 1.000): SimGui::GuiPaletteCtrl, 0x4e12e4-0x4e1334 (part 1 of FearGuiPaletteCtrl.cpp: onWake only) (Tribes: FearGui::FGPaletteCtrl, tribes/program/code/FearGuiPaletteCtrl.cpp).
// Bounds (evidence): 0x4e12e4 follows the swapped simGuiPreviewWin_p2 (ends 0x4e12e4) and is vtable 0x6d4c64 slot 44 (onWake). The
// file's code is onWake and three static helpers (0x4e1334 setCanvasPalette, 0x4e13ac, 0x4e1404). 0x4e1454 is the constructor of
// SimGui::GuiListLabel (SimpleText base, vtable 0x6d7450): the next file. Data 0x6d737c-0x6d7441: the 22-entry colour table (176 B),
// ".sae" (default-argument literal of simAction.h, C38), "GUI::NoPalTrans". Back-port: Tribes has only loadPalette (commented out);
// retail overrides onWake instead and the commented-out colour patch lives in the helpers. Names are GUESSES.
#include "FearGuiPaletteCtrl_p.h"
#include "simGame.h"
#include "simWorld.h"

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
