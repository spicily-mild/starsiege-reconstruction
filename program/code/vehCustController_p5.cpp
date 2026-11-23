// Reconstruction (retail 1.000), Starsiege-only: part 5 of vehCustController.cpp (the whole-file draft holds the bounds, the evidence and the functions that do not
// match yet): retail 0x4ef5f8 from setVehicleFromMemory. Names are GUESSES (vehCustController_p.h). A part has no constructor, so it emits no vtable.
#include "vehCustController_p.h"

namespace SimGui
{

// 0x4ef5f8 (GUESS name): makes the vehicle stored in a memory block (a save slot, a client's choice) the one being edited
void GuiVehCustController::setVehicleFromMemory(int size, const void *data, bool interactive)
{
   if (vehicle)
   {
      clearNotify(vehicle);
      manager->deleteObject(vehicle);
   }
   vehicle = 0;
   vehicle = loadVehicleFromMemory(size, data);
   if (vehicle)
   {
      vehicle->disabled = true;
      vehicle->unk9b8 = 1;
      manager->addObject(vehicle);
      deleteNotify(vehicle);
      vehicle->sub_46fe98();
      if (root->getContentControl()->getTag() == 0x186b3)
         labUnsuitable(manager, vehicle, !interactive);
   }
   if (interactive || !hasChildren())
   {
      GuiVehicleView *view = dynamic_cast<GuiVehicleView *>(findControlWithTag(0x22557));
      if (view)
         view->setVehicle(vehicle);
   }
   GuiCompList *list = dynamic_cast<GuiCompList *>(findControlWithTag(0x22564));
   if (list && vehicle)
      list->setVehicle(vehicle);
   updatePanel();
   if (interactive)
      changed = true;
   setNameText(0);
   nameChanged = true;
}

};
