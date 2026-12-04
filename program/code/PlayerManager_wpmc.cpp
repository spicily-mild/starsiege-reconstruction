// Reconstruction (retail 1.000, PlayerManager block 0x41b64c-0x420f90): three members, 0x41ccc0 (team choice), 0x41d9c0 (the
// mission time-limit timers) and 0x4209e4 (onDeleteNotify). NOT swapped: compile and per-function diff only (the 1999 file's
// statics are shared with the rest of it). Layout as in PlayerManager_wpma.cpp. Every name here is a GUESS (confidence in each
// comment) unless marked retail.
#include "simBase.h"
#include "simEv.h"
#include "tVector.h"

class PlayerManager : public SimObject
{
   typedef SimObject Parent;
public:
   struct PlayerRep
   {
      int id;                            // +0
      char pad04[0xa4 - 0x04];
      BYTE team;                         // +0xa4 (a one-bit team mask: 1, 2, 4 or 8; GUESS 0.4)
      char padA5[0xbc - 0xa5];
      SimObject *playerObj;              // +0xbc
   };
   int missionSequence;                  // +0x4c (bumped by startTimeLimit; the high word of its timer messages; GUESS 0.3)
   char pad50[0x468 - 0x50];
   Vector<PlayerRep *> clients;          // +0x468

   BYTE chooseTeam(BYTE team);           // 0x41ccc0
   void startTimeLimit();                // 0x41d9c0
   void onDeleteNotify(SimObject *obj);  // 0x4209e4 (retail name)
};

extern bool gFlag_74d85c;                // retail 0x74d85c (another file's global; GUESS 0.1, as in PlayerManager_wpmt.cpp)
extern int sub_4194c4(char team);     // 0x4194c4, as teamHost_p1.cpp declares it (was teamIndex (GUESS 0.4), 2026-12-04; 1, 2, 4, 8 -> 0..3, else -1)

static bool teamPlay = false;            // 0x6b76b8: $server::TeamPlay (ESCSDelegate::onAdd; name GUESS 0.6)
static bool dropInProgress = true;       // 0x6b76b9: $server::DropInProgress (name GUESS 0.6)
static bool allowMixedTech = true;       // 0x6b76ba: $server::AllowMixedTech (name GUESS 0.6)
static BYTE allowedTeams;                // 0x6b76bb (mask of the teams a player may join, set by ESCSDelegate::onAdd; GUESS 0.4)
int timeLimit;                           // 0x6b76a0: ESCSDelegate::onAdd reads $server::TimeLimit into it (minutes, 1..1440; GUESS 0.6)

// reconstruction (retail 1.000, 0x41ccc0, 200 B): the team with the fewest players among the allowed ones; with team play off,
// team 4 (bit 2); with the global 0x74d85c set, the asked-for team. The {0} array is copied from a template at 0x6b76e0.
BYTE PlayerManager::chooseTeam(BYTE team)
{
   if (gFlag_74d85c)
      return team;
   if (!teamPlay)
      return 4;
   int count[4] = { 0, 0, 0, 0 };
   int i;
   for (i = 0; i < clients.size(); i++)
      count[sub_4194c4(clients[i]->team)]++;
   BYTE mask = !teamPlay ? 0xf : allowedTeams;
   for (i = 0; i < 4; i++)
      if (!((1 << i) & mask))
         count[i] = 30000;
   int best = 0;
   int min = count[0];
   for (i = 1; i < 4; i++)
      if (count[i] < min)
      {
         min = count[i];
         best = i;
      }
   return 1 << best;
}

// reconstruction (retail 1.000, 0x41d9c0, 532 B): with a time limit, three timer messages to itself: 3 at the end, 1 one
// minute before it (3 s from now when the limit is under two minutes) and 2 thirty seconds before it.
void PlayerManager::startTimeLimit()
{
   missionSequence++;
   int limit = timeLimit;
   SimTime endTime = limit * 60 + manager->getCurrentTime();
   if (limit > 0)
   {
      SimMessageEvent::post(this, endTime, (missionSequence << 16) | 3);
      SimTime warnTime = limit > 1 ? endTime - 60.0f : manager->getCurrentTime() + 3.0f;
      if (warnTime > 0.0f)
         SimMessageEvent::post(this, warnTime, (missionSequence << 16) | 1);
      SimTime halfTime = endTime - 30.0f;
      if (halfTime > 0.0f)
         SimMessageEvent::post(this, halfTime, (missionSequence << 16) | 2);
   }
}

// reconstruction (retail 1.000, 0x4209e4, 52 B; retail name): forgets a deleted player object (no Parent call in retail).
void PlayerManager::onDeleteNotify(SimObject *obj)
{
   for (int i = 0; i < clients.size(); i++)
      if (clients[i]->playerObj == obj)
      {
         clients[i]->playerObj = NULL;
         return;
      }
}
