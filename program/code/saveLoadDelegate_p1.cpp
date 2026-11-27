// Reconstruction (retail 1.000), Starsiege-only: SimGui::SaveLoadDelegate, part 1 of saveLoadDelegate.cpp: retail 0x541988-0x541aa0. onNewContentControl, onAdd; data 0x6e62c7-0x6e62e0.
// Cut out of the whole-file draft saveLoadDelegate.cpp (bounds, layout and names there and in saveLoadDelegate_p.h). The constructor
// 0x541950 (it emits the vtable, C30), setPage 0x541aa0 and getFileName 0x541c34 (stop rule, see the draft) stay in the draft.
#include "simAction.h"          // for their literals only: retail _DATA starts 0x6e62b8 with ".sae" ".dtb" ".dtf" (C38), then this part's literals
#include "grdBlock.h"
#include "grdFile.h"
#include "saveLoadDelegate_p.h"

namespace SimGui
{

// 0x541988 (slot 29): choose the page from $Gui::LoadGame, fill the lists, focus the name edit (save) or select the first file (load)
void SaveLoadDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   if (Console->getBoolVariable("$Gui::LoadGame", false))
      setPage(1);
   else
      setPage(0);
   showInfo(0);
   refreshFileList();
   canvas->rebuildTabList();
   Control *content = canvas->getContentControl();
   if (page == 0 && gSaveGame.flag16f0)
   {
      showInfo(&gSaveGame);
      Control *edit = content->findControlWithTag(0x23356);
      canvas->makeFirstResponder(edit);
   }
   if (page == 1)
   {
      GuiTextList *list = dynamic_cast<GuiTextList *>(content->findControlWithTag(0x23355));
      if (list->getNumEntries() != 0)
      {
         list->setSelected(0);
         selectionChanged();
      }
   }
}

// 0x541a64 (slot 13)
bool SaveLoadDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   return true;
}


};
