// Reconstruction (retail 1.000), Starsiege-only: part x6 of vehCustController.cpp (the whole-file draft holds the bounds and the evidence): retail 0x4f0aac buildVehicleList alone.
// Names are GUESSES (vehCustController_p.h). A part has no constructor, so it emits no vtable.
#include "vehCustController_p.h"

namespace SimGui
{

// GUESS: an inline helper (retail spills the manager pointer to the stack and copies it: an inlined function taking SimManager *)
static inline ResourceManager *labResMgr(SimManager *m) { LabResHolder *rh = (LabResHolder *) m->findObject(2); return rh ? rh->rm : 0; }

// 0x4f0aac (vehicleLab__buildVehicleList): fills the list of the vehicle files (veh: custom vehicles, else the factory .fvh files)
void GuiVehCustController::buildVehicleList(bool veh)
{
   GuiTextListS *list = dynamic_cast<GuiTextListS *>(findControlWithTag(0x22589));
   if (list == 0)
      return;
   ((TextList_g *) list)->clear();
   bool show = !(veh && !gSaveGame.flag16f0 && root->getContentControl()->getTag() == 0x186b3 && factoryVehOnly);
   if (show)
   {
      const char *pattern = veh ? "*.veh" : "*.fvh";
      const char *dirPattern = veh ? "vehicles\\*.veh" : "vehicles\\*.fvh";
      char name[256];
      FindMatch fm((char *) pattern, 256);
      ResourceManager *rm = labResMgr(manager);
      rm->findMatches(&fm);
      int i;
      for (i = 0; i < fm.numMatches(); i++)
      {
         strcpy(name, fm.matchList[i]);
         vehicleLab_getVehicleFileNames(name);
         if (!vehicleLab_isLoaded((int) vehicle, name, manager, b1e8))
         {
            vehicleLab__determineVehicleFileExtension(name);
            if (name[0])
               ((TextList_g *) list)->addEntry(name);
         }
      }
      WIN32_FIND_DATA fd;
      HANDLE h = FindFirstFile(dirPattern, &fd);
      if (h != INVALID_HANDLE_VALUE)
      {
         do
         {
            strcpy(name, fd.cFileName);
            vehicleLab_getVehicleFileNames(name);
            if (!vehicleLab_isLoaded((int) vehicle, name, manager, b1e8))
            {
               vehicleLab__determineVehicleFileExtension(name);
               if (name[0])
                  ((TextList_g *) list)->addEntry(name);
            }
         } while (FindNextFile(h, &fd));
         FindClose(h);
      }
      ((TextList_g *) list)->sort();
      int sel = 0;
      if (vehicle)
      {
         strcpy(name, vehicle->getDisplayName());
         vehicleLab__determineVehicleFileExtension(name);
         sel = ((TextList_g *) list)->findEntry(name);
         if (sel < 0)
            sel = 0;
      }
      ((TextList_g *) list)->setSelected(sel);
   }
   SimpleText *button = dynamic_cast<SimpleText *>(findControlWithTag(0x2258a));
   if (button)
      button->active = ((TextList_g *) list)->getNumEntries() != 0;
   button = dynamic_cast<SimpleText *>(findControlWithTag(0x2258c));
   if (button)
   {
      button->active = veh && ((TextList_g *) list)->getNumEntries() != 0;
   }
}

};
