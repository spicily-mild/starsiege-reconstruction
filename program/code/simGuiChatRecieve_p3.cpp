// Reconstruction (retail 1.000), Starsiege-only: part 3 of simGuiChatRecieve.cpp, retail 0x4f59a0-0x4f59ef: SimGui::GuiChatController::onAdd, onRemove,
// removeObject and onDeleteNotify (4 functions, no _DATA, no vtable: the constructor is in simGuiChatRecieve_p2.cpp). The last two are the code of the twins
// recon/twins/int/code/ChatController_4f59c0.cpp (0x4f59c0 and 0x4f59d8): the lead drops that twin line when this part is swapped.
// Bounds, layout and names: simGuiChatRecieve.cpp, guiChatRecieve_p.h.
#include "guiChatRecieve_p.h"

namespace SimGui
{

// 0x4f59a0 (slot 13)
bool GuiChatController::onAdd()
{
   if (!Control::onAdd())
      return false;
   return true;
}

// 0x4f59b8 (slot 14)
void GuiChatController::onRemove()
{
   Control::onRemove();
}

// 0x4f59c0 (slot 24; the same function as the twin ChatController_g::onDeleteNotify)
void GuiChatController::removeObject(SimObject *obj)
{
   if (obj == array)
      array = 0;
   Control::removeObject(obj);
}

// 0x4f59d8 (slot 18; the twin EventManager_g::onDeleteNotify)
void GuiChatController::onDeleteNotify(SimObject *obj)
{
   if (obj == array)
      array = 0;
   SimSet::onDeleteNotify(obj);
}

};
