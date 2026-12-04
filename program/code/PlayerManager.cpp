// Reconstruction (retail 1.000, .text 0x41b64c-0x424090): the Starsiege PlayerManager file, whole. File name "PlayerManager.cpp"
// is a GUESS (0.4): the block starts with the PlayerManager class (58 functions) and holds its network events; no retail
// string names the file. No Tribes counterpart file; the sibling for intent is tribes/program/code/PlayerManager.cpp.
// Merged (2026-11-19) from the member files PlayerManager_wip/wpma..wpmt/wpmp.cpp and the swapped partial files
// PlayerManager_p1..p3/e1..e7/pl.cpp (all kept; their comments hold the evidence per function). Function bodies are in retail
// address order (Borland emits functions in source order). Every name is a GUESS (confidence in the member files' comments)
// unless marked retail; class layouts from retail (recon/include/PlayerManager.h). The compiler-made tail after 0x422974 (static
// initializer, template instances, RTTI descriptors, deleting destructors) is not written: it comes from compiling the file.
#include "simBase.h"
#include "grdFile.h"                       // for its literals only: retail _DATA has ".dtb", ".dtf", ".sae" first (header inlines; the 1999 file
                                           // probably got them through a vehicle or terrain header, GUESS)
#include "SaveGame.h"                  // gSaveGame.clearBlob / saveVehicle (was the stand-in gSquadTable of PlayerManager_p.h, 2026-12-04)
#include "PlayerManager_p.h"     // the declarations (moved there 2026-11-30, so single functions can go into parts)

// ---- the file's globals, in retail _DATA order (0x6b764c-0x6b76df). Other files read most of them, so they are not static.
// Names from the $server:: variables ESCSDelegate::onAdd reads into them are GUESSES (0.6); the others GUESSES (0.2-0.5).
bool missionStarted = false;             // 0x6b764c: set when onMissionStart has run (read by Tank, Flyer, Turret, Vehicle)
int messageCounter = 0;                  // 0x6b7650: the high word of each scheduled message (also PlayDelegate 0x53b7ec)
char curMission[64] = { 0 };                // 0x6b7654: the mission being played / cycled to
int maxPlayers = 0;                      // 0x6b7694: $server::MaxPlayers
int spawnLimit = 0;                      // 0x6b7698: $server::SpawnLimit
int fragLimit = 0;                       // 0x6b769c: $server::FragLimit
int timeLimit = 0;                       // 0x6b76a0: $server::TimeLimit (minutes)
int techLevelLimit = 0;                  // 0x6b76a4: $server::TechLevelLimit
float combatValueLimit = 0;              // 0x6b76a8: $server::CombatValueLimit
float massLimit = 0;                     // 0x6b76ac: $server::MassLimit
float teamCombatValueLimit = 0;          // 0x6b76b0: $server::TeamCombatValueLimit
float teamMassLimit = 0;                 // 0x6b76b4: $server::TeamMassLimit
bool teamPlay = false;                   // 0x6b76b8: $server::TeamPlay
bool dropInProgress = true;              // 0x6b76b9: $server::DropInProgress
bool allowMixedTech = true;              // 0x6b76ba: $server::AllowMixedTech
BYTE allowedTeams = 0;                   // 0x6b76bb: mask of the teams a player may join
bool factoryVehOnly = false;             // 0x6b76bc: $server::FactoryVehOnly
// 0x6b76c0: retail's data image holds (-4096.0f, 4096.0f) and no startup code writes it, so it is a float pair without a
// constructor (Point2F has one). Read by HudBaseCtrl, written by ESCSDelegate. Type and name GUESSES (0.3).
MapViewOffset mapViewOffset = { -4096.0f, 4096.0f };
const char *versionFormat = "V %d.%d";   // 0x6b76c8 (read by ESCSDelegate::gotMasterServer; GUESS 0.3)
static float lastScoreTime = 0;          // 0x6b76cc (updateScores only)
static int teamIds[4] = { 1, 2, 4, 8 };  // 0x6b76d0: Starsiege's four teams as bits (updateScores only)

// ======== PlayerManager members (retail 0x41b64c-0x420f90)

// 0x41b64c-0x41cac7 (ScoreRep::alloc .. onScoreBoardEvent, 23 functions, 5,241 B): exact, moved to PlayerManager_pa.cpp (160th;
// its _DATA is its literals 0x6b83b7-0x6b8471 only: the globals above stay here)

// reconstruction (retail 1.000, 0x41cac8, 504 B): for the client `id`: runs the script onMissionStart(id) the first time,
// sends every client a GameStatusEvent, then either handles a VehicleCreateRequestEvent for the client itself or sends
// the client message 0 addressed to object 0x275. Function name GUESS (0.4).
void PlayerManager::missionStart(int id)
{
   PlayerRep *client = findClient(id);
   char buf[10];
   if (!client)
      return;
   if (!missionStartRun)
   {
      itoa(id, buf, 10);
      Console->executef(2, "onMissionStart", buf);
      missionStarted = true;
   }
   missionStartRun = true;
   // buf[10] (twelfth session): with [12] the loop's spilled client pointer was placed before buf; with 9 or 10 bytes every
   // slot equals retail (a 10-byte buffer suits itoa of a non-negative id). OPEN: raw 95.3%, only the register rotation of
   // the stack VehicleCreateRequestEvent's inline SimEvent constructor (retail xor ecx first, here edx). Tried without
   // effect: ctor init list / member order / two ctors, `ev.sourceId = id` after a default ctor, a cast at processEvent.
   for (int i = 0; i < clients.size(); i++)
   {
      PlayerRep *cl = clients[i];
      GameStatusEvent *ev = new GameStatusEvent;
      ev->address.set(0x273, cl->id);
      manager->postCurrentEvent(ev);
   }
   if (client->flagB8)
   {
      VehicleCreateRequestEvent ev(id);
      ev.address.set(0x273, 0x800);
      processEvent(&ev);
   }
   else
   {
      SimMessageEvent *ev = new SimMessageEvent;
      ev->flags |= SimEvent::Guaranteed;
      ev->flags |= SimEvent::Ordered;
      ev->address.set(0x275, id);
      ev->message = 0;
      manager->postCurrentEvent(ev);
   }
}

