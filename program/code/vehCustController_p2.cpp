// Reconstruction (retail 1.000), Starsiege-only: part 2 of vehCustController.cpp (the whole-file draft holds the bounds, the evidence and the functions that do not
// match yet): retail 0x4eebb8 from countVehicle, vehicleLab_unload and vehicleLab_check. Names are GUESSES (vehCustController_p.h). A part has no constructor, so it emits no vtable.
#include "vehCustController_p.h"

namespace SimGui
{

// 0x4eebb8 (GUESS name)
void GuiVehCustController::countVehicle()
{
   vehicleLab_unload(vehicle);
}

};

// 0x4eebc4 (name from SaveGame.h): counts the components, weapons and the vehicle type of a vehicle into the lab inventory
void vehicleLab_unload(SimObject *vehObj)
{
   int n = ((Vehicle *) vehObj)->def->slotList.count;
   for (int i = 0; i < n; i++)
   {
      PairB *m = ((LabMounts *) vehObj)->at(i);
      if (m->b)
         labInventory.b[m->b]++;
   }
   WeaponArray *w = ((Vehicle *) vehObj)->weapons;
   int count = w->mounts.size();
   for (int j = 0; j < count; j++)
   {
      Weapon *wp = ((LabWeapons *) w)->at(j);
      if (wp)
         labInventory.a[wp->typeId]++;
   }
   labInventory.c[((Vehicle *) vehObj)->vehicleId]++;
}

// 0x4eec60 (name from SaveGame.h): takes components and weapons off the vehicle that the lab inventory does not have (true when it changed it)
bool vehicleLab_check(SimObject *vehObj, SimManager *manager)
{
   Vehicle *v = (Vehicle *) vehObj;
   bool changed = false;
   int n = v->def->slotList.count;
   for (int i = 0; i < n; i++)
   {
      PairB *m = ((LabMounts *) v)->at(i);
      if (m->b)
      {
         if (labInventory.b[m->b] > 0)
            labInventory.b[m->b]--;
         else
         {
            v->mountComponent(i, 0);
            changed = true;
         }
      }
   }
   WeaponArray *w = v->weapons;
   int count = w->mounts.size();
   for (int j = 0; j < count; j++)
   {
      Weapon *wp = ((LabWeapons *) w)->at(j);
      if (wp)
      {
         if (labInventory.a[wp->typeId] > 0)
            labInventory.a[wp->typeId]--;
         else
         {
            Weapon *old = 0;
            w->setWeaponAt(j, 0, &old);
            if (old)
               manager->deleteObject(old);
            changed = true;
         }
      }
   }
   labInventory.c[v->vehicleId]--;
   return changed;
}

