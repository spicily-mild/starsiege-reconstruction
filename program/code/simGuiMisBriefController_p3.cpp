// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiMisBriefController, part 3 of simGuiMisBriefController.cpp: retail 0x4fde78-0x4fe10b (cut by tools_misbriefcont/mkparts.py).
// Bounds, layout and names: simGuiMisBriefController.cpp, guiMisBriefController_p.h.
#include <string.h>
#include <stdio.h>
#include "guiMisBriefController_p.h"

namespace SimGui
{

// 0x4fde78: remember the chosen drop point for the script ($Client::DropPoint, its name in $Client::DropPointName)
void GuiMisBriefController::selectDropPoint(int index)
{
   if (dropPoints.size() == 0)
   {
      Console->setVariable("$Client::DropPointName", "");
      return;
   }
   const char *name = dropPoints[index]->name;
   Console->setIntVariable("$Client::DropPoint", index);
   Console->setVariable("$Client::DropPointName", name ? name : "");
}

// 0x4fded8: focus the drop point button with that number
void GuiMisBriefController::focusDropPoint(int index)
{
   if (dropPoints.size() > 1)
   {
      Control *panel = findControlWithTag(0x22f0d);
      for (SimGroup::iterator it = panel->begin(); it < panel->end(); it++)
      {
         GuiButton *button = dynamic_cast<GuiButton *>(*it);
         if (button && button->value == index)
         {
            button->onAction();
            root->makeFirstResponder(button);
            return;
         }
      }
   }
}

// 0x4fdf68 (slot 1): ten dummy dwords, then the Control
Persistent::Base::Error GuiMisBriefController::write(StreamIO &sio, int version, int user)
{
   Int32 zero = 0;
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   return Parent::write(sio, version, user);
}

// 0x4fe04c (slot 0)
Persistent::Base::Error GuiMisBriefController::read(StreamIO &sio, int version, int user)
{
   Int32 z;
   sio.read(&z);
   sio.read(&z);
   sio.read(&z);
   sio.read(&z);
   sio.read(&z);
   sio.read(&z);
   sio.read(&z);
   sio.read(&z);
   sio.read(&z);
   sio.read(&z);
   return Parent::read(sio, version, user);
}

}
