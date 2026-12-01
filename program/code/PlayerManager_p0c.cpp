// Reconstruction (Starsiege-only; a partial file cut from PlayerManager.cpp, retail 1.000 0x420778-0x4209e1; every name is a GUESS). Its one function is exact
// (scripts/part_move.py, 2026-11-30: stand-in names fixed 2026-11-30). Bounds and evidence of the whole file: PlayerManager.cpp.
#include "simBase.h"
#include "grdFile.h"                       // for its literals only: retail _DATA has ".dtb", ".dtf", ".sae" first (header inlines; the 1999 file
#include "PlayerManager_p.h"     // the declarations (moved there 2026-11-30, so single functions can go into parts)

// 0x420778
void PlayerManager::setPlayerVehicle(const void *data, int size, int playerId)
{
   PlayerRep *pr = findClient(playerId);
   if (!pr)
      return;
   pr->vehicleDataSize = 0;
   delete [] pr->vehicleData;
   pr->vehicleData = NULL;
   if (size)
   {
      Vehicle *vehicle = loadVehicleFromMemory(size, data);
      if (vehicle)
      {
         pr->vehicleDefinition = vehicle->vehicleId;
         delete vehicle;
         vehicle = NULL;
         if (manager->isServer() && factoryVehOnly)
         {
            VehicleDefinition *def = (VehicleDefinition *) findVehicleDefinition(pr->vehicleDefinition);   // vehicle_p.h returns VehicleDef * (W-060 step 4)
            HercDefinition *herc = dynamic_cast<HercDefinition *>(def);
            TankDefinition *tank = dynamic_cast<TankDefinition *>(def);
            if (herc)
               vehicle = new Herc(herc->id, 0);
            else if (tank)
               vehicle = new Tank(tank->id, 0);
            if (vehicle)
            {
               int newSize;
               vehicle->disabled = true;
               vehicle->unk9b8 = true;
               vehicle->setPilotId(-1);
               vehicle->setOwner(manager->getId());
               manager->addObject(vehicle);
               SimGui::labUnsuitable(manager, vehicle, true);
               vehicle->saveToMemory(&pr->vehicleData, &newSize);
               pr->vehicleDataSize = newSize;
               manager->deleteObject(vehicle);
            }
         }
         else
         {
            pr->vehicleDataSize = size;
            pr->vehicleData = new char[size];
            memcpy(pr->vehicleData, data, size);
         }
      }
   }
   if (manager->isServer())
   {
      for (int i = 0; i < clients.size(); i++)
      {
         PlayerRep *dest = clients[i];
         PlayerSelectVehicleEvent *ev = new PlayerSelectVehicleEvent(dest->id, pr->id, pr->vehicleData, pr->vehicleDataSize);
         manager->postCurrentEvent(ev);
      }
   }
   else
      wait_420640(pr->id);
}
