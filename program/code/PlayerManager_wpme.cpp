// Reconstruction (retail 1.000, PlayerManager block 0x41b64c-0x420f90): the kill handler 0x420a18. NOT swapped: compile and
// per-function diff only. Layout as in PlayerManager_wpma.cpp. Every name here is a GUESS (confidence in each comment) unless
// marked retail; the IDSTR names are the 1999 string tags (tables/tag_refs_retail.csv).
#include "simBase.h"
#include "simTagDictionary.h"
#include "console.h"
#include "tVector.h"

#define IDSTR_UNKNOWN                   0x1fc77
#define IDSTR_SPAWN_LIMIT_REACHED       0x1fd4a
#define IDSTR_FRAG_LIMIT_REACHED        0x1fd4b
#define IDSTR_CONSOLE_KILL              0x2006d
#define IDSTR_CONSOLE_TEAMKILL          0x2007b

class Vehicle : public SimObject         // retail RTTI: Vehicle (stub; dynamic_cast target, descriptor 0x40764c)
{
public:
   char pad04c[0x428 - 0x4c];
   BYTE team;                            // +0x428 (GUESS 0.4)
   const char *getName(int viewerTeam);  // 0x46fca4 (GUESS 0.2: a name, shown according to the viewer's team)
};

extern int sub_4194c4(char team);     // 0x4194c4, as teamHost_p1.cpp declares it (was teamIndex (GUESS 0.4), 2026-12-04; 1, 2, 4, 8 -> 0..3, else -1)
extern BYTE hostileMask[4];            // 0x71e074 (the table HostilitiesChangedEvent sends, per team the hostile mask, PROGRESS_LOG 136th; was teamHostility, GUESS 0.5)
extern void chat41b59cSendDelayed(SimManager *manager, int sender, int target, const char *text, int x2, float delay);   // 0x41b59c, as chatHelpers_41b59c.cpp (was broadcastMessage (GUESS 0.2), 2026-12-04)

// two players of these teams are on the same side (Vehicle::getName 0x46fca4 has the same test). Name and form GUESS (0.3).
inline bool isFriendly(BYTE team1, BYTE team2)
{
   if (!team1 || !team2)
      return false;
   return !(hostileMask[sub_4194c4(team1)] & team2);
}

class PlayerManager : public SimObject
{
   typedef SimObject Parent;
public:
   struct PlayerRep
   {
      int id;                            // +0
      char pad04[0xa4 - 0x04];
      BYTE team;                         // +0xa4
      char padA5[0xa8 - 0xa5];
      int kills;                         // +0xa8 (GUESS 0.5)
      int deaths;                        // +0xac (GUESS 0.5)
      int spawns;                        // +0xb0 (compared with $server::SpawnLimit; GUESS 0.4)
   };
   char pad4c[0x468 - 0x4c];
   Vector<PlayerRep *> clients;          // +0x468

   PlayerRep *findClient(SimObject *obj);        // 0x41d794
   void missionEnd();                            // 0x41dbd4
   void onPlayerKilled(int killerId, int victimId);   // 0x420a18
};

extern int spawnLimit;                   // 0x6b7698: $server::SpawnLimit (ESCSDelegate::onAdd; GUESS 0.6)
extern int fragLimit;                    // 0x6b769c: $server::FragLimit (GUESS 0.6)
extern bool teamPlay;                    // 0x6b76b8: $server::TeamPlay (GUESS 0.6)

// reconstruction (retail 1.000, 0x420a18, 852 B): counts a kill (killer and victim are object ids), prints the console line
// for it, and ends the mission when the frag limit or the spawn limit is reached. Name GUESS (0.4). Matching needed the
// declaration order victimTeam, victimManager and an own index for the team-count loop (with a shared one `this` leaves ebx).
void PlayerManager::onPlayerKilled(int killerId, int victimId)
{
   BYTE victimTeam = 0;
   int victimManager = 0x800;
   Vehicle *victimVehicle = dynamic_cast<Vehicle *>(manager->findObject(victimId));
   if (victimVehicle)
   {
      victimTeam = victimVehicle->team;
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
      killerName = killerVehicle->getName(-1);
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
      chat41b59cSendDelayed(manager, 0xf, 0, buf, 0, 0.0f);
      missionEnd();
   }
   if (spawnLimit && clients.size())
   {
      int count = 0;
      bool limitReached = false;
      if (teamPlay)
      {
         int teamOut[4] = { 1, 1, 1, 1 };
         for (int i = 0; i < clients.size(); i++)
            if (clients[i]->spawns < spawnLimit)
            {
               int t = sub_4194c4(clients[i]->team);
               if (t >= 0 && t <= 3)
                  teamOut[t] = 0;
            }
         int teamsIn = 0;
         for (int j = 0; j < 4; j++)
            if (!teamOut[j])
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
         chat41b59cSendDelayed(manager, 0xf, 0, SimTagDictionary::getString(manager, IDSTR_SPAWN_LIMIT_REACHED), 0, 0.0f);
         missionEnd();
      }
   }
}
