// Reconstruction (retail 1.000), Starsiege-only: SimGui::HudComboPopUp and SimGui::HudComboBox (the HUD skin of GuiComboBox), retail
// 0x5134c0-0x5136af. Layout: hudComboBox_p.h. Names GUESSES (0.5).
// Bounds (evidence): start 0x5134c0 = ctor of HudComboPopUp (vtable user 0x6dde44); 0x5134a0-0x5134bf are 8-byte Responder thunks of the previous
//   file (Vector<Icon> instance run of simGuiHudBase). Inside: ctor HudComboBox 0x513504 (vtable 0x6ddcdc), createPopUp 0x513578, ten Responder
//   thunks 0x5135a0-0x5135ef, a type-descriptor block 0x5135f0 (HudComboPopUp, refers to the dtor 0x513650), the destructor of
//   HudComboPopUp 0x513650, three Responder thunks 0x513698-0x5136af. End 0x5136b0: header helper set of helperSet_5136b0.cpp (swapped).
//   HudComboBox's own destructor and type descriptor (0x4cb10c / 0x4ca4e0) lie in another file.
#include <string.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "hudComboBox_p.h"

namespace SimGui
{

// 0x5134c0
HudComboPopUp::HudComboPopUp(GuiComboBox *_parentCb) : GuiComboPopUp(_parentCb)
{
   pbaTag = 0x2983d;
   bitmapTag = 0x27195;
   fillColor = 0xf7;
   lineColor = 0xf6;
}

// 0x513504
HudComboBox::HudComboBox()
{
   frameTag = 0x29857;
   activeLineColor = 0xf6;
   hotLineColor = 0xf5;
   idleLineColor = 0xfb;
   activeFillColor = 0xf7;
   idleFillColor = 0xf7;
   fontNameTag = 0x24a47;
   fontNameTagHL = 0x24a47;
   textVPosDelta = 0;
}

// 0x513578 (slot 66)
GuiComboPopUp *HudComboBox::createPopUp()
{
   return new HudComboPopUp(this);
}


};

// NOT WORKED / stop rule: the implicit destructor of HudComboPopUp (0x513650, 70 B), the ten Responder thunks of HudComboBox (0x5135a0-0x5135ef),
// the type-descriptor block 0x5135f0 and the three PopUp thunks 0x513698-0x5136af are not emitted by this class model (the vtables of both
// classes are emitted as communals, but an inline or implicit destructor is not emitted, and an explicit one (saved:
// tools_combobox/v2_explicit_dtor.txt) stores the vtable pointers and tests the Resource twice (82 B instead of 70). The same holds for the
// sibling simGuiCombo.cpp (its thunks, TDs and destructors 0x4dd774/0x4dd624 are not written either).