// reconstruction (retail 1.000, 0x41ccc0, 200 B): the team with the fewest players among the allowed ones; with team play off,
// team 4 (bit 2); with the global 0x74d85c set, the asked-for team. The {0} array is copied from a template at 0x6b76e0.
// 0x41ccc0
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

// 0x41cd88-0x41e00b (clientAdded .. cycleToNextMission, 13 functions, 4,740 B): exact, moved to PlayerManager_pb.cpp (160th;
// stand-in names there replaced by Sfx::Manager::play, DustManager::get/clearPools, focusControl, gSaveGame.flag16f0)

// reconstruction (retail 1.000, 0x41e00c, 6,660 B). Name: retail (vtable override). Structure from Tribes' sibling.
// pm_rest model (2026-12-03, probes in recon/program/tools_pm_rest/): retail keeps in registers the squad loop's `i` and `j` (ebp) and
// `mate` (edi) and has PlayerAdd's `ev` and the CDAudio/preload indices on the stack (8 B less frame = i, j). Candidates are ranked by
// weight; `i` of the squad loop (all its uses are strength-reduced into stack pointer temps, so only counter uses remain) falls under
// the cut here. With `volatile` on PlayerAdd `ev` and the CDAudio `i` (NOT source: model only) plus early breaks for vehicleData and
// vehicle: strict 85.9%; plus a real extra use of the squad `i` (it gets ebp): 87.2%. Legit forms: early break for vehicleDataSize/
// vehicleData (this file): 78.4%; also the `vehicle` break registers `vehicle` (retail: stack). Remaining -S hunks (5) are four
// "manager/Console loaded before vs after clients[i]->field" argument-order sites (tried: temp, (*c).id, this->manager, begin()+i)
// and the ScoreColumnInfo/ScoreRowInfo case order.
// OPEN (thirteenth session): register choice only (funcdiff -S 97.1%). BCC32 registers only the ~30 best-weighted candidates of
// the whole function (BORLAND_QUIRKS C25), so the squad loop losing edi/ebp is decided by variables of other cases. Probes in
// PROGRESS_LOG "thirteenth session": early `break`s for `rep->vehicleData`/`vehicle` move the ranking (-S 97.6%, 6,606 B) but
// register `vehicle`, which retail keeps on the stack.
bool PlayerManager::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case SimCameraOrbitEventType:
         return onSimCameraOrbitEvent((const SimCameraOrbitEvent *) event);
      case SimCameraEasyEventType:
         return onSimCameraEasyEvent((const SimCameraEasyEvent *) event);
      case SimMessageEventType:
      {
         int msg = ((const SimMessageEvent *) event)->message;
         switch (msg & 0xffff)
         {
            case 0xe:
            {
               char path[256];
               SimGui::hudSetMode(true, false);
               SimResource::get(manager)->getFullPath(gMissionBriefInfo->debriefCinematic, path);
               stopShellMusic();
               Console->setVariable("$temp", path);
               Console->setBoolVariable("$Gui::playingPreDebriefCin", true);
               Console->evaluate("playDemo($temp);", true);
               return true;
            }
            case 0xd:
               if (((msg & ~0xffff) >> 16) == messageCounter)
                  exitToShell(false);
               return true;
            case 0xc:
               Console->evaluate("forceToDebrief(*IDSTR_PLAYER_KILLED);", true);
               return true;
            case HostilitiesChangedEventType:
               if (gHostilitiesChanged)
               {
                  for (int i = 0; i < clients.size(); i++)
                     HostilitiesChangedEvent::post(manager, clients[i]->id);
                  gHostilitiesChanged = false;
               }
               break;
            case 7:
               if (flag4a5)
               {
                  flag4a5 = false;
                  sendScoreInfoRequest(0);
               }
               break;
            case 5:
            {
               Console->printf("automatic shutdown in 30 seconds");
               for (int i = 0; i < clients.size(); i++)
               {
                  char buf[512];
                  sprintf(buf, "kick(%d, \"%s\");", clients[i]->id, SimTagDictionary::getString(IDSTR_SERVER_RESET));
                  Console->printf("kicking %d", clients[i]->id);
                  Console->evaluate("focusServer();", false);
                  Console->evaluate(buf, true);
               }
               break;
            }
            case 6:
               Console->evaluate("quit();", true);
               break;
            case 0:
               missionReset();
               break;
            case 3:
               if (((msg & ~0xffff) >> 16) == missionSequence)
                  missionEnd();
               break;
            case 1:
               if (((msg & ~0xffff) >> 16) == missionSequence)
               {
                  char buf[256];
                  const char *fmt = SimTagDictionary::getString(manager, IDSTR_PM_END_WARN);
                  sprintf(buf, fmt, 60);
                  chat41b5d8SendB(manager, 0xf, 0, buf, IDCV_60SEC_WARN);
               }
               break;
            case 2:
               if (((msg & ~0xffff) >> 16) == missionSequence)
               {
                  char buf[256];
                  const char *fmt = SimTagDictionary::getString(manager, IDSTR_PM_END_WARN);
                  sprintf(buf, fmt, 30);
                  chat41b5d8SendB(manager, 0xf, 0, buf, IDCV_30SEC_WARN);
               }
               break;
            case 4:
               enterWaitRoom();
               break;
            case 8:
               showPriorityMessageDialog();
               break;
            case 9:
               for (int i = 0; i < clients.size(); i++)
                  if (clients[i]->playerObj)
                  {
                     manager->unregisterObject(clients[i]->playerObj);
                     delete clients[i]->playerObj;
                     clients[i]->playerObj = NULL;
                  }
               break;
         }
         break;
      }
      case HudMapViewOffsetEventType:
      {
         const HudMapViewOffsetEvent *ev = (const HudMapViewOffsetEvent *) event;
         setMapViewOffset(ev->offset);
         break;
      }
      case PlayerAddEventType:
      {
         const PlayerAddEvent *ev = (const PlayerAddEvent *) event;
         PlayerRep *rep = new PlayerRep;
         rep->scores.alloc(numPlayerColumns);
         rep->id = ev->pid;
         strcpy(rep->name, ev->name);
         strcpy(rep->squad, ev->name2);
         if (Console->getBoolVariable("$pref::ChatCensor", false))
         {
            censorString(rep->name);
            censorString(rep->squad);
         }
         rep->team = ev->byteValue;
         rep->kills = ev->value1;
         rep->deaths = ev->value2;
         rep->ping = 0;
         rep->playerObj = NULL;
         rep->vehicleDataSize = 0;
         rep->vehicleData = NULL;
         clients.push_back(rep);
         if (ev->pid != manager->getId())
         {
            char buf[256];
            const char *fmt = SimTagDictionary::getString(manager, IDSTR_PM_JOINED);
            sprintf(buf, fmt, rep->name);
            chat41b59cSendDelayed(manager, manager->getId(), 0, buf, 0, 0);
         }
         wait_42055c(rep->id);
         break;
      }
      case PlayerRemoveEventType:
      {
         int id = ((const PlayerRemoveEvent *) event)->pid;
         for (Vector<PlayerRep *>::iterator i = clients.begin(); i != clients.end(); i++)
            if ((*i)->id == id)
            {
               char buf[256];
               const char *fmt = SimTagDictionary::getString(manager, IDSTR_PM_LEFT);
               sprintf(buf, fmt, (*i)->name);
               chat41b59cSendDelayed(manager, manager->getId(), 0, buf, 0, 0);
               delete *i;
               clients.erase(i);
               break;
            }
         wait_4205d4(id);
         break;
      }
      case PlayerSelectVehicleEventType:
      {
         const PlayerSelectVehicleEvent *ev = (const PlayerSelectVehicleEvent *) event;
         setPlayerVehicle(ev->data, ev->dataSize, ev->vehicle);
         break;
      }
      case PlayerInfoEventType:
      {
         const PlayerInfoEvent *ev = (const PlayerInfoEvent *) event;
         PlayerRep *rep = findClient(ev->playerId);
         if (rep)
         {
            if (!manager->isServer())
               strcpy(rep->name, ev->name);
            else
               rep->name[0] = 0;
            strcpy(rep->squad, ev->name2);
            if (manager->isServer() && teamPlay)
            {
               if (teamMask() & ev->byteValue)
                  rep->team = ev->byteValue;
               else
                  for (int i = 0; i < 4; i++)
                     if ((1 << i) & teamMask())
                     {
                        rep->team = 1 << i;
                        break;
                     }
            }
            else
               rep->team = ev->byteValue;
            wait_4204f0(rep->id);
            if (manager->isServer())
            {
               if (stricmp(ev->name, rep->name) || !ev->name || !ev->name[0])
                  makeUniqueName(ev->name, rep->name);
               if (rep->playerObj)
                  rep->playerObj->sub_4692dc();
               for (int i = 0; i < clients.size(); i++)
               {
                  PlayerRep *cl = clients[i];
                  PlayerInfoEvent *pie = new PlayerInfoEvent(cl->id, rep->id, rep->name, rep->squad, rep->team);
                  manager->postCurrentEvent(pie);
               }
            }
         }
         break;
      }
      case MissionEndNotifyEventType:
      {
         const MissionEndNotifyEvent *ev = (const MissionEndNotifyEvent *) event;
         const char *msg;
         int tag = SimTagDictionary::getDefine(manager, ev->message);
         if (tag)
            msg = SimTagDictionary::getString(manager, tag);
         else
            msg = ev->message;
         if (msg)
         {
            SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
            SimGui::PlayDelegate *del = dynamic_cast<SimGui::PlayDelegate *>(canvas->getDelegate());
            Console->setVariable("Dlg::Exit", msg);
            if (del)
               del->onEscape();
         }
         break;
      }
      case MissionInfoEventType:
      {
         const MissionInfoEvent *ev = (const MissionInfoEvent *) event;
         setCurMission(ev->name);
         wait_4206ac();
         break;
      }
      case GameStatusEventType:
      {
         const GameStatusEvent *ev = (const GameStatusEvent *) event;
         missionStartRun = true;
         break;
      }
      case GameInfoEventType:
      {
         const GameInfoEvent *ev = (const GameInfoEvent *) event;
         setText(ev->text);
         break;
      }
      case PlayerSuicideEventType:
      {
         const PlayerSuicideEvent *ev = (const PlayerSuicideEvent *) event;
         for (int i = 0; i < clients.size(); i++)
            if (clients[i]->id == ev->playerId && clients[i]->playerObj)
            {
               clients[i]->playerObj->sub_477ac8();
               clearNotify(clients[i]->playerObj);
               manager->unregisterObject(clients[i]->playerObj);
               delete clients[i]->playerObj;
               clients[i]->playerObj = NULL;
            }
         break;
      }
      case PlayerReadyEventType:
      {
         const PlayerReadyEvent *ev = (const PlayerReadyEvent *) event;
         if (SimGame::get()->getManager(SimGame::SERVER) == manager)
            onPlayerReady(ev);
         else
         {
            PlayerRep *rep = findClient(ev->playerId);
            if (rep)
            {
               rep->ready = ev->ready;
               wait_4203f0(rep->id, ev->value);
            }
         }
         break;
      }
      case PlayerResumeEventType:
         ((ActionCoordinator *) manager->findObject(ActionCoordinatorId))->onGameResume();
         break;
      case VehicleCreateRequestEventType:
         if (!missionEnded)
         {
            const VehicleCreateRequestEvent *ev = (const VehicleCreateRequestEvent *) event;
            PlayerRep *rep = findClient(ev->sourceId);
            if (rep->playerObj)
            {
               rep->playerObj->sub_477ac8();
               clearNotify(rep->playerObj);
               manager->unregisterObject(rep->playerObj);
               delete rep->playerObj;
               rep->playerObj = NULL;
            }
            if (spawnLimit && rep->spawns >= spawnLimit)
            {
               PlayerReadyEvent *ready = new PlayerReadyEvent(rep->id, rep->id, true);
               ready->value = 3;
               manager->postCurrentEvent(ready);
               break;
            }
            if (!rep->vehicleDataSize || !rep->vehicleData)
               break;                    // early exit (pm_rest 2026-12-03: raises strict try_func 74.7% -> 78.4%; changes the C25 ranking)
            {
               Vehicle *vehicle = loadVehicleFromMemory(rep->vehicleDataSize, rep->vehicleData);
               if (vehicle)
               {
                  vehicle->setOwner(ev->sourceId);
                  vehicle->setTeam(rep->team);
                  vehicle->sub_4692dc();
                  vehicle->setUnknown42c(!gFlag_74d85c ? ev->vehicleId : 0);
                  rep->playerObj = vehicle;
                  manager->addObject(vehicle);
                  rep->psc->setControlObject(vehicle);
                  deleteNotify(vehicle);
                  vehicle->setPilotId(-1);
                  if (gFlag_74d85c)
                  {
                     SimGroup *squad = dynamic_cast<SimGroup *>(manager->findObject("PlayerSquad"));
                     if (squad)
                     {
                        manager->unregisterObject(squad);
                        delete squad;
                        squad = NULL;
                     }
                     squad = new SimGroup;
                     manager->addObject(squad, "PlayerSquad");
                     squad->addObject(vehicle);
                     vehicle->assignName("player");
                     VectorPtr<Vehicle *> squadmates;
                     for (int i = 1; i < 4; i++)
                     {
                        const char *names[4] = { "", "squadmate1", "squadmate2", "squadmate3" };
                        if (squadDefs[i] && squadVehicles[i].size)
                        {
                           Vehicle *mate = loadVehicleFromMemory(squadVehicles[i].size, squadVehicles[i].data);
                           manager->addObject(mate);
                           squad->addObject(mate);
                           mate->setTeam(rep->team);
                           mate->sub_4692dc();
                           mate->setUnknown42c(0);
                           mate->setPilotId(squadDefs[i]->aiData);
                           mate->assignName(names[i]);
                           mate->flag20d = true;
                           squadmates.push_back(mate);
                           ForceScopeHandler::find(manager)->addSquadMember(mate);
                        }
                     }
                     Console->evaluate("order(\"PlayerSquad\\\\Player\", MakeLeader, true);", false);
                     Console->evaluate("order(\"PlayerSquad\", Formation, delta);", false);
                     for (int j = 0; j < squadmates.size(); j++)
                     {
                        squadmates[j]->sub_4793c4();
                        squadmates[j]->clearAIUnknown();
                     }
                  }
                  SimGroup *group = (SimGroup *) manager->findObject(rep->id);
                  GhostManagerStub *gm = (GhostManagerStub *) group->findObject("GhostManager");
                  gm->setScopeObject(vehicle);
               }
            }
         }
         break;
      case ScoreInfoRequestEventType:
      {
         const ScoreInfoRequestEvent *ev = (const ScoreInfoRequestEvent *) event;
         if (!ev->value2)
            sendScoreBoard(ev->value1);
         sendScores(ev->value1);
         break;
      }
      case ScoreColumnInfoEventType:
         if (!flag4a5)
         {
            const ScoreColumnInfoEvent *ev = (const ScoreColumnInfoEvent *) event;
            onScoreBoardEvent(ev);
         }
         break;
      case ScoreRowInfoEventType:
         if (!flag4a5)
         {
            const ScoreRowInfoEvent *ev = (const ScoreRowInfoEvent *) event;
            onScoreEvent(ev);
         }
         break;
      case ServerPriorityMessageEventType:
      {
         Object27c *obj = (Object27c *) manager->findObject(0x27c);
         if (obj && obj->isBusy())
            break;
         const ServerPriorityMessageEvent *ev = (const ServerPriorityMessageEvent *) event;
         queueMessage(ev->message);
         showPriorityMessageDialog();
         break;
      }
      case PreLoadEventType:
         if (Console->getBoolVariable("$pref::preLoad", true))
         {
            const PreLoadEvent *ev = (const PreLoadEvent *) event;
            SimPreLoadManager *plm = SimPreLoadManager::get(manager);
            if (plm)
            {
               if (SimGame::get()->getManager(SimGame::SERVER) == manager)
               {
                  Vector<StringTableEntry> list;
                  plm->getPreLoadedList(list);
                  for (int i = 0; i < list.size(); i++)
                  {
                     PreLoadEvent *pe = new PreLoadEvent(manager->getId(), list[i]);
                     pe->address.set(PlayerManagerId, ev->value);
                     manager->postCurrentEvent(pe);
                  }
                  PreLoadEvent *pe = new PreLoadEvent(manager->getId(), "");
                  pe->address.set(PlayerManagerId, ev->value);
                  manager->postCurrentEvent(pe);
               }
               else if (ev->name[0])
                  plm->preLoad(ev->name, true);
               else
                  plm->preLoadDelayed();
            }
         }
         break;
      case CDAudioCommandEventType:
      {
         const CDAudioCommandEvent *ev = (const CDAudioCommandEvent *) event;
         if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         {
            cdTracks.clear();
            int i;
            for (i = 0; i < ev->count; i++)
               cdTracks.push_back(ev->ids[i]);
            for (int j = 0; j < clients.size(); j++)
            {
               PlayerRep *cl = clients[j];
               CDAudioCommandEvent *ce = new CDAudioCommandEvent;
               ce->command = ev->command;
               ce->count = ev->count;
               memcpy(ce->ids, ev->ids, sizeof(ce->ids));
               ce->flags.set(SimEvent::Guaranteed);
               ce->flags.set(SimEvent::Ordered);
               ce->address.set(PlayerManagerId, cl->id);
               manager->postCurrentEvent(ce);
            }
         }
         else
         {
            if (!Console->getBoolVariable("$pref::CDAudioOn", true))
               return true;
            CDAudio *cd = dynamic_cast<CDAudio *>(manager->findObject(0x28a));
            if (cd)
               switch (ev->command)
               {
                  case 0: cd->playTracks(ev->count, (const UInt32 *) ev->ids); break;
                  case 1: cd->stop(); break;
                  case 2: cd->stopFaded(); break;
                  case 3: cd->clearPlaylist(); break;
               }
         }
         break;
      }
      default:
         return false;
   }
   return true;
}

