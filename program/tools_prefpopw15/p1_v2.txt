// Reconstruction (retail 1.000, Starsiege-only; class run `prefpopw15` 2026-12-05). Part 1 of hudDlgPref_w15.cpp: SimGui::HudDlgPrefPopUp::onAdd 0x528acc (slot 13, 940 B).
// BOUNDS (evidence): the 1999 file is the Pref file of the dlgchat run, retail 0x528890-0x529684 (its report: ctor 0x528984, onAdd, onWake 0x528e78, slot 67 0x528e8c,
// onRemove 0x528fd0, slot 65 0x529014, list filler 0x52958c, empty inline HudPrefSet ctor 0x529628, eleven Responder thunks 0x52962c-0x52967c). Checked again here:
// the vtable 0x6dfb20 users are the constructor only; the Responder vtable 0x6dfc38 holds the eleven thunks; the next function 0x529684 is HudDlgObjectives' constructor
// (simGuiHudDlgObjectives.cpp). Literals of this file: ".dtb .dtf .sae" 0x6df9d0, then "$Gui::NoAutoCreate" 0x6df9df (this function), "$client::InputConfig" ...
// onAdd copies HudDlgObjectives::onAdd's scroll-pane pattern (simGuiHudDlgObjectives.cpp 0x5297b4): GuiScrollCtrl 612 B (ctor 0x4deb00) and an ActiveCtrl pane, then a
// title line (SimpleText ctor 0x5c0924), a HudComboBox (0x308 B, tag 0x1fc71 = the key-map list, message 0x1fc71), a HudButton (0x2e4 B, tag 0x1fc63), and eight rows
// of (SimpleText label, GuiSlider) taken from the table at 0x6c4524 (HudSliderRow, another file's data). Names GUESSES (0.2-0.3), see hudDlgPref_w15_p.h.
#include <g_surfac.h>
#include "simGuiCanvas.h"
#include "hudDlgPref_w15_p.h"
#include "simTagDictionary.h"
#include "console.h"
#include "simAction.h"   // ".sae" (C38)
#include "grdBlock.h"    // ".dtb"
#include "grdFile.h"     // ".dtf"

namespace SimGui
{

// 0x528acc (slot 13)
bool HudDlgPrefPopUp::onAdd()
{
   if (!HudTitleWin::onAdd())
      return false;
   prefSets[0].pos.set(prefSets[0].margin, titleHeight(0) + prefSets[0].margin);
   prefSets[0].size.set(sets[0].size.x - prefSets[0].margin * 2, (sets[0].size.y - titleHeight(0)) - prefSets[0].margin * 2);
   prefSets[1].pos.set(prefSets[1].margin, titleHeight(1) + prefSets[1].margin);
   prefSets[1].size.set(sets[1].size.x - prefSets[1].margin * 2, (sets[1].size.y - titleHeight(1)) - prefSets[1].margin * 2);
   if (Console->getBoolVariable("$Gui::NoAutoCreate", false))
   {
      hudSlot65(hudMode);
      hudSlot63(hudScale);
      return true;
   }
   scroll = new GuiScrollCtrl;
   ((GuiScrollCtrl *) scroll)->willFirstRespond = true;
   ((GuiScrollCtrl *) scroll)->pbaTag = 0x2981c;
   ((GuiScrollCtrl *) scroll)->forceVScrollBar = 0;
   ((GuiScrollCtrl *) scroll)->forceHScrollBar = 1;
   manager->addObject(scroll);
   addObject(scroll);
   content = new ActiveCtrl;
   manager->addObject(content);
   scroll->addObject(content);
   SimpleText *label = new SimpleText;
   manager->addObject(label);
   content->addObject(label);
   label->setText(SimTagDictionary::getString(0x1ff0b));
   HudComboBox *combo = new HudComboBox;
   manager->addObject(combo);
   content->addObject(combo);
   combo->setTag(0x1fc71);
   combo->message = 0x1fc71;
   HudButton *button = new HudButton;
   manager->addObject(button);
   content->addObject(button);
   button->setTag(0x1fc63);
   button->message = 0x1fc63;
   button->setText(SimTagDictionary::getString(0x1fc63));
   for (int i = 0; i < 8; i++)
   {
      label = new SimpleText;
      GuiSlider *slider = new GuiSlider;
      manager->addObject(label);
      manager->addObject(slider);
      content->addObject(label);
      content->addObject(slider);
      slider->loadBitmaps(0x29823);
      slider->setRange(hudSliderRows[i].var, hudSliderRows[i].f0, hudSliderRows[i].f1, hudSliderRows[i].f2);
      slider->tickColor = 0xf5;
      label->setText(SimTagDictionary::getString(hudSliderRows[i].tag));
   }
   hudSlot65(hudMode);
   hudSlot63(hudScale);
   return true;
}

};
