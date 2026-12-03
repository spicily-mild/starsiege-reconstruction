// Reconstruction (retail 1.000), Starsiege-only: part vehCustController_q2 of vehCustController.cpp (the whole-file draft holds the bounds and the evidence): retail 0x4f0824 selectVehicle alone.
// Names are GUESSES (vehCustController_p.h). A part has no constructor, so it emits no vtable.
#include "vehCustController_p.h"

namespace SimGui
{

// 0x4f0824 (vehicleLab__selectVehicle): shows the vehicle file of that name (0: the vehicle being edited) in the vehicle view
void GuiVehCustController::selectVehicle(const char *name)
{
   char file[256];
   GuiVehicleView *view = dynamic_cast<GuiVehicleView *>(findControlWithTag(0x22557));
   if (name == 0)
      view->setVehicle(vehicle);
   else
   {
      GuiTabCtrl *tab = dynamic_cast<GuiTabCtrl *>(findControlWithTag(0x1fcc8));
      if (tab && tab->vehTab)
         sprintf(file, "%s.veh", name);
      else
         sprintf(file, "%s.fvh", name);
      view->showFile(file);
   }
   setNameText(name);
   calculateVehicleStats();
}

};
