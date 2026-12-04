// Reconstruction (Starsiege-only; a partial file cut from PlayerManager.cpp, retail 1.000 0x420778-0x420d6a; every name is a GUESS). Its three functions are exact (setPlayerVehicle; onDeleteNotify and onPlayerKilled added 159th, once vehicle_p0a called onPlayerKilled by name)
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

// 0x4209e4
void PlayerManager::onDeleteNotify(SimObject *obj)
{
   for (int i = 0; i < clients.size(); i++)
      if (clients[i]->playerObj == obj)
      {
         clients[i]->playerObj = NULL;
         return;
      }
}

// 0x420a18
void PlayerManager::onPlayerKilled(int killerId, int victimId)
{
   BYTE victimTeam = 0;
   int victimManager = 0x800;
   Vehicle *victimVehicle = dynamic_cast<Vehicle *>(manager->findObject(victimId));
   if (victimVehicle)
   {
      victimTeam = victimVehicle->unk428;
      PlayerRep *victim = findClient(victimVehicle);
      if (victim)
      {
         victimManager = victim->id;
         victim->deaths++;
         victim->spawns++;
      }
   }
   const char *killerName = NULL;
   PlayerRep *killer = NULL;
   Vehicle *killerVehicle = dynamic_cast<Vehicle *>(manager->findObject(killerId));
   if (killerVehicle)
   {
      killerName = (const char *) killerVehicle->sub_46fca4(-1);
      killer = findClient(killerVehicle);
   }
   if (killer)
   {
      if (killerId == victimId)
         Console->printf("%s %d %d", SimTagDictionary::getString(IDSTR_CONSOLE_KILL), killer->id, victimManager);
      else if (!isFriendly(victimTeam, killer->team))
      {
         killer->kills++;
         Console->printf("%s %d %d", SimTagDictionary::getString(IDSTR_CONSOLE_KILL), killer->id, victimManager);
      }
      else
      {
         killer->kills--;
         Console->printf("%s %d %d", SimTagDictionary::getString(IDSTR_CONSOLE_TEAMKILL), killer->id, victimManager);
      }
   }
   if (fragLimit && killer && killer->kills >= fragLimit)
   {
      char buf[256];
      if (!killerName)
         killerName = SimTagDictionary::getString(IDSTR_UNKNOWN);
      sprintf(buf, SimTagDictionary::getString(manager, IDSTR_FRAG_LIMIT_REACHED), killerName, killer->kills);
      chat41b59cSendDelayed(manager, 0xf, 0, buf, 0, 0);
      missionEnd();
   }
   if (spawnLimit && clients.size())
   {
      int count = 0;
      bool limitReached = false;
      if (teamPlay)
      {
         int teamOut[4] = { 1, 1, 1, 1 };
         int i;
         for (i = 0; i < clients.size(); i++)
            if (clients[i]->spawns < spawnLimit)
            {
               int t = sub_4194c4(clients[i]->team);
               if (t >= 0 && t <= 3)
                  teamOut[t] = 0;
            }
         int teamsIn = 0;
         for (i = 0; i < 4; i++)
            if (!teamOut[i])
               teamsIn++;
         if (teamsIn <= 1)
            limitReached = true;
      }
      else
      {
         for (int i = 0; i < clients.size(); i++)
            if (clients[i]->spawns >= spawnLimit)
               count++;
         if (clients.size() == 1 && count)
            limitReached = true;
         else if (clients.size() > 1 && count >= clients.size() - 1)
            limitReached = true;
      }
      if (limitReached)
      {
         chat41b59cSendDelayed(manager, 0xf, 0, SimTagDictionary::getString(manager, IDSTR_SPAWN_LIMIT_REACHED), 0, 0);
         missionEnd();
      }
   }
}
