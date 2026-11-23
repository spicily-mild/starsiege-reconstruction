// Reconstruction (retail 1.000), Starsiege-only: SimGui::WaitRoomDelegate, part 6 of waitRoomDelegate.cpp: retail 0x53e3bc-0x53e4fc (layoutLists, 320 B; no data).
// Cut out of the whole-file draft waitRoomDelegate.cpp (bounds and evidence there); light header, no literals.
#include "waitRoomDelegate_p.h"

namespace SimGui
{

// 0x53e3bc: stack the nine TextFormat columns under the first and size the scroll control to them
void WaitRoomDelegate::layoutLists()
{
   Control *content = canvas->getContentControl();
   Control *scroll = content->findControlWithTag(0x22b7b);
   GuiTextFormat *format = dynamic_cast<GuiTextFormat *>(content->findControlWithTag(0x22b7a));
   format->extent.y = format->getTextHeight();
   scroll->extent.y = format->position.y + format->extent.y + 0xf;
   if (columns[0])
   {
      int y = format->position.y + format->extent.y + 5;
      for (int i = 0; i < 9; i++)
      {
         columns[i]->position(format->position.x, y);
         columns[i]->extent.x = format->extent.x;
         columns[i]->extent.y = columns[i]->getTextHeight();
         y += columns[i]->extent.y + 5;
      }
      scroll->extent.y = columns[8]->position.y + columns[8]->extent.y + 0xf;
   }
   scroll->resize(scroll->position, scroll->extent);
}

};
