// Reconstruction (retail 1.000), Starsiege-only: part x4 of vehCustController.cpp (the whole-file draft holds the bounds and the evidence): retail 0x4ef28c loadVehicleFile, setVehicle (needs `vehicleLab_isLoaded(none, ...)` with a local zero: retail reuses eax) and setNameText, to 0x4ef5f8.
// Names are GUESSES (vehCustController_p.h). A part has no constructor, so it emits no vtable.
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

// 0x4ef3ac (GUESS name): makes the vehicle of that file the one being edited (0: none)
void GuiVehCustController::setVehicle(const char *name)
{
   if (vehicle)
   {
      if (isCampaignGame())
         countVehicle();
      clearNotify(vehicle);
      manager->deleteObject(vehicle);
   }
   int none = 0;
   vehicle = (Vehicle *) none;
   if (name)
   {
      if (vehicleLab_isLoaded(none, name, manager, b1e8))
      {
         updatePanel();
         changed = true;
         return;
      }
      vehicle = (Vehicle *) findFvhObject(name, manager);
      if (vehicle)
      {
         vehicle->disabled = true;
         vehicle->unk9b8 = 1;
         manager->addObject(vehicle);
         deleteNotify(vehicle);
         vehicle->sub_46fe98();
         if (isCampaignGame())
            checkVehicle();
         if (root->getContentControl()->getTag() == 0x186b3)
            labUnsuitable(manager, vehicle, false);
      }
   }
   GuiVehicleView *view = dynamic_cast<GuiVehicleView *>(findControlWithTag(0x22557));
   if (view)
      view->setVehicle(vehicle);
   GuiCompList *list = dynamic_cast<GuiCompList *>(findControlWithTag(0x22564));
   if (list && vehicle)
      list->setVehicle(vehicle);
   updatePanel();
   changed = true;
   setNameText(0);
   nameChanged = true;
}

// 0x4ef544 (GUESS name): shows the vehicle's name (or the text given) in the name field
void GuiVehCustController::setNameText(const char *name)
{
   TextWrap *text = dynamic_cast<TextWrap *>(findControlWithTag(0x225a3));
   if (text)
   {
      if (name != 0)
         text->setText(name);
      else if (vehicle == 0)
         text->setText("");
      else
      {
         char buf[256];
         strcpy(buf, vehicle->getDisplayName());
         vehicleLab__determineVehicleFileExtension(buf);
         text->setText(buf);
      }
   }
}

};
