// Reconstruction (retail 1.000, Starsiege-only; class run `prefpopw15` 2026-12-05). Private header of hudDlgPref_w15*.cpp: the declarations onAdd 0x528acc and
// slot 65 0x529014 of SimGui::HudDlgPrefPopUp need on top of hudDlgPref.h (never edited here). Sources run (sources.py HudComboBox HudButton GuiScrollCtrl GuiSlider):
// HudComboBox: hudComboBox_p.h (ctor 0x513504); GuiSlider: guiSlider_p.h; GuiScrollCtrl: simGuiFancyList.h (via guiCombo_p.h); only HudButton had no header
// (a stand-in lives in guiPersTags_p.h, the combined view, not includable): declared here, retail RTTI 0x4ca0f0 = 740 B = 0x2e4, base SimpleText, ctor 0x50a548.
#ifndef _HUDDLGPREF_W15_P_H_
#define _HUDDLGPREF_W15_P_H_

#include "hudDlgPref.h"
#include "hudComboBox_p.h"
#include "guiSlider_p.h"

namespace SimGui
{

// retail RTTI 0x4ca0f0, 740 B, base SimpleText, no member entries (only the bool at +0x2e0 of the real file simGuiHudButton.cpp; layout as guiPersTags_p.h)
class HudButton : public SimpleText
{
public:
   bool produce3DMouseEvents;   // +0x2e0
   HudButton();                 // 0x50a548
};

// One slider row of the retail table at 0x6c4524 (20 B x 8, another file's data: the options pages' sliders; onAdd walks it): the tag of the label text, the
// console variable and three floats. GUESS names (0.3). onAdd calls GuiSlider::setRange(var, f0, f1, f2) (the pushes read the entry's first float first); values are 0 .5 1 for the volumes, .7 1 2 for the gamma.
struct HudSliderRow
{
   Int32 tag;
   const char *var;
   float f0, f1, f2;
};
extern HudSliderRow hudSliderRows[8];   // 0x6c4524

};

#endif