// reconstruction (retail 1.000, 0x41fa10, 288 B): runs on timer message 8. Unless the priority-message dialog is already the top
// dialog, puts the first queued message in $Dlg::PriorityMesg and opens the dialog (the HUD form when object 0x28b exists);
// while messages are queued it checks again 0.1 s later. Name GUESS (0.4).
void PlayerManager::showPriorityMessageDialog()
{
   if (!messageQueue.size())
      return;
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::Control *top = canvas->getTopDialog();
   if (!top || top->getTag() != IDDLG_PRIORITY_MESSAGE)
   {
      Console->setVariable("$Dlg::PriorityMesg", messageQueue.front());
      if (manager->findObject(0x28b))
         canvas->onMessage(NULL, IDDLG_PRIORITY_MESSAGE_HUD);
      else
         canvas->onMessage(NULL, IDDLG_PRIORITY_MESSAGE);
   }
   if (messageQueue.size())
      SimMessageEvent::post(this, manager->getCurrentTime() + 0.1f, 8);
}

// reconstruction (retail 1.000, 0x41fb34, 160 B): called by SimGui::GuiPriorityDlgCtrl (0x500380) when the dialog closes:
// drops the message shown and schedules the next. Name GUESS (0.4).
void PlayerManager::onPriorityMessageClosed()
{
   if (messageQueue.size())
   {
      dequeueMessage();
      if (messageQueue.size())
         SimMessageEvent::post(this, manager->getCurrentTime() + 0.1f, 8);
   }
}

