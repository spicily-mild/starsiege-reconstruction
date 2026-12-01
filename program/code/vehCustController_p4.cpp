// Reconstruction (retail 1.000), Starsiege-only: part 4 of vehCustController.cpp (the whole-file draft holds the bounds, the evidence and the functions that do not
// match yet): retail 0x4ef150 from vehicleLab_prepare and onDeleteNotify. Names are GUESSES (vehCustController_p.h). A part has no constructor, so it emits no vtable.
#include "vehCustController_p.h"

// 0x4ef150 (name from SaveGame.h): fills the lab inventory from the campaign's inventory, the pilot's own and the vehicles already in the
// four save slots (which have their parts counted as used)
void vehicleLab_prepare()
{
   labInventory.clear();
   SaveGame::Inventory *inv = gSaveGame.campaign->getInventory(gMissionBriefInfo->planet);
   SaveGame::Inventory *own = &gSaveGame.inventory;
   SimGui::labAddInventory(inv, gSaveGame.campaign->techLevel);
   SimGui::labAddInventory(own, 0x80);
   for (int i = 0; i < 4; i++)
   {
      SaveBlob *blob = &gSaveGame.blobs[i];
      if (blob->size > 0 && blob->data)
      {
         Vehicle *v = loadVehicleFromMemory(blob->size, blob->data);
         int n = findVehicleDefinition(v->vehicleId)->slotList.count;
         for (int j = 0; j < n; j++)
         {
            CompRec *c = findComponent((unsigned short) v->slotCopy[j]);
            if (c)
               labInventory.b[c->id]--;
         }
         WeaponList list = v->weapons->sel;   // (was ->list, W-060)
         for (int k = 0; k < list.count; k++)
         {
            int id = list.ids[k];
            if (id)
               labInventory.a[id]--;
         }
         labInventory.c[v->vehicleId]--;
         delete v;
      }
   }
}

namespace SimGui
{

// 0x4ef274
void GuiVehCustController::onDeleteNotify(SimObject *obj)
{
   if (obj == vehicle)
      vehicle = 0;
   Parent::onDeleteNotify(obj);
}

};
