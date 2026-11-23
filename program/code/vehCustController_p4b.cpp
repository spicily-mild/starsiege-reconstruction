// Reconstruction (retail 1.000), Starsiege-only: part 4b of vehCustController.cpp (the whole-file draft holds the bounds, the evidence and the functions that do not
// match yet): retail 0x4ef28c alone (286 B; 0x4ef3ac follows). Names are GUESSES (vehCustController_p.h). A part has no constructor, so it emits no vtable. Its
// literals start at retail 0x6d9250 (dword-aligned); the ".sae" that vehicle_p.h brings in front of them is the 1999 file's single copy at 0x6d9154 (quirk
// O3b, the delinker strips it; vehcust report 2026-11-22: "needs a .sae-free header").
#include "vehCustController_p.h"

namespace SimGui
{

// 0x4ef28c (GUESS name): saves the vehicle under the name the player typed (true when it was saved; otherwise the old name is put back and
// the error dialog is shown)
bool GuiVehCustController::loadVehicleFile(const char *name)
{
   if (!vehicle)
      return false;
   char oldName[256];
   char path[256];
   strcpy(oldName, vehicle->getDisplayName());
   vehicle->setDisplayName(name);
   sprintf(path, "vehicles\\%s", vehicle->getDisplayName());
   if (persistSaveFile(vehicle, path, 0) != 0)
   {
      if (hasVehExtension(oldName))
      {
         vehicleLab__determineVehicleFileExtension(oldName);
         vehicle->setDisplayName(oldName);
      }
      else
         vehicle->setDisplayName(0);
      Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1fcbe));
      root->onMessage(0, 0x1adb4);
      return false;
   }
   setNameText(0);
   nameChanged = true;
   changed = true;
   return true;
}

};
