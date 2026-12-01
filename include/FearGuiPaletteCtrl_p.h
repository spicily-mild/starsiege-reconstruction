// Private header of FearGuiPaletteCtrl.cpp (retail 1.000): SimGui::GuiPaletteCtrl (Tribes: FearGui::FGPaletteCtrl).
// Layout evidence: RTTI 436 B = SimGui::PaletteCtrl (hPal at 0x1ac, palTag 0x1b0), no own members; vtable 0x6d4c64 overrides only
// slot 44 (onWake, 0x4e12e4). Constructor, TaggedClass and the rest are in other files, so this class declares no constructor here.
#ifndef _FEARGUIPALETTECTRL_P_H_
#define _FEARGUIPALETTECTRL_P_H_

#include "simGuiPaletteCtrl.h"
#include "simGuiCanvas.h"

namespace SimGui
{

class GuiPaletteCtrl : public PaletteCtrl
{
private:
   typedef PaletteCtrl Parent;

public:
   void onWake();
};

};

// 0x4e1334 (GUESS 0.4 name): sets the shell palette tweaks and loads the palette into the world (also called from spMainDelegate)
void setCanvasPalette(SimGui::Canvas *canvas, Resource<GFXPalette> &pal);

#endif
