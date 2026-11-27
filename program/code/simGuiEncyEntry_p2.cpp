// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiEncyEntry, part 2 of simGuiEncyEntry.cpp: retail 0x500eb4-0x5010b8 (onAdd .. read, 6 functions;
// no literals). read 0x501068 is the code of the swapped twin recon/twins/int/code/PaletteCtrl_501068.cpp (drop that swaps line when this part goes in).
// File bounds, layout and names (all GUESSES 0.3): simGuiEncyEntry.cpp, guiEncyEntry_p.h.
#include "guiEncyEntry_p.h"
#include "darkstar.strings.h"
#include "editor.strings.h"

namespace SimGui
{

// 0x500eb4 (slot 13)
bool GuiEncyEntry::onAdd()
{
   if (!Parent::onAdd())
      return false;
   setFont(fontTag);
   frame = SimResource::loadByTag(manager, 0x2713a, true);
   return true;
}

// 0x500f04 (slot 52)
void GuiEncyEntry::onAction()
{
   pressed = true;
   messageSiblings(0x1fbdd);
   Parent::onAction();
}

// 0x500f24 (slot 11)
void GuiEncyEntry::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(IDITG_FONTNAME_TAG, NULL, NULL, NULL, fontTag);
   insp->read(IDITG_LINE_SPACING, lineSpacing);
   setFont(fontTag);
}

// 0x500f94 (slot 12)
void GuiEncyEntry::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(IDITG_FONTNAME_TAG, true, IDRES_BEG_GUI_FNT, IDRES_END_GUI_FNT, (Int32) fontTag);
   insp->write(IDITG_LINE_SPACING, lineSpacing);
}

// 0x50100c (slot 1)
Persistent::Base::Error GuiEncyEntry::write( StreamIO &sio, int version, int user )
{
   sio.write(fontTag);
   sio.write(lineSpacing);
   return Parent::write(sio, version, user);
}

// 0x501068 (slot 0), twin recon/twins/int/code/PaletteCtrl_501068.cpp
Persistent::Base::Error GuiEncyEntry::read( StreamIO &sio, int version, int user )
{
   sio.read(&fontTag);
   sio.read(&lineSpacing);
   return Parent::read(sio, version, user);
}

};
