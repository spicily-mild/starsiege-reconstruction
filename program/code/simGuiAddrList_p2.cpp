// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiAddrList (run `addrlist1`), part p2 of simGuiAddrList.cpp: retail 0x4e3fa8-0x4e406f (setBitmapArray, onAdd; onAdd also exists as the twin file recon/twins/int/code/GuiAddrList_4e404c.cpp, whose swaps line this part replaces). Bounds and evidence: simGuiAddrList.cpp. Names GUESSES (0.3).
#include <string.h>
#include "guiAddrList_p.h"

namespace SimGui
{

// 0x4e3fa8: load the row bitmap of the given tag from the tag dictionary's resource manager
void GuiAddrList::setBitmapArray(int tag)
{
   if (manager)
   {
      ResourceManager *rm = SimResource::get(manager);
      if (rm)
      {
         const char *name = SimTagDictionary::getString(manager, tag);
         hBmpRow = rm->load(name, true);
         if (bool(hBmpRow))
         {
            hBmpRow->attribute |= BMA_TRANSPARENT;
            bmaTag = tag;
         }
      }
   }
}


// 0x4e404c (slot 13)
bool GuiAddrList::onAdd()
{
   if (!Parent::onAdd())
      return false;
   setBitmapArray(bmaTag);
   return true;
}

};