// reconstruction (retail 1.000, 0x41fbd8, 1504 B): a player says ready (or not). The server checks the player's vehicle (spawn
// limit 3, no vehicle 2, over the vehicle limits 2, definition not allowed 4, over the team limits 1: the reason sent back),
// keeps the flag, resumes or starts the player (with drop-in-progress at once, otherwise when everyone is ready), starts the
// time limit, and tells every client. Name GUESS (0.5). Matching needed: the vehicle-data test of the team loop as its own if,
// a named local for both PlayerResumeEvent posts, and `if (clients[i]->ready)` (not `ready`) in the drop-in branch.
// 0x41fbd8 onPlayerReady: exact since 2026-11-30 (stand-in names fixed 2026-11-30), moved to PlayerManager_p0b.cpp

// reconstruction (retail 1.000, 0x4201bc): name GUESS 0.3
void PlayerManager::selectVehicle()
{
   sendSelectVehicle(squadVehicles[0].data, squadVehicles[0].size);
   sendReady(true);
}

// reconstruction (retail 1.000, 0x4201e0): for each of the four squad slots, looks the squad member up by name in the
// server manager ("PlayerSquad\\player", "PlayerSquad\\squadmate1".."3"; the name table 0x6b7700 is copied to the stack inside the loop). Name GUESS 0.2.
void PlayerManager::refreshSquad()
{
   SimManager *serverManager = SimGame::get()->getManager(SimGame::SERVER);
   for (int i = 0; i < 4; i++)
   {
      if (squadDefs[i] && squadDefs[i]->active)
      {
         const char *names[4] = { "PlayerSquad\\player", "PlayerSquad\\squadmate1", "PlayerSquad\\squadmate2", "PlayerSquad\\squadmate3" };
         Vehicle *vehicle = dynamic_cast<Vehicle *>(serverManager->findObject(names[i]));
         if (vehicle)
         {
            vehicle->sub_47826c();
            gSaveGame.saveVehicle(i, vehicle);
         }
         else
         {
            squadDefs[i]->active = false;
            squadDefs[i] = NULL;
            gSaveGame.clearBlob(i);
         }
      }
      else
      {
         squadDefs[i] = NULL;
         gSaveGame.clearBlob(i);
      }
   }
}

