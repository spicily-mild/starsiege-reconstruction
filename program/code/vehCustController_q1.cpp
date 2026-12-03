// Reconstruction (retail 1.000), Starsiege-only: part vehCustController_q1 of vehCustController.cpp (the whole-file draft holds the bounds and the evidence): retail 0x4eed6c checkVehicle alone.
// Names are GUESSES (vehCustController_p.h). A part has no constructor, so it emits no vtable.
#include "vehCustController_p.h"

namespace SimGui
{

// 0x4eed6c (GUESS name)
void GuiVehCustController::checkVehicle()
{
   if (vehicleLab_check(vehicle, manager))
   {
      Console->setVariable("Dlg::Status", SimTagDictionary::getString(0x1fdf1));
      root->onMessage(0, 0x1adb3);
   }
}

};
