// Reconstruction (Starsiege-only; a partial file cut from PlayerManager.cpp, retail 1.000 0x41fbd8-0x4201bc; every name is a GUESS). Its one function is exact
// (scripts/part_move.py, 2026-11-30: stand-in names fixed 2026-11-30). Bounds and evidence of the whole file: PlayerManager.cpp.
#include "simBase.h"
#include "grdFile.h"                       // for its literals only: retail _DATA has ".dtb", ".dtf", ".sae" first (header inlines; the 1999 file
#include "PlayerManager_p.h"     // the declarations (moved there 2026-11-30, so single functions can go into parts)

// 0x41fbd8
void PlayerManager::onPlayerReady(const PlayerReadyEvent *ev)
{
   PlayerRep *rep = findClient(ev->playerId);
   int reason = 0;
   if (!rep)
      return;
   bool ready = ev->ready;
   if (ready && spawnLimit && rep->spawns >= spawnLimit)
   {
      reason = 3;
      ready = false;
   }
   if (ready && (!rep->vehicleDataSize || !rep->vehicleData))
   {
      reason = 2;
      ready = false;
   }
   if (ready)
   {
      Vehicle *vehicle = loadVehicleFromMemory(rep->vehicleDataSize, rep->vehicleData);
      if (!vehicle)
      {
         reason = 2;
         ready = false;
      }
      else
      {
         if (!vehicle->withinLimits(techLevelLimit, massLimit, combatValueLimit))
         {
            reason = 2;
            ready = false;
         }
         else
         {
            VehicleDefinition *def = (VehicleDefinition *) findVehicleDefinition(vehicle->vehicleId);   // vehicle_p.h returns VehicleDef * (W-060 step 4)
            if (!def || !def->allowed)
            {
               reason = 4;
               ready = false;
            }
         }
         if (ready && teamPlay && (teamCombatValueLimit != 0.0f || teamMassLimit != 0.0f))
         {
            float teamCombat = 0, teamMass = 0;
            for (int i = 0; i < clients.size(); i++)
               if (clients[i]->id != rep->id && clients[i]->team == rep->team)
                  if (clients[i]->vehicleDataSize && clients[i]->vehicleData)
                  {
                     Vehicle *other = loadVehicleFromMemory(clients[i]->vehicleDataSize, clients[i]->vehicleData);
                     if (other)
                     {
                        teamCombat += other->combat418;
                        teamMass += other->mass414;
                        delete other;
                     }
                  }
            if (!vehicle->withinTeamLimits(teamMassLimit, teamMass, teamCombatValueLimit, teamCombat))
            {
               reason = 1;
               ready = false;
            }
         }
      }
      delete vehicle;
   }
   bool allReady = true;
   bool startNow = false;
   for (int i = 0; i < clients.size(); i++)
   {
      if (clients[i]->id == ev->playerId)
      {
         clients[i]->ready = ready;
         if (dropInProgress)
         {
            if (clients[i]->ready)   // retail reuses the value just stored (and keeps a dead reload of `clients`)
            {
               startNow = !missionStartRun;
               if (clients[i]->playerObj && clients[i]->playerObj->isPlayable())
               {
                  PlayerResumeEvent *resume = new PlayerResumeEvent(clients[i]->id);
                  manager->postCurrentEvent(resume);
               }
               else
                  missionStart(clients[i]->id);
            }
         }
         else if (clients[i]->ready && missionStartRun)
         {
            if (clients[i]->playerObj && clients[i]->playerObj->isPlayable())
            {
               PlayerResumeEvent *resume = new PlayerResumeEvent(clients[i]->id);
               manager->postCurrentEvent(resume);
            }
            else
               missionStart(clients[i]->id);
         }
      }
      if (!clients[i]->ready)
         allReady = false;
   }
   bool start = false;
   if (dropInProgress)
      start = startNow;
   else if (allReady && !missionStartRun)
   {
      start = true;
      for (int i = 0; i < clients.size(); i++)
         missionStart(clients[i]->id);
   }
   if (start)
      startTimeLimit();
   for (int i = 0; i < clients.size(); i++)
   {
      PlayerRep *dest = clients[i];
      PlayerReadyEvent *reply = new PlayerReadyEvent(dest->id, ev->playerId, ready);
      reply->value = reason;
      manager->postCurrentEvent(reply);
   }
}
