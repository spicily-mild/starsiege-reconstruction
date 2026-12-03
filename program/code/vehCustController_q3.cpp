// Reconstruction (retail 1.000), Starsiege-only: part vehCustController_q3 of vehCustController.cpp (the whole-file draft holds the bounds and the evidence): retail 0x4f0f54 initVehicleSave alone.
// Names are GUESSES (vehCustController_p.h). A part has no constructor, so it emits no vtable.
#include "vehCustController_p.h"

namespace SimGui
{

// 0x4f0f54 (vehicleLab__initVehicleSave): puts the vehicle's name in the name field of the save panel
void GuiVehCustController::initVehicleSave()
{
   GuiTextEdit *edit = dynamic_cast<GuiTextEdit *>(findControlWithTag(0x22575));
   if (edit)
   {
      if (vehicle != 0)
      {
         char buf[256];
         strcpy(buf, vehicle->getDisplayName());
         vehicleLab__determineVehicleFileExtension(buf);
         edit->setText(buf);
      }
      else
         edit->setText("");
      saveEditFieldFocus();
   }
}

};
