// Reconstruction (retail 1.000), Starsiege-only: SimGui::SaveLoadDelegate, part 2 of saveLoadDelegate.cpp: retail 0x541b90-0x541c34. refreshFileList; data 0x6e62e0-0x6e6300.
// Cut out of the whole-file draft saveLoadDelegate.cpp (bounds, layout and names there and in saveLoadDelegate_p.h). The constructor
// 0x541950 (it emits the vtable, C30), setPage 0x541aa0 and getFileName 0x541c34 (stop rule, see the draft) stay in the draft.
#include "saveLoadDelegate_p.h"

namespace SimGui
{

// 0x541b90: refill the file list with the names in savedGames\*
void SaveLoadDelegate::refreshFileList()
{
   if (!Console->getBoolVariable("$Gui::NoAutoCreate", false))
   {
      Control *content = canvas->getContentControl();
      GuiTextList *list = dynamic_cast<GuiTextList *>(content->findControlWithTag(0x23355));
      list->clear();
      WIN32_FIND_DATA find;
      HANDLE h = FindFirstFile("savedGames\\*", &find);
      if (h != INVALID_HANDLE_VALUE)
      {
         do
         {
            if (find.cFileName[0] != '.')
               list->addEntry(find.cFileName);
         } while (FindNextFile(h, &find));
      }
      selectionChanged();
   }
}


};
