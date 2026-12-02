// Reconstruction (retail 1.000), Starsiege-only: SimGui::VehDepotDelegate, PART 1, retail 0x541160-0x541260 (constructor, onMessage; the Responder thunk 0x541460 is emitted with the vtable here). onMessage is functional only (setne dl vs al, funcdiff -S differs in that register); see vehDepotDelegate_p2.cpp for the rest. File name GUESS (0.4). Layout and names: vehDepotDelegate_p.h (GUESSES 0.2-0.3).
// Bounds (evidence): the 48 B function 0x541160 is a constructor (stores the vtable 0x6e60f0 and Responder table 0x6e617c): the first vtable user,
// so it BEGINS this file (the helper set 0x54106c-0x541160 before it is swapped, helperSet_54106c, and belongs to VehLabDelegate's file); the
// helper set 0x541468 (swapped) follows the thunk. Data from 0x6e609c: ".sae" ".dtb" ".dtf", "$Gui::SquadMember", "Dlg::Error", "simCanvas",
// "$Gui::SquadMember" again, then the vtable and Responder table.
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "vehDepotDelegate_p.h"

namespace SimGui
{

// 0x541160 (C30: emits the vtable and the Responder thunk)
VehDepotDelegate::VehDepotDelegate()
{
}

// 0x541190 (slot 32): 0x1fbda = done: a vehicle over the limits shows the error dialog, else it is stored in the squad member's blob
DWORD VehDepotDelegate::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
      case 0x1fbda:
      {
         GuiVehCustController *veh = (GuiVehCustController *) canvas->getContentControl()->findControlWithTag(0x2259c);
         int member = Console->getIntVariable("$Gui::SquadMember", 0);
         bool hasVehicle = veh->vehicle != 0;
         if (hasVehicle)
         {
            const char *error = veh->limitMessage();
            if (error)
            {
               Console->setVariable("Dlg::Error", error);
               canvas->onMessage(0, 0x1adb4);
               return 0;
            }
            gSaveGame.clearBlob(member);
            veh->saveVehicle(&gSaveGame.blobs[member].data, &gSaveGame.blobs[member].size);
            gSaveGame.initialized = true;
         }
         canvas->onMessage(this, 0x186b6);
         return 0;
      }
   }
   return Parent::onMessage(sender, msg);
}

};
