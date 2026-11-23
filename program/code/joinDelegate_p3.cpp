// Reconstruction (retail 1.000), Starsiege-only, PART 3 of joinDelegate.cpp (retail 0x536da0-0x536eac: JoinDelegate::removeSelected; 268 B, no literal
// data). Bounds, layout and names: joinDelegate.cpp, joinDelegate_p.h.
#include <string.h>
#include <stdio.h>
#include "joinDelegate_p.h"

namespace SimGui
{

// 0x536da0: removes the selected entry from the book and the list
void JoinDelegate::removeSelected()
{
   switch (kind)
   {
      case 0:
      case 3:
      {
         GuiServerList *servers = dynamic_cast<GuiServerList *>(canvas->getContentControl()->findControlWithTag(0x230f3));
         int sel = servers->selectedRow;
         if (sel >= 0)
         {
            book.remove(servers->servers.items[sel]->address);
            servers->removeAddress(servers->servers.items[sel]->address);
            servers->setUpdate();
         }
         break;
      }
      case 1:
      {
         GuiPhoneList *phones = dynamic_cast<GuiPhoneList *>(canvas->getContentControl()->findControlWithTag(0x230f5));
         int sel = phones->selectedRow;
         if (sel >= 0)
         {
            book.remove(phones->phones.items[sel].number);
            phones->removeNumber(phones->phones.items[sel].number);
         }
         break;
      }
      case 2:
      case 4:
         break;
   }
}

};
