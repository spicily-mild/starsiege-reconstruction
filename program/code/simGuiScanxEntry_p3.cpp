// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiScanxEntry, part 3 of simGuiScanxEntry.cpp: retail 0x501aec-0x501ca0 (onAdd .. write, 5 functions; no literals).
// File bounds and layout: simGuiScanxEntry.cpp, guiScanxEntry_p.h.
#include "guiScanxEntry_p.h"
#include "darkstar.strings.h"
#include "editor.strings.h"

namespace SimGui
{

// 0x501aec (slot 13)
bool GuiScanxEntry::onAdd()
{
   if (!Parent::onAdd())
      return false;
   setFont(fontTag);
   frame = SimResource::loadByTag(manager, 0x2713a, true);
   return true;
}

// 0x501b3c (slot 52)
void GuiScanxEntry::onAction()
{
   pressed = true;
   messageSiblings(0x1fbdd);
   Parent::onAction();
}

// 0x501b5c (slot 11)
void GuiScanxEntry::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(IDITG_FONTNAME_TAG, NULL, NULL, NULL, fontTag);
   insp->read(IDITG_LINE_SPACING, lineSpacing);
   setFont(fontTag);
}

// 0x501bcc (slot 12)
void GuiScanxEntry::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(IDITG_FONTNAME_TAG, true, IDRES_BEG_GUI_FNT, IDRES_END_GUI_FNT, (Int32) fontTag);
   insp->write(IDITG_LINE_SPACING, lineSpacing);
}

// 0x501c44 (slot 1)
Persistent::Base::Error GuiScanxEntry::write( StreamIO &sio, int version, int user )
{
   sio.write(fontTag);
   sio.write(lineSpacing);
   return Parent::write(sio, version, user);
}

};