// reconstruction (retail 1.000, 0x4202b0)
void PlayerManager::sendSelectVehicle(const void *data, int size)
{
   PlayerSelectVehicleEvent *evt = new PlayerSelectVehicleEvent(0x800, manager->getId(), data, size);
   manager->postCurrentEvent(evt);
}

// reconstruction (retail 1.000, 0x4202f0): name GUESS 0.4 (literal "sending player info 1 packet")
void PlayerManager::sendPlayerInfo(const char *name, const char *name2, BYTE value)
{
   Console->printf("sending player info 1 packet");
   PlayerInfoEvent *evt = new PlayerInfoEvent(0x800, manager->getId(), name, name2, value);
   manager->postCurrentEvent(evt);
}

// reconstruction (retail 1.000, 0x420354): posts a PlayerSuicideEvent for this manager's id. Name GUESS 0.4.
void PlayerManager::suicide()
{
   PlayerSuicideEvent *evt = new PlayerSuicideEvent(manager->getId());
   manager->postCurrentEvent(evt);
}

// reconstruction (retail 1.000, 0x4203f0): client side. When no wait room is up, the state is 3 and the id is this
// manager's, the shell is brought up ("GoToShellRes();") first; then the wait room delegate is told. Name GUESS 0.1.
void PlayerManager::wait_4203f0(int id, int state)
{
   if (manager->isServer())
      return;
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::WaitRoomDelegate *del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   if (!del && state == 3 && manager->getId() == id)
   {
      Console->evaluate("GoToShellRes();");
      canvas->onMessage(NULL, 0x186b3);
      del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
      del->focusControl(0x1fcd7);
   }
   if (del)
   {
      del->checkVehicleAllowed(id, state);
      del->setTabA(id);
   }
}

// reconstruction (retail 1.000, 0x4204f0-0x420778): six client-side notifications forwarded to the wait room delegate
// of "simCanvas". Names are placeholders (GUESS 0.1).
void PlayerManager::wait_4204f0(int id)
{
   if (manager->isServer())
      return;
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::WaitRoomDelegate *del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   if (del)
      del->setTabA(id);
}

void PlayerManager::wait_42055c(int id)
{
   if (manager->isServer())
      return;
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::WaitRoomDelegate *del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   if (del)
   {
      del->setTabB(id);
      del->setTabD(id);
   }
}

void PlayerManager::wait_4205d4(int id)
{
   if (manager->isServer())
      return;
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::WaitRoomDelegate *del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   if (del)
      del->setTabC(id);
}

void PlayerManager::wait_420640(int id)
{
   if (manager->isServer())
      return;
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::WaitRoomDelegate *del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   if (del)
      del->setTabD(id);
}

void PlayerManager::wait_4206ac()
{
   if (manager->isServer())
      return;
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::WaitRoomDelegate *del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   if (del)
      del->setTabE();
}

void PlayerManager::wait_420710()
{
   if (manager->isServer())
      return;
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::WaitRoomDelegate *del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   if (del)
      del->setHelpTagText((const char *)gameInfo);
}

// reconstruction (retail 1.000, 0x420778, 620 B; retail name). Keeps a player's saved vehicle: on the server with
// $server::FactoryVehOnly set it builds the vehicle (Herc or Tank by its definition) and saves it again, else it copies the data; then the
// server sends it to every client.
// 0x420778 setPlayerVehicle: exact since 2026-11-30 (stand-in names fixed 2026-11-30), moved to PlayerManager_p0c.cpp

