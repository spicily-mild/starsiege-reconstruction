// Reconstruction (Starsiege-only; a partial file cut from PlayerManager.cpp, retail 1.000 0x41cd88-0x41e00b: clientAdded to
// cycleToNextMission; every name is a GUESS). Cut 160th; missionStart 0x41cac8 before it (register rotation, stop rule) and
// processEvent 0x41e00c after it stay in the draft. Bounds and evidence of the whole file: PlayerManager.cpp.
#include "simBase.h"
#include "grdFile.h"                       // for its literals only: retail _DATA has ".dtb", ".dtf", ".sae" first (header inlines; the 1999 file
                                           // probably got them through a vehicle or terrain header, GUESS)
#include "PlayerManager_p.h"     // the declarations (moved there 2026-11-30, so single functions can go into parts)
#include "SaveGame.h"                  // gSaveGame.flag16f0 at 0x74d85c (was the stand-in gFlag_74d85c, as in PlayerManager_p0c.cpp)
#include "dustManager.h"               // DustManager::get 0x45bbb8 / clearPools 0x45c3d0 (were the stand-ins Object28e::find / fn45c3d0)
#include "soundFX.h"                   // Sfx::Manager::play 0x5af408 (was the stand-in ClientObject15::fn5af408)

// 0x41ccc0 chooseTeam stays in PlayerManager.cpp: its {0} array template is the 16 B at _DATA 0x6b76e0, right after the file's
// globals and before every literal (Borland puts it there), so this part, whose literals start at 0x6b8462, cannot hold it.

// reconstruction (retail 1.000, 0x41cd88, 1988 B with padding): equal to retail apart from relocations (port_file EXACT,
// 1984 of 1984 B; its literals equal retail 0x6b8481-0x6b84ea in order). Name from the Tribes sibling
// (PlayerManager::clientAdded): GUESS (0.5). Argument names are guesses (0.3-0.4): the last two before `flag` go to
// setPlayerVehicle (0x420778) as its first two arguments in swapped order. The 1999 scripts define player::onAdd(%this)
// (missionStdLib.cs, ctfStdLib.cs, tagStdLib.cs); motd.cs sets $motd, which is said to the new player and put in front of
// gameInfo when both fit in the event's 0x400 bytes.
void PlayerManager::clientAdded(int id, const char *name, const char *squad, BYTE team, int vehicleDataSize, const void *vehicleData, bool flag)
{
   char nameBuf[80];
   char squadBuf[80];
   char idBuf[64];
   char argBuf[64];
   char infoBuf[0x400];

   expandEscape(nameBuf, name);
   expandEscape(squadBuf, squad);
   Console->printf("%s %d %d \"%s\" \"%s\"", SimTagDictionary::getString(IDSTR_CONSOLE_JOIN), id, team, nameBuf, squadBuf);

   PlayerRep *rep = new PlayerRep;
   rep->id = id;
   rep->team = chooseTeam(team);
   rep->vehicleDataSize = 0;
   rep->vehicleData = 0;
   rep->vehicleDefinition = 0;
   rep->kills = 0;
   rep->deaths = 0;
   rep->spawns = 0;
   rep->ping = 0;
   rep->playerObj = NULL;
   rep->flagB8 = flag;
   rep->scores.alloc(numPlayerColumns);

   Net::CSDelegate *delegate = dynamic_cast<Net::CSDelegate *>(manager->findObject(CSDelegateId));
   strcpy(rep->address, SimTagDictionary::getString(manager, IDSTR_UNKNOWN));
   if (delegate)
   {
      const char *conn = delegate->getConnectionString(id);
      if (conn)
      {
         memcpy(rep->address, conn, (strlen(conn) + 1 > 32) ? 32 : strlen(conn) + 1);
         rep->address[31] = 0;
      }
   }
   SimGroup *stream = (SimGroup *)manager->findObject(rep->id);
   rep->psc = (PlayerPSC *)stream->findObject("PlayerPSC");
   makeUniqueName(name, rep->name);
   if (squad && *squad)
   {
      strncpy(rep->squad, squad, 63);
      rep->squad[63] = 0;
   }
   else
      strcpy(rep->squad, SimTagDictionary::getString(IDSTR_UNKNOWN));

   int i;
   for (i = 0; i < clients.size(); i++)
   {
      PlayerAddEvent::post(manager, rep, clients[i]->id);
      PlayerAddEvent::post(manager, clients[i], rep->id);
      PlayerSelectVehicleEvent::post(manager, rep->id, clients[i]->id, clients[i]->vehicleData, clients[i]->vehicleDataSize);
   }
   clients.push_back(rep);
   PlayerAddEvent::post(manager, rep, rep->id);
   setPlayerVehicle(vehicleData, vehicleDataSize, rep->id);

   if (cdTracks.size())
   {
      CDAudioCommandEvent *ev = new CDAudioCommandEvent;
      ev->count = cdTracks.size();
      for (int j = 0; j < cdTracks.size(); j++)
         ev->ids[j] = cdTracks[j];
      ev->command = 0;
      ev->flags.set(SimEvent::Guaranteed);
      ev->flags.set(SimEvent::Ordered);
      ev->address.set(PlayerManagerId, rep->id);
      manager->postCurrentEvent(ev);
   }
   if (missionEnded)
   {
      SimMessageEvent *ev = new SimMessageEvent;
      ev->flags.set(SimEvent::Guaranteed);
      ev->flags.set(SimEvent::Ordered);
      ev->message = 4;
      ev->address.set(PlayerManagerId, rep->id);
      manager->postCurrentEvent(ev);
   }

   const char *motd = NULL;
   if (!gSaveGame.flag16f0)
   {
      Console->executef(2, "exec", "motd.cs");
      motd = Console->getVariable("motd");
      if (motd && strlen(motd) > 0)
      {
         sprintf(idBuf, "%d", rep->id);
         Console->executef(4, "say", idBuf, "0", motd);
      }
   }
   if (Console->isFunction("player::onAdd"))
   {
      sprintf(argBuf, "%d", rep->id);
      Console->executef(2, "player::onAdd", argBuf);
   }
   if (!gSaveGame.flag16f0)
   {
      bool fits = false;
      if (motd && strlen(motd) > 0)
      {
         if (strlen(motd) + strlen(gameInfo) + 30 < 0x400)
            fits = true;
      }
      if (fits)
      {
         sprintf(infoBuf, "<Jc><F2>%s<Jl>\n\n%s", motd, gameInfo);
         GameInfoEvent *ev = new GameInfoEvent(rep->id, infoBuf);
         manager->postCurrentEvent(ev);
      }
      else
      {
         GameInfoEvent *ev = new GameInfoEvent(rep->id, gameInfo);
         manager->postCurrentEvent(ev);
      }
   }
}

