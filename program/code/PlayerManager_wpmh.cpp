// Reconstruction (retail 1.000, PlayerManager block 0x41b64c-0x420f90): 0x41fbd8, the server's handling of a PlayerReadyEvent.
// NOT swapped: compile and per-function diff only. Layout as in PlayerManager_wpma.cpp. Every name here is a GUESS (confidence
// in each comment) unless marked retail; the limits are the $server:: variables ESCSDelegate::onAdd reads (PROGRESS_LOG).
#include "simBase.h"
#include "tVector.h"
#include "simEv.h"

class PlayerReadyEvent;

class VehicleDefinition                  // retail RTTI: VehicleDefinition 392 B (stub, as in PlayerManager_wpmd.cpp)
{
public:
   int id;                               // +4
   char pad008[0x17c - 0x8];
   bool allowed;                         // +0x17c (a definition a player may use; GUESS 0.3)
   virtual ~VehicleDefinition();
};
extern VehicleDefinition *findVehicleDefinition(int id);   // 0x4670c0 (GUESS 0.4)

class Vehicle : public SimObject         // retail RTTI: Vehicle (stub)
{
public:
   char pad04c[0x200 - 0x4c];
   int definitionId;                     // +0x200
   char pad204[0x210 - 0x204];
   int unknown210;                       // +0x210
   char pad214[0x414 - 0x214];
   float mass;                           // +0x414 (summed against $server::TeamMassLimit; GUESS 0.5)
   float combatValue;                    // +0x418 (summed against $server::TeamCombatValueLimit; GUESS 0.5)
   char pad41c[0x430 - 0x41c];
   bool missionEnded;                    // +0x430
   // retail inlines this test twice in 0x41fbd8 (the value is built in a register, 0 or 1). Name and form GUESS (0.3).
   bool canResume() { return !unknown210 && !missionEnded; }
   bool withinLimits(float techLevel, float massLimit, float combatLimit);                               // 0x4786fc
   bool withinTeamLimits(float teamMassLimit, float teamMass, float teamCombatLimit, float teamCombat);  // 0x4788c4
};
extern Vehicle *loadVehicleFromMemory(int size, const void *data);   // 0x467da0 (retail name)

class PlayerManager : public SimObject
{
   typedef SimObject Parent;
public:
   struct PlayerRep
   {
      int id;                            // +0
      char pad04[0xa4 - 0x04];
      BYTE team;                         // +0xa4
      char padA5[0xb0 - 0xa5];
      int spawns;                        // +0xb0
      char padB4[0xbc - 0xb4];
      Vehicle *playerObj;                // +0xbc
      char padC0[0xc8 - 0xc0];
      bool ready;                        // +0xc8 (GUESS 0.5; PlayerManager_wpmm.cpp's unknownC8)
      char padC9[0xdc - 0xc9];
      int vehicleDataSize;               // +0xdc
      char *vehicleData;                 // +0xe0
   };
   char pad4c[0x51 - 0x4c];
   bool missionStartRun;                 // +0x51 (PlayerManager_wpmm.cpp)
   char pad52[0x468 - 0x52];
   Vector<PlayerRep *> clients;          // +0x468

   PlayerRep *findClient(int id);        // 0x41d760
   void missionStart(int id);            // 0x41cac8
   void startTimeLimit();                // 0x41d9c0
   void onPlayerReady(PlayerReadyEvent *ev);   // 0x41fbd8
};

#define PLAYERMANAGER_CLASS                  // PlayerManager is declared below
#include "PlayerManager_e1.h"

extern int spawnLimit;                   // 0x6b7698 $server::SpawnLimit
extern int techLevelLimit;               // 0x6b76a4 $server::TechLevelLimit (GUESS 0.6)
extern float combatValueLimit;           // 0x6b76a8 $server::CombatValueLimit (GUESS 0.6)
extern float massLimit;                  // 0x6b76ac $server::MassLimit (GUESS 0.6)
extern float teamCombatValueLimit;       // 0x6b76b0 $server::TeamCombatValueLimit (GUESS 0.6)
extern float teamMassLimit;              // 0x6b76b4 $server::TeamMassLimit (GUESS 0.6)
extern bool teamPlay;                    // 0x6b76b8 $server::TeamPlay
extern bool dropInProgress;              // 0x6b76b9 $server::DropInProgress (GUESS 0.6)

// reconstruction (retail 1.000, 0x41fbd8, 1504 B): a player says ready (or not). The server checks the player's vehicle (spawn
// limit 3, no vehicle 2, over the vehicle limits 2, definition not allowed 4, over the team limits 1: the reason sent back),
// keeps the flag, resumes or starts the player (with drop-in-progress at once, otherwise when everyone is ready), starts the
// time limit, and tells every client. Name GUESS (0.5). Matching needed: the vehicle-data test of the team loop as its own if,
// a named local for both PlayerResumeEvent posts, and `if (clients[i]->ready)` (not `ready`) in the drop-in branch.
void PlayerManager::onPlayerReady(PlayerReadyEvent *ev)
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
            VehicleDefinition *def = findVehicleDefinition(vehicle->definitionId);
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
                        teamCombat += other->combatValue;
                        teamMass += other->mass;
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
               if (clients[i]->playerObj && clients[i]->playerObj->canResume())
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
            if (clients[i]->playerObj && clients[i]->playerObj->canResume())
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