// reconstruction (retail 1.000, 0x4209e4, 52 B; retail name): forgets a deleted player object (no Parent call in retail).
// 0x4209e4 onDeleteNotify: exact since 2026-12-03 (follows setPlayerVehicle (159th)), moved to PlayerManager_p0c.cpp

// reconstruction (retail 1.000, 0x420a18, 852 B): counts a kill (killer and victim are object ids), prints the console line
// for it, and ends the mission when the frag limit or the spawn limit is reached. Name GUESS (0.4). Matching needed the
// declaration order victimTeam, victimManager, and (whole file, 2026-11-19) one index `i` declared in the team-play block for
// both of its loops, with teamsIn declared between them: byte-equal (funcdiff raw 100%; PlayerManager_wpme.cpp had 97.8%).
// 0x420a18 onPlayerKilled: exact since 2026-12-03 (vehicle_p0a calls it by name now (159th)), moved to PlayerManager_p0c.cpp

// reconstruction (retail 1.000, 0x420d6c): name GUESS 0.4 (console listing of the players)
// 0x420d6c listPlayers, 0x420de0 missionEndNotify, 0x420e34 setText: exact (st_int 2026-12-03, part st2), moved to PlayerManager_p0c.cpp (159th;
// setText reads gSaveGame.flag16f0 there, which this draft still calls gFlag_74d85c)

// ======== the events (retail 0x420f90-0x422974)

IMPLEMENT_PERSISTENT_TAG(GameStatusEvent, GameStatusEventType);
IMPLEMENT_PERSISTENT_TAG(PlayerResumeEvent, PlayerResumeEventType);
IMPLEMENT_PERSISTENT_TAG(ServerPriorityMessageEvent, ServerPriorityMessageEventType);

void ServerPriorityMessageEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   BYTE len;
   bs->read(&len);
   bs->read(len, message);
   message[len] = 0;
}

void ServerPriorityMessageEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   BYTE len = strlen(message);
   bs->write(len);
   bs->write(len, message);
}

IMPLEMENT_PERSISTENT_TAG(MissionEndNotifyEvent, MissionEndNotifyEventType);

// retail 1.000: `message` is left unset when the text is empty (retail stores it only after the length test).
MissionEndNotifyEvent::MissionEndNotifyEvent(int destManagerId, const char *msg)
{
   type = MissionEndNotifyEventType;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
   BYTE len = msg ? strlen(msg) : 0;
   if (len)
   {
      message = new char[len + 1];
      strcpy(message, msg);
   }
   address.set(PlayerManagerId, destManagerId);
}

void MissionEndNotifyEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   BYTE len;
   bs->read(&len);
   if (len)
   {
      message = new char[len + 1];
      bs->read(len, message);
      message[len] = 0;
   }
}

void MissionEndNotifyEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   BYTE len = message ? strlen(message) : 0;
   bs->write(len);
   if (len)
      bs->write(len, message);
}

IMPLEMENT_PERSISTENT_TAG(VehicleCreateRequestEvent, VehicleCreateRequestEventType);

// retail 1.000: no SimEvent::unpack/pack (the address is set here, not sent).
void VehicleCreateRequestEvent::unpack(SimManager *, Net::PacketStream *ps, BitStream *bs)
{
   vehicleId = bs->readInt(8) - 2;
   sourceId = ps->getId();
   address.set(PlayerManagerId, ServerManagerId);
}

void VehicleCreateRequestEvent::pack(SimManager *, Net::PacketStream *, BitStream *bs)
{
   bs->writeInt(vehicleId + 2, 8);
}

IMPLEMENT_PERSISTENT_TAG(PlayerSuicideEvent, PlayerSuicideEventType);

void PlayerSuicideEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   bs->read(&playerId);
}

void PlayerSuicideEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->write(playerId);
}

IMPLEMENT_PERSISTENT_TAG(PlayerSelectVehicleEvent, PlayerSelectVehicleEventType);

PlayerSelectVehicleEvent::PlayerSelectVehicleEvent(int destManagerId, int in_vehicle, const void *in_data, int size)
{
   type = PlayerSelectVehicleEventType;
   if (!size || !in_data)
   {
      dataSize = 0;
      data = NULL;
   }
   else
   {
      dataSize = size;
      data = new char[size];
      memcpy(data, in_data, size);
   }
   vehicle = in_vehicle;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
   address.set(PlayerManagerId, destManagerId);
}

void PlayerSelectVehicleEvent::post(SimManager *manager, int destManagerId, int vehicle, const void *data, int size)
{
   PlayerSelectVehicleEvent *ev = new PlayerSelectVehicleEvent(destManagerId, vehicle, data, size);
   manager->postCurrentEvent(ev);
}

void PlayerSelectVehicleEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   bs->read(&vehicle);
   if (bs->readFlag())
   {
      dataSize = bs->readInt(8);
      data = new char[dataSize];
      bs->read(dataSize, data);
   }
}

void PlayerSelectVehicleEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->write(vehicle);
   if (bs->writeFlag(dataSize != 0))
   {
      bs->writeInt(dataSize, 8);
      bs->write(dataSize, data);
   }
}

IMPLEMENT_PERSISTENT_TAG(MissionInfoEvent, MissionInfoEventType);

// reconstruction (retail 1.000, 0x4214d8; was in PlayerManager_p3.cpp under #if 0)
MissionInfoEvent::MissionInfoEvent(int destManagerId, const char *in_name)
{
   type = MissionInfoEventType;
   strncpy(name, in_name ? in_name : "", 63);
   name[63] = 0;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
   address.set(PlayerManagerId, destManagerId);
}

void MissionInfoEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   BYTE len;
   bs->read(&len);
   bs->read(len, name);
   name[len] = 0;
}

void MissionInfoEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   BYTE len = strlen(name);
   bs->write(len);
   bs->write(len, name);
}


IMPLEMENT_PERSISTENT_TAG(PlayerInfoEvent, PlayerInfoEventType);

// reconstruction (retail 1.000, 0x421608; was in PlayerManager_p3.cpp under #if 0)
PlayerInfoEvent::PlayerInfoEvent(int destManagerId, int in_playerId, const char *in_name, const char *in_name2, BYTE in_byteValue)
{
   type = PlayerInfoEventType;
   byteValue = in_byteValue;
   playerId = in_playerId;
   strncpy(name, in_name ? in_name : "", 63);
   name[63] = 0;
   strncpy(name2, in_name2 ? in_name2 : "", 63);
   name2[63] = 0;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
   address.set(PlayerManagerId, destManagerId);
}

void PlayerInfoEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   bs->read(&playerId);
   BYTE len;
   bs->read(&len);
   bs->read(len, name);
   name[len] = 0;
   bs->read(&len);
   bs->read(len, name2);
   name2[len] = 0;
   bs->read(&byteValue);
}

void PlayerInfoEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->write(playerId);
   BYTE len = strlen(name);
   bs->write(len);
   bs->write(len, name);
   len = strlen(name2);
   bs->write(len);
   bs->write(len, name2);
   bs->write(byteValue);
}

IMPLEMENT_PERSISTENT_TAG(PlayerAddEvent, PlayerAddEventType);

// retail 1.000: Guaranteed as well as Ordered (Tribes: Ordered only).
PlayerAddEvent::PlayerAddEvent()
{
   type = PlayerAddEventType;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
}

void PlayerAddEvent::post(SimManager *manager, PlayerManager::PlayerRep *pr, int destManagerId)
{
   PlayerAddEvent *ev = new PlayerAddEvent();

   ev->pid = pr->id;
   strcpy(ev->name, pr->name);
   strcpy(ev->name2, pr->squad);
   ev->value1 = pr->kills;
   ev->value2 = pr->deaths;
   ev->byteValue = pr->team;

   ev->address.objectId = PlayerManagerId;
   ev->address.managerId = destManagerId;

   manager->postCurrentEvent(ev);
}

void PlayerAddEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->write(pid);
   BYTE len = strlen(name);
   bs->write(len);
   bs->write(len, name);
   len = strlen(name2);
   bs->write(len);
   bs->write(len, name2);
   bs->write(byteValue);
   bs->write(value1);
   bs->write(value2);
}

void PlayerAddEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->read(&pid);
   BYTE len;
   bs->read(&len);
   bs->read(len, name);
   name[len] = 0;
   bs->read(&len);
   bs->read(len, name2);
   name2[len] = 0;
   bs->read(&byteValue);
   bs->read(&value1);
   bs->read(&value2);

   address.objectId = PlayerManagerId;
}

IMPLEMENT_PERSISTENT_TAG(PlayerRemoveEvent, PlayerRemoveEventType);

// retail 1.000: Guaranteed as well as Ordered (Tribes: Ordered only); otherwise as Tribes' MainPlayerManager.cpp.
PlayerRemoveEvent::PlayerRemoveEvent()
{
   type = PlayerRemoveEventType;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
}

void PlayerRemoveEvent::post(SimManager *manager, int removeId, int destManagerId)
{
   PlayerRemoveEvent *ev = new PlayerRemoveEvent();

   ev->pid = removeId;
   ev->address.objectId = PlayerManagerId;
   ev->address.managerId = destManagerId;

   manager->postCurrentEvent(ev);
}

void PlayerRemoveEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->write(pid);
}

void PlayerRemoveEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->read(&pid);
   address.objectId = PlayerManagerId;
}

IMPLEMENT_PERSISTENT_TAG(PlayerReadyEvent, PlayerReadyEventType);

// reconstruction (retail 1.000, 0x421b90): the unnamed function is the constructor (it stores the vtable 0x6b8bc8 and
// the type 0x456); no static post() follows it.
PlayerReadyEvent::PlayerReadyEvent(int destManagerId, int in_playerId, bool in_ready)
{
   type = PlayerReadyEventType;
   playerId = in_playerId;
   ready = in_ready;
   value = 0;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
   address.set(PlayerManagerId, destManagerId);
}

void PlayerReadyEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->write(playerId);
   bs->write(ready);
   bs->write(value);
}

void PlayerReadyEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   bs->read(&playerId);
   bs->read(&ready);
   bs->read(&value);
}

IMPLEMENT_PERSISTENT_TAG(ScoreColumnInfoEvent, ScoreColumnInfoEventType);

// reconstruction (retail 1.000, 0x421cf0): packs as many column texts as fit in 400 bytes, starting at in_firstColumn.
ScoreColumnInfoEvent::ScoreColumnInfoEvent(int destManagerId, PlayerManager *pm, bool in_isPlayer, int in_firstColumn)
{
   isPlayer = in_isPlayer;
   firstColumn = in_firstColumn;
   columnCount = 0;
   type = ScoreColumnInfoEventType;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
   address.set(PlayerManagerId, destManagerId);
   dataSize = 0;

   Vector<char *> *columns = isPlayer ? &pm->playerColumnHeaders : &pm->teamColumnHeaders;
   numColumns = columns->size();
   for (int i = firstColumn; i < numColumns; i++)
   {
      int len = strlen((*columns)[i]) + 1;
      if (dataSize + len > MaxDataSize)
         break;
      columnCount++;
      strcpy(data + dataSize, (*columns)[i]);
      dataSize += len;
   }
}

// reconstruction (retail 1.000, 0x421df0): the receiving side. The count read into `num` is not used in retail.
void ScoreColumnInfoEvent::addColumns(PlayerManager *pm) const
{
   Vector<char *> *columns = isPlayer ? &pm->playerColumnHeaders : &pm->teamColumnHeaders;
   int num = isPlayer ? pm->numPlayerColumns : pm->numTeamColumns;
   int end = firstColumn + columnCount;
   int offset = 0;
   for (int i = firstColumn; i < end; i++)
   {
      int len = strlen(data + offset) + 1;
      char *text = new char[len];
      strcpy(text, data + offset);
      columns->push_back(text);
      offset += len;
   }
}

void ScoreColumnInfoEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->writeFlag(isPlayer);
   bs->write(numColumns);
   bs->write(firstColumn);
   bs->write(columnCount);
   bs->write(dataSize);
   bs->write(dataSize, data);
}

void ScoreColumnInfoEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   isPlayer = bs->readFlag();
   bs->read(&numColumns);
   bs->read(&firstColumn);
   bs->read(&columnCount);
   bs->read(&dataSize);
   bs->read(dataSize, data);
}

IMPLEMENT_PERSISTENT_TAG(ScoreRowInfoEvent, ScoreRowInfoEventType);

