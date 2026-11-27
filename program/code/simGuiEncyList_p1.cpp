// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiEncyList, part 1 of simGuiEncyList.cpp: retail 0x507f60-0x508104 (onAdd, loadResources, selectedText, onWake; no literals).
// File bounds and layout: simGuiEncyList.cpp, guiEncyList_p.h.
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "guiEncyList_p.h"
#include <string.h>

namespace SimGui
{

// 0x507f60 (slot 13)
bool GuiEncyList::onAdd()
{
   if (!Parent::onAdd())
      return false;
   loadResources();
   active = true;
   return true;
}

// 0x507f84
void GuiEncyList::loadResources()
{
   frame = SimResource::loadByTag(manager, 0x2713a, true);
   font = SimResource::loadByTag(manager, 0x251df, true);
}

// 0x507fe4: the text block of the selected entry (0 when the list is empty)
const char *GuiEncyList::selectedText()
{
   if (encyclopedia.empty())
      return 0;
   return encyclopedia[selected]->eventRichText;
}

// 0x50800c (slot 44, Control::onWake)
void GuiEncyList::onWake()
{
   int low = gSaveGame.campaign->intfe74;
   int high = gSaveGame.campaign->intfe78;
   position.y = 0;
   extent.y = 0;
   extent.x = 0xd5;
   int i = 0;
   while (i < encyclopedia.size())
   {
      if (encyclopedia[i]->date >= low)
         break;
      extent.y += encyclopedia[i]->int10;
      position.y = -extent.y;
      i++;
   }
   selected = i;
   numShown = i;
   while (numShown < encyclopedia.size())
   {
      if (encyclopedia[numShown]->date > high)
         break;
      extent.y += encyclopedia[numShown]->int10;
      numShown++;
   }
   if (selected == numShown)
      selected--;
   if (extent.y < 100)
      extent.y = 100;
   resize(position, extent);
}

};
