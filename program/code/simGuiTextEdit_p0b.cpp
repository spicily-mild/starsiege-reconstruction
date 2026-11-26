// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTextEdit, part p0b of simGuiTextEdit.cpp: retail 0x4e2ae0-0x4e2c37 (onAdd, loadBitmaps).
// The 11 eight-byte thunks 0x4e2c38-0x4e2c8f belong to the class vtables (C30). loadBitmaps is the same shape as GuiTabCtrl::loadTabBitmaps
// (guiTabCtrl.cpp 0x4f3a20). Names GUESSES (0.3) unless guiTextEdit_p.h says.
#include <string.h>
#include "guiTextEdit_p.h"

namespace SimGui
{

// 0x4e2ae0 (slot 13)
bool GuiTextEdit::onAdd()
{
   if (!Parent::onAdd())
      return false;
   loadBitmaps(0x2981b);
   cursorColor = 0xec;
   highlightColor = 0xee;
   hFontEmpty = SimResource::loadByTag(manager, 0x251e2, true);
   return true;
}

// 0x4e2b44
void GuiTextEdit::loadBitmaps(Int32 tag)
{
   if (manager)
   {
      ResourceManager *res = SimResource::get(manager);
      if (res)
      {
         const char *name = SimTagDictionary::getString(manager, tag);
         frameBma = res->load(name, true);
         for (int i = 0; i < 3; i++)
            frameBma->getBitmap(i)->attribute |= 1;
         extent.y = frameBma->getBitmap(0)->height;
      }
   }
}

};