// reconstruction (retail 1.000, 0x42201c): packs the row's column strings into text, stopping at 800 bytes.
ScoreRowInfoEvent::ScoreRowInfoEvent(int destManagerId, bool in_isPlayer, int in_id, ScoreRep *row)
{
   isPlayer = in_isPlayer;
   id = in_id;
   textSize = 0;
   type = ScoreRowInfoEventType;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
   address.set(PlayerManagerId, destManagerId);

   for (int i = 0; i < row->numColumns; i++)
   {
      int len = row->scoreColumns[i] ? strlen(row->scoreColumns[i]) : 0;
      if (textSize + len + 1 > MaxTextSize)
         break;
      if (len)
         strcpy(text + textSize, row->scoreColumns[i]);
      else
         text[textSize] = 0;
      textSize += len + 1;
   }
}

// reconstruction (retail 1.000, 0x422114): the reverse of the ctor's loop.
void ScoreRowInfoEvent::getRow(ScoreRep *row) const
{
   int pos = 0;
   for (int i = 0; i < row->numColumns; i++)
   {
      if (pos >= textSize)
         break;
      int len = strlen(text + pos);
      delete [] row->scoreColumns[i];
      row->scoreColumns[i] = NULL;
      if (len)
      {
         row->scoreColumns[i] = new char[len + 1];
         strcpy(row->scoreColumns[i], text + pos);
      }
      pos += len + 1;
   }
}

void ScoreRowInfoEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->writeFlag(isPlayer);
   bs->write(id);
   bs->write(textSize);
   bs->write(textSize, text);
}

void ScoreRowInfoEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   isPlayer = bs->readFlag();
   bs->read(&id);
   bs->read(&textSize);
   bs->read(textSize, text);
}

IMPLEMENT_PERSISTENT_TAG(ScoreInfoRequestEvent, ScoreInfoRequestEventType);

// reconstruction (retail 1.000, 0x4222b8)
void ScoreInfoRequestEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->write(value1);
   bs->write(value2);
}

// reconstruction (retail 1.000, 0x422310): value1 is read in place, value2 through a local.
void ScoreInfoRequestEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   bs->read(&value1);
   int v;
   bs->read(&v);
   value2 = v;
}

// reconstruction (retail 1.000, 0x422364): creates a HostilitiesChangedEvent (vtable 0x6b8b2c, 0x20 B, type 0x468) and
// posts it to the PlayerManager of destManagerId. It precedes HostilitiesChangedEvent::getClass (0x4223e4).
void HostilitiesChangedEvent::post(SimManager *manager, int destManagerId)
{
   HostilitiesChangedEvent *ev = new HostilitiesChangedEvent();
   ev->address.set(PlayerManagerId, destManagerId);
   manager->postCurrentEvent(ev);
}

IMPLEMENT_PERSISTENT_TAG(HostilitiesChangedEvent, HostilitiesChangedEventType);

void HostilitiesChangedEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   packHostilities(bs);
}

void HostilitiesChangedEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   unpackHostilities(bs);
   address.set(PlayerManagerId, 0);
}

IMPLEMENT_PERSISTENT_TAG(HudMapViewOffsetEvent, HudMapViewOffsetEventType);

void HudMapViewOffsetEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->write(offset.x);
   bs->write(offset.y);
}

void HudMapViewOffsetEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->read(&offset.x);
   bs->read(&offset.y);
   address.set(PlayerManagerId, 0);
}

IMPLEMENT_PERSISTENT_TAG(GameInfoEvent, GameInfoEventType);

// retail 0x4224c0: the length is sent as an int and counts the terminator.
void GameInfoEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   int len = strlen(text) + 1;
   bs->write(len);
   bs->write(len, text);
}

// retail 0x42251c
void GameInfoEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   int len;
   bs->read(&len);
   bs->read(len, text);
   address.set(PlayerManagerId);
}

// retail 0x422578: sends a copy of the event to every client (one per ghost manager in GhostManagerSetId, 0x24).
bool PlayerManager::onSimCameraEasyEvent(const SimCameraEasyEvent *event)
{
   SimSet *set = (SimSet *) manager->findObject(GhostManagerSetId);
   for (int i = 0; i < set->size(); i++)
   {
      Net::GhostManager *gm = (Net::GhostManager *) (*set)[i];
      SimCameraEasyEvent *ev = new SimCameraEasyEvent;
      *ev = *event;
      ev->flags.set(SimEvent::Guaranteed | SimEvent::Ordered);
      int id = gm->getOwner()->getId();
      ev->address.set(id, id);
      manager->postCurrentEvent(ev);
   }
   return true;
}

// retail 0x422680: the same for SimCameraOrbitEvent.
bool PlayerManager::onSimCameraOrbitEvent(const SimCameraOrbitEvent *event)
{
   SimSet *set = (SimSet *) manager->findObject(GhostManagerSetId);
   for (int i = 0; i < set->size(); i++)
   {
      Net::GhostManager *gm = (Net::GhostManager *) (*set)[i];
      SimCameraOrbitEvent *ev = new SimCameraOrbitEvent;
      *ev = *event;
      ev->flags.set(SimEvent::Guaranteed | SimEvent::Ordered);
      int id = gm->getOwner()->getId();
      ev->address.set(id, id);
      manager->postCurrentEvent(ev);
   }
   return true;
}

IMPLEMENT_PERSISTENT_TAG(CDAudioCommandEvent, CDAudioCommandEventType);

// reconstruction (retail 1.000, 0x422764)
void CDAudioCommandEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->write(command);
   bs->write(count);
   for (int i = 0; i < count; i++)
      bs->write(ids[i]);
}

// reconstruction (retail 1.000, 0x4227e4): the address is reset to the local PlayerManager after reading.
void CDAudioCommandEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   bs->read(&command);
   bs->read(&count);
   for (int i = 0; i < count; i++)
      bs->read(&ids[i]);
   address.set(PlayerManagerId);
}

IMPLEMENT_PERSISTENT_TAG(PreLoadEvent, PreLoadEventType);

// reconstruction (retail 1.000, 0x422874): the length goes as a whole int (the other events send a BYTE).
void PreLoadEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   int len = strlen(name);
   bs->write(len);
   if (len)
      bs->write(len, name);
   bs->write(value);
}

// reconstruction (retail 1.000, 0x4228f0)
void PreLoadEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   name[0] = 0;
   int len;
   bs->read(&len);
   if (len)
      bs->read(len, name);
   name[len] = 0;
   bs->read(&value);
   address.set(PlayerManagerId, 0);
}