// reconstruction (retail 1.000, 0x41d54c): copies the name (63 chars), and while a player of that name exists appends
// 2..99 to its first 59 chars; an empty name becomes tag string 0x1fc77
// (IDSTR_UNKNOWN, "unknown": Gui.Strings.cs 00130167).
void PlayerManager::makeUniqueName(const char *name, char *out)
{
   if (name && *name)
   {
      char buf[64];
      char base[64];
      strncpy(buf, name, 63);
      buf[63] = 0;
      for (int i = 2; findClient(buf) && i < 100; i++)
      {
         strncpy(base, name, 59);
         base[59] = 0;
         sprintf(buf, "%s%d", base, i);
      }
      strcpy(out, buf);
   }
   else
      strcpy(out, SimTagDictionary::getString(0x1fc77));
}

// reconstruction (retail 1.000, 0x41d61c): a player leaves. Prints tag string 0x2006f (IDSTR_CONSOLE_DROP,
// tables/tag_refs_retail.csv) and the id, calls the script
// player::onRemove(%playerNum), deletes the player's object and rep; every other client gets a PlayerRemoveEvent.
void PlayerManager::removeClient(int id)
{
   Vector<PlayerRep *>::iterator i;
   for (i = clients.begin(); i != clients.end(); )
   {
      if ((*i)->id == id)
      {
         Console->printf("%s %d", SimTagDictionary::getString(0x2006f), id);
         if (Console->isFunction("player::onRemove"))
         {
            char buf[64];
            sprintf(buf, "%d", (*i)->id);
            Console->executef(2, "player::onRemove", buf);
         }
         if ((*i)->playerObj)
         {
            (*i)->playerObj->sub_477ac8();
            (*i)->playerObj->deleteObject();
         }
         delete *i;
         clients.erase(i);
      }
      else
      {
         PlayerRemoveEvent::post(manager, id, (*i)->id);
         i++;
      }
   }
}

PlayerManager::PlayerRep *PlayerManager::findClient(int id)
{
   if (!id)
      return NULL;
   for (int i = 0; i < clients.size(); i++)
      if (clients[i]->id == id)
         return clients[i];
   return NULL;
}

PlayerManager::PlayerRep *PlayerManager::findClient(SimObject *obj)
{
   if (!obj)
      return NULL;
   for (int i = 0; i < clients.size(); i++)
      if (clients[i]->playerObj == obj)
         return clients[i];
   return NULL;
}

PlayerManager::PlayerRep *PlayerManager::findClient(const char *name)
{
   if (!name)
      return NULL;
   for (int i = 0; i < clients.size(); i++)
      if (!stricmp(clients[i]->name, name))
         return clients[i];
   return NULL;
}

// reconstruction (retail 1.000, 0x41d818): on a client (this manager is not the server manager) posts a PlayerReadyEvent (type
// 0x456) with the flag to address 0x800.
void PlayerManager::sendReady(bool ready)
{
   if (SimGame::get()->getManager(SimGame::SERVER) != manager)
   {
      PlayerReadyEvent *ev = new PlayerReadyEvent(0x800, manager->getId(), ready);
      manager->postCurrentEvent(ev);
   }
}

