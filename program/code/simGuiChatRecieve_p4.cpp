// Reconstruction (retail 1.000), Starsiege-only: part 4 of simGuiChatRecieve.cpp, retail 0x4f5b34-0x4f5b7b: SimGui::GuiChatController::onClientRemoved (1 function,
// no _DATA). waitRoomDelegate_p5 calls it through the light GuiChatController in waitRoomDelegate_p.h (was PageA_g::m4f5b34). Bounds, layout and names: simGuiChatRecieve.cpp, guiChatRecieve_p.h.
#include "guiChatRecieve_p.h"

namespace SimGui
{

// 0x4f5b34: a client left: delete its button
void GuiChatController::onClientRemoved(int id)
{
   if (array)
   {
      for (Control::iterator it = array->begin(); it < array->end(); it++)
      {
         if (id == static_cast<GuiButton *>(*it)->value)
         {
            manager->deleteObject(*it);
            return;
         }
      }
   }
}

};
