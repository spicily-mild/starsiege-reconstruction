// Part st2 of PlayerManager.cpp (second-tier integration, st_int 2026-12-03): retail 0x420d6c-0x420f8f: listPlayers, missionEndNotify, setText.
// Cut from recon/program/code/PlayerManager.cpp (the work draft with the evidence). onPlayerKilled 0x420a18 is exact too but the swapped
// vehicle_p0a calls it under the stand-in name PlayerMgrObj::sub_420a18 (name_conflicts UNRESOLVED-AFTER-SWAP): left out until that file is renamed.
#include "simBase.h"
#include "PlayerManager_p.h"


// reconstruction (retail 1.000, 0x420d6c): name GUESS 0.4 (console listing of the players)
void PlayerManager::listPlayers()
{
   Console->printf("Id Name Team Kills Deaths Ping");
   for (int i = 0; i < clients.size(); i++)
   {
      PlayerRep *cl = clients[i];
      Console->printf("%d %-25s %-25s %3d %3d %3d", cl->id, cl->name, getTeamName(cl->team, manager), cl->kills, cl->deaths, cl->ping);
   }
}

// reconstruction (retail 1.000, 0x420de0): name GUESS 0.4 (one MissionEndNotifyEvent per player)
void PlayerManager::missionEndNotify(const char *msg)
{
   for (int i = 0; i < clients.size(); i++)
   {
      PlayerRep *cl = clients[i];
      MissionEndNotifyEvent *evt = new MissionEndNotifyEvent(cl->id, msg);
      manager->postCurrentEvent(evt);
   }
}

// reconstruction (retail 1.000, 0x420e34): keeps a text of up to 0x3ff characters at +0x58; on the server manager it is
// sent to every player as an event (type 0x46f), elsewhere the wait room delegate is told (0x420710). Name GUESS 0.2.
void PlayerManager::setText(const char *in_text)
{
   if (gFlag_74d85c)
   {
      gameInfo[0] = 0;
      return;
   }
   if (in_text)
   {
      strncpy(gameInfo, in_text, 0x3ff);
      gameInfo[0x3ff] = 0;
   }
   else
      gameInfo[0] = 0;
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      for (int i = 0; i < clients.size(); i++)
      {
         PlayerRep *cl = clients[i];
         GameInfoEvent *evt = new GameInfoEvent(cl->id, gameInfo);
         manager->postCurrentEvent(evt);
      }
   }
   else
      wait_420710();
}
