// Reconstruction (retail 1.000), Starsiege-only: private header of recon/program/code/hudComboBox*.cpp (SimGui::HudComboPopUp and
// SimGui::HudComboBox, the HUD skin of the drop-down list; retail 0x5134c0-0x5136af). Nothing else includes it. Names GUESSES (0.5).
// Layout evidence (retail ctors 0x5134c0 / 0x513504; brief work/briefs/SimGui_HudComboBox.md):
//   HudComboBox 776 B, base GuiComboBox (776 B, same size): the ctor only re-initialises members of the base: frameTag 0x29857,
//     activeLineColor 0xf6, hotLineColor 0xf5, idleLineColor 0xfb, activeFillColor/idleFillColor 0xf7 (+0x2e0..0x2f4), the SimpleText
//     font tags +0x1bc/+0x1c0 = 0x24a47 and +0x2d8 textVPosDelta = 0.
//   HudComboPopUp 472 B (0x1d8), base GuiComboPopUp (same size): ctor sets pbaTag 0x2983d, bitmapTag 0x27195, lineColor 0xf6,
//     fillColor 0xf7. Its destructor 0x513650 (slot 7, in this file) unlocks frameBmp +0x1d0, then ~Control.
//   HudComboBox::createPopUp (slot 66, 0x513578) news a HudComboPopUp(this) (operator new 0x448474, size 0x1d8).
#ifndef _HUDCOMBOBOX_P_H_
#define _HUDCOMBOBOX_P_H_

#include "guiCombo_p.h"

namespace SimGui
{

class HudComboPopUp : public GuiComboPopUp
{
private:
   typedef GuiComboPopUp Parent;
public:
   HudComboPopUp(GuiComboBox *_parentCb);                    // 0x5134c0
   // slot 7 (0x513650, 70 B): the implicit destructor, emitted as a communal of hudComboBox.cpp (none is declared: an explicit one stores the vptrs)
};

class HudComboBox : public GuiComboBox
{
private:
   typedef GuiComboBox Parent;
public:
   HudComboBox();                                            // 0x513504
   DECLARE_PERSISTENT(HudComboBox);                          // slot 5, 0x4c5cc4 (its own persist tag, in the GUI persist-tag file; retail vtable 0x6ddcdc)
   virtual GuiComboPopUp *createPopUp();                     // slot 66, 0x513578 (GUESS name)
};

};

#endif