// reconstruction (retail 1.000, 0x41d86c, 288 B): clears Gui::AllStaticsGhosted and the mission-start flags; on a client
// manager pokes object 0x15; on the server sends every client message 0 addressed to object 0x273.
// Function name GUESS (0.3).
void PlayerManager::missionReset()
{
   Console->setBoolVariable("Gui::AllStaticsGhosted", false);
   missionStartRun = false;
   // operand order and the local `mgr` are from retail: with "getManager() == manager" Borland keeps `manager` in ebx
   // for the else branch; retail loads it again, and loads it before the object id
   if (manager == SimGame::get()->getManager(SimGame::SERVER))
      missionStarted = false;
   else
   {
      SimManager *mgr = manager;
      Sfx::Manager *obj = (Sfx::Manager *) mgr->findObject(0x15);   // was the stand-in ClientObject15
      if (obj)
         obj->play(0x72bf1);   // was fn5af408
   }
   for (int i = 0; i < clients.size(); i++)
   {
      PlayerRep *cl = clients[i];
      cl->ready = false;
      if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      {
         SimMessageEvent *ev = new SimMessageEvent;
         ev->flags |= SimEvent::Guaranteed;
         ev->flags |= SimEvent::Ordered;
         ev->message = 0;
         ev->address.set(0x273, cl->id);
         manager->postCurrentEvent(ev);
      }
   }
}

// reconstruction (retail 1.000, 0x41d98c, 52 B): clears every player's kills and deaths. Name GUESS (0.2).
void PlayerManager::resetKills()
{
   for (int i = 0; i < clients.size(); i++)
   {
      clients[i]->kills = 0;
      clients[i]->deaths = 0;
   }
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

// reconstruction (retail 1.000, 0x41dbd4, 264 B): runs the script onMissionEnd once, sends every client a
// SimMessageEvent (message 4, guaranteed and ordered) addressed to object 0x273 in the client's manager, then cycles.
// Function name GUESS (0.5).
void PlayerManager::missionEnd()
{
   missionSequence++;
   if (missionEnded)
      return;
   missionEnded = true;
   Console->executef(1, "onMissionEnd");
   for (int i = 0; i < clients.size(); i++)
   {
      PlayerRep *cl = clients[i];
      cl->spawns = 0;
      sendScores(cl->id);
      SimMessageEvent *ev = new SimMessageEvent;
      ev->flags |= SimEvent::Guaranteed;
      ev->flags |= SimEvent::Ordered;
      ev->message = 4;
      ev->address.set(0x273, cl->id);
      manager->postCurrentEvent(ev);
      if (cl->playerObj)
         cl->playerObj->disabled = true;
   }
   cycleToNextMission();
}

// reconstruction (retail 1.000, 0x41dcdc, 368 B): back to the shell resolution, the wait room with its scoreboard tab, every
// vehicle marked as out of the mission. Name GUESS (0.3).
void PlayerManager::enterWaitRoom()
{
   unknown4d8 = true;
   Console->evaluate("GoToShellRes();", true);
   Console->setBoolVariable("Gui::AllStaticsGhosted", false);
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::WaitRoomDelegate *del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   if (!del)
   {
      canvas->onMessage(NULL, IDGUI_WAIT_ROOM);
      del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   }
   del->focusControl(IDSTR_TAB_SCOREBOARD);   // was wr_53de1c (the name waitRoomDelegate_p4.cpp defines)
   flag4a5 = true;
   for (SimSetIterator i(manager); *i; ++i)
   {
      Vehicle *vehicle = dynamic_cast<Vehicle *>(*i);
      if (vehicle)
         vehicle->disabled = true;
   }
   DustManager *obj = DustManager::get(manager);   // was the stand-in Object28e::find
   if (obj)
      obj->clearPools();   // was fn45c3d0
}

// reconstruction (retail 1.000, 0x41de4c, 448 B): finds the current mission among $MissionCycling::Stage<N>, takes the
// next stage (or Stage0, or stays), tells every client with a MissionInfoEvent, posts itself message 9 half a second
// later and runs the script loadMission. Name from the project's tables.
void PlayerManager::cycleToNextMission()
{
   missionEnded = false;
   bool found = false;
   int i = 0;
   char buf[128];
   const char *name;
   const char *cur = curMission;
   do
   {
      sprintf(buf, "$MissionCycling::Stage%d", i);
      name = Console->getVariable(buf);
      if (!stricmp(name, cur))
      {
         found = true;
         break;
      }
      i++;
   } while (*name);
   if (found)
   {
      i++;
      sprintf(buf, "$MissionCycling::Stage%d", i);
      name = Console->getVariable(buf);
      if (!*name)
         found = false;
   }
   if (!found)
   {
      name = Console->getVariable("MissionCycling::Stage0");
      if (*name)
         found = true;
   }
   if (!found)
      name = cur;
   setCurMission(name);
   for (i = 0; i < clients.size(); i++)
   {
      PlayerRep *cl = clients[i];
      MissionInfoEvent *ev = new MissionInfoEvent(cl->id, curMission);
      manager->postCurrentEvent(ev);
   }
   SimMessageEvent::post(this, manager->getCurrentTime() + 0.5f, 9);
   Console->executef(2, "loadMission", curMission);
}

