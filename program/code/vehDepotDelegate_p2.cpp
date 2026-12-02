// Reconstruction (retail 1.000), Starsiege-only: SimGui::VehDepotDelegate, PART 2: retail 0x541260-0x541460 (preRender, onAdd,
// onNewContentControl, onDialogPop) and their literals 0x6e60c8-0x6e60e4 ("simCanvas", "$Gui::SquadMember"). Part 1 (constructor, onMessage, the
// vtable and thunk) is vehDepotDelegate_p1.cpp. The class declares onMessage before the others so that this part is not the key-function owner
// (no vtable here). Layout and names: vehDepotDelegate_p.h.
#include "vehDepotDelegate_p.h"

namespace SimGui
{

// 0x541260 (slot 23): the two buttons mirror hasChildren() of the controller in their +0x1b4 flag
void VehDepotDelegate::preRender()
{
   GuiVehCustController *veh = (GuiVehCustController *) canvas->getContentControl()->findControlWithTag(0x2259c);
   ActiveCtrl *button = (ActiveCtrl *) canvas->getContentControl()->findControlWithTag(0x1fbda);
   if (button->active != !veh->hasChildren())
   {
      button->active = !veh->hasChildren();
      button->setUpdate();
   }
   button = (ActiveCtrl *) canvas->getContentControl()->findControlWithTag(0x1fbdd);
   if (button->active != !veh->hasChildren())
   {
      button->active = !veh->hasChildren();
      button->setUpdate();
   }
}

// 0x541318 (slot 13)
bool VehDepotDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   return true;
}

// 0x541354 (slot 29): load the squad member's stored vehicle, else start fresh
void VehDepotDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   Control *content = canvas->getContentControl();
   GuiVehCustController *veh = (GuiVehCustController *) content->findControlWithTag(0x2259c);
   int member = Console->getIntVariable("$Gui::SquadMember", 0);
   if (member < 0 || member > 3)
      member = 0;
   if (gSaveGame.blobs[member].size && gSaveGame.blobs[member].data)
      veh->setVehicleFromMemory(gSaveGame.blobs[member].size, gSaveGame.blobs[member].data, true);
   else
      veh->rebuildAndSelect();
}

// 0x5413b8 (slot 28): the delete-vehicle confirm dialog answered yes
Int32 VehDepotDelegate::onDialogPop(Control *dialogGui, Int32 message)
{
   switch (dialogGui->getTag())
   {
      case 0x1adb9:
         if (message == 0x1adb1)
         {
            TextWrap *text = dynamic_cast<TextWrap *>(dialogGui->findControlWithTag(0x223c3));
            if (text && strcmp(text->getText(), SimTagDictionary::getString(0x1fed1)) == 0)
            {
               GuiVehCustController *veh = (GuiVehCustController *) canvas->getContentControl()->findControlWithTag(0x2259c);
               if (veh)
                  veh->deleteCustomVehicle();
            }
         }
         break;
   }
   return 0;
}

};
