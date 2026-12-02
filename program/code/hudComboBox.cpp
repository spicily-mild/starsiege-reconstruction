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

// Emitted by the compiler, nothing to write (2026-12-01, 146th; the run's note "not emitted by this class model" was wrong): the object holds
// them as communals and the linker lays them out after the code in the object's order, as retail has them: `@SimGui@HudComboBox@3$vsn` IS the
// block of ten Responder thunks (80 B, 0x5135a0; `$vsn` names the thunk block, not a vtable), `@$xt$20SimGui@HudComboPopUp` the type descriptor
// (96 B, 0x5135f0), the implicit destructor of HudComboPopUp (70 B, 0x513650) and `@SimGui@HudComboPopUp@3$vsn` its three thunks (24 B, 0x513698).
// What kept the file out was the order of GuiComboPopUp's three Responder overrides in guiCombo_p.h (main-vtable slots 51..53, quirk C88),
// shown by scripts/probes/multi_resolve.py: the main vtable and the thunk block gave each of the three names a different retail address.
// An explicit destructor is wrong here (82 B: it stores the vtable pointers; kept: tools_combobox/v2_explicit_dtor.txt).
