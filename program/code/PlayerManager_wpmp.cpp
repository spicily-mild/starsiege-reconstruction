// Reconstruction (retail 1.000, PlayerManager block 0x41b64c-0x420f90): PlayerManager::processEvent, retail 0x41e00c, 6,660 B.
// NOT swapped: compile and per-function diff only (its literals 0x6b85c6-0x6b874d and the file statics belong to the whole
// 1999 file). Declarations as in the other member files (PlayerManager_wpma/wpmj/wpmd/wpmt.cpp); every name here is a GUESS
// (confidence in each comment) unless marked retail. Event class names: tables/event_types.csv (persist tags). Tag names:
// tables/tag_refs_retail.csv. The sibling for intent is tribes/program/code/PlayerManager.cpp (one switch on event->type).
// Case order below is the order of the case bodies in retail (Borland emits them in source order).
// STATE (2026-11-19, twelfth session): compiles to 6,736 B (retail 6,660 B with padding); funcdiff -S 95.3%, 26 hunks, all of
// them register allocation: retail keeps PlayerAdd's `ev` on the stack and gives registers to the squad loop (`mate` edi, `i`
// and `j` ebp) and to the preload event (edx); this build does the reverse and also registers the preload and CDAudio loop
// indices. Probes that did NOT change it: switch-scope declarations (Tribes style), function-scope `mate`/`i`, an inline
// PlayerAdd handler, dummy locals. Probes that did: making PlayerAdd's or CDAudio's `ev` volatile, or more uses of `mate`
// (priority by use count, with interference that is not the plain live range). PROGRESS_LOG, twelfth session.
#include "simBase.h"
#include "simEv.h"
#include "simGame.h"
#include "console.h"
#include "tVector.h"
#include "m_point.h"
#include "simTagDictionary.h"
#include "simResource.h"
#include "simPreLoadManager.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "simNetObject.h"

#define PlayerManagerId                 SimRangeNum(AppIdRange, 115)     // 0x273 (PlayerManagerEvents.h)

#define IDSTR_PM_JOINED                 0x5314d
#define IDSTR_PM_LEFT                   0x5314e
#define IDSTR_PM_END_WARN               0x5314f
#define IDSTR_SERVER_RESET              0x2008a
#define IDCV_60SEC_WARN                 0x72bf7
#define IDCV_30SEC_WARN                 0x72bf8

// event types (tables/event_types.csv)
#define SimCameraOrbitEventType         0x445
#define SimCameraEasyEventType          0x447
#define VehicleCreateRequestEventType   0x44c
#define PlayerAddEventType              0x44d
#define PlayerRemoveEventType           0x44e
#define PlayerReadyEventType            0x456
#define PlayerSelectVehicleEventType    0x457
#define PlayerInfoEventType             0x458
#define MissionInfoEventType            0x45b
#define GameStatusEventType             0x45d
#define MissionEndNotifyEventType       0x45e
#define ScoreColumnInfoEventType        0x45f
#define ScoreRowInfoEventType           0x460
#define ScoreInfoRequestEventType       0x461
#define PlayerResumeEventType           0x462
#define PlayerSuicideEventType          0x463
#define ServerPriorityMessageEventType  0x465
#define HostilitiesChangedEventType     0x468
#define HudMapViewOffsetEventType       0x46e
#define GameInfoEventType               0x46f
#define CDAudioCommandEventType         0x471
#define PreLoadEventType                0x472

int __cdecl stricmp(const char *, const char *);   // retail 0x671af8 (program/code/stdlib.asm in Tribes)

extern void chat41b59cSendDelayed(SimManager *manager, int sender, int target, const char *text, int x2, float delay);   // 0x41b59c, as chatHelpers_41b59c.cpp (was broadcastMessage (GUESS 0.2), 2026-12-04)
extern void chat41b5d8SendB(SimManager *manager, int sender, int target, const char *text, int x2);       // 0x41b5d8, as chatHelpers_41b59c.cpp (was broadcastSound (GUESS 0.2), 2026-12-04)
extern void censorString(char *text);    // 0x5596a4 ($pref::ChatCensor; in the chat file; GUESS 0.3)
namespace SimGui { extern void hudSetMode(bool a, bool b); }   // 0x509350 (hudManager.cpp; was the free stand-in setGuiFlags (GUESS 0.1), 2026-12-04)
extern void stopShellMusic();                // 0x55ac80 (cdAudio.cpp; was fn55ac80 (stand-in), 2026-12-04)
extern void exitToShell(bool abortCampaign);   // 0x53b7ec (playDelegate_p.h; was the stand-in closeDialog53b7ec)

extern bool gFlag_74d85c;                // retail 0x74d85c (another file's global; GUESS 0.1, as in PlayerManager_wpmc.cpp)
extern bool gHostilitiesChanged;         // retail 0x6b72e0 (another file's global; GUESS 0.2)
static int messageCounter = 0;           // 0x6b7650 (PlayerManager_wpma.cpp)
static char curMission[64];              // 0x6b7654 (PlayerManager_wpmm.cpp)
static int spawnLimit;                   // 0x6b7698 $server::SpawnLimit
static bool teamPlay;                    // 0x6b76b8 $server::TeamPlay
static BYTE allowedTeams;                // 0x6b76bb (PlayerManager_wpmc.cpp)

// the teams a player may join (BYTE; retail loads 0xf or the mask into a byte register, then widens it). Form GUESS (0.3).
inline BYTE teamMask() { return !teamPlay ? 0xf : allowedTeams; }

inline void setCurMission(const char *mission)   // PlayerManager_wpmm.cpp
{
   strncpy(curMission, mission ? mission : "", 63);
   curMission[63] = 0;
}

// retail 0x6e8448: a global object whose +0x50 is the pre-debrief cinematic's file name (GUESS 0.1)
struct MissionBriefInfo
{
   char pad[0x50];
   const char *debriefCinematic;         // +0x50
};
extern MissionBriefInfo *gMissionBriefInfo;

// retail 0x74c2cc / 0x74c2dc: the squad of the campaign player, slot 0 the player (another file's globals; GUESS 0.2)
struct SquadDef { char pad[0xc]; int aiData; };
struct SquadVehicle { char *data; int size; };
extern SquadDef *squadDefs[4];
extern SquadVehicle squadVehicles[4];

struct ScoreRep
{
   int numColumns;                       // +0
   char **scoreColumns;                  // +4
   int scoreSequence;                    // +8
   ScoreRep() { scoreColumns = NULL; scoreSequence = 0; numColumns = 0; }
   ~ScoreRep() { free(); }
   void alloc(int columns);              // 0x41b64c
   void free();                          // 0x41b68c
};

class VehicleAI { public: char pad[0xa4]; int unknownA4; };

class Vehicle : public SimNetObject      // retail RTTI: Vehicle (stub)
{
public:
   char pad[0x20d - sizeof(SimNetObject)];
   bool unknown20d;                      // +0x20d
   char pad20e[0x2f4 - 0x20e];
   VehicleAI *ai;                        // +0x2f4
   char pad2f8[0x314 - 0x2f8];
   int ownerManagerId;                   // +0x314 (PlayerManager_wpmd.cpp)
   char pad318[0x428 - 0x318];
   int team;                             // +0x428
   int unknown42c;                       // +0x42c

   void setOwner(int id) { ownerManagerId = id; }
   void setTeam(BYTE t) { team = t; setMaskBits(2); }
   void setUnknown42c(int v) { unknown42c = v; }
   void clearAIUnknown() { ai->unknownA4 = 0; }
   void sub_477ac8();                    // 0x477ac8 (was unlink (stand-in), 2026-12-04)
   void update4692dc();                  // 0x4692dc
   void setPilotId(int value);           // 0x47b0a8 (was unknown47b0a8 (stand-in), 2026-12-04; vehicle_p2ha.cpp)
   void sub_4793c4();                    // 0x4793c4 (was fn4793c4 (stand-in), 2026-12-04; vehicle_p1e.cpp)
};
extern Vehicle *loadVehicleFromMemory(int size, const void *data);   // 0x467da0 (retail name)

class J11A419a58 : public SimObject   // was PlayerPSC (GUESS), 2026-12-04: the swapped twin recon/twins/int/code/J11A419a58_419a58.cpp
{
public:
   void setNotifyObject(SimObject *obj);  // 0x419a58 (was setControlObject (GUESS 0.3), 2026-12-04)
};

class GhostManagerStub : public SimObject
{
public:
   void setScopeObject(Vehicle *obj);    // 0x6708f4 (Tribes name, Net::GhostManager; GUESS 0.4)
};

#include "actionCoordinator.h"   // ActionCoordinator (was a partial declaration here with only the members this file calls, W-046 2026-11-28)
class Object27c : public SimObject
{
public:
   struct Info { char pad[0x9e8]; int state; };
   char pad[0x4c - sizeof(SimObject)];
   Info *info;                           // +0x4c
   char pad50[0x54 - 0x50];
   bool unknown54;                       // +0x54
   bool isBusy() { return !unknown54 && info->state == 3; }
};
#include "forceScopeHandler_p.h"     // ForceScopeHandler (was the stand-in Object289 declared here; H-018)

class CDAudio : public SimObject         // retail RTTI: CDAudio 136 B
{
public:
   void playTracks(int count, const unsigned long *tracks);   // 0x55a69c (was play (stand-in), 2026-12-04; cdAudio.cpp)
   virtual void stop();                  // vtable +0x64
   void stopFaded();                     // 0x55a7d4 (was fn55a7d4 (stand-in), 2026-12-04)
   void clearPlaylist();                 // 0x55a7bc (was fn55a7bc (stand-in), 2026-12-04)
};

namespace SimGui
{
// SimGui::PlayDelegate: playDelegate_p.h (through actionCoordinator.h; was a stand-in with only onEscape here, W-046 2026-11-28)
};

struct ClientRep
{
   int id;                               // +0
   char name[64];                        // +0x04
   char address[32];                     // +0x44
   char squad[64];                       // +0x64
   BYTE team;                            // +0xa4
   int unknownA8;                        // +0xa8
   int unknownAC;                        // +0xac
   int spawns;                           // +0xb0
   int unknownB4;                        // +0xb4
   bool flagB8;                          // +0xb8
   Vehicle *playerObj;                   // +0xbc
   int unknownC0;                        // +0xc0
   J11A419a58 *psc;                       // +0xc4
   bool ready;                           // +0xc8
   ScoreRep score;                       // +0xcc
   int lastScoreSequence;                // +0xd8
   int vehicleDataSize;                  // +0xdc
   char *vehicleData;                    // +0xe0

   ClientRep();
   ~ClientRep() { delete [] vehicleData; }
};

inline ClientRep::ClientRep()
{
   id = 0;
   name[0] = 0;
   address[0] = 0;
   squad[0] = 0;
   team = 0;
   unknownA8 = 0;
   unknownAC = 0;
   spawns = 0;
   unknownB4 = 0;
   ready = false;
   flagB8 = true;
   playerObj = NULL;
   unknownC0 = 0;
   psc = NULL;
   vehicleDataSize = 0;
   vehicleData = 0;
   lastScoreSequence = -1;
}

// ---- events (layouts from PlayerManagerEvents.h and PlayerManager_e*.h)
class SimCameraOrbitEvent;
class SimCameraEasyEvent;
class ScoreColumnInfoEvent;
class ScoreRowInfoEvent;

class PlayerAddEvent : public SimEvent
{
public:
   int pid;                              // +0x20
   char name[64];                        // +0x24
   char name2[64];                       // +0x64
   int value1;                           // +0xa4
   int value2;                           // +0xa8
   int unused;                           // +0xac
   BYTE byteValue;                       // +0xb0
};
class PlayerRemoveEvent : public SimEvent { public: int pid; };
class VehicleCreateRequestEvent : public SimEvent { public: int vehicleId; int sourceId; };
class PlayerReadyEvent : public SimEvent
{
public:
   int playerId;                         // +0x20
   bool ready;                           // +0x24
   int value;                            // +0x28
   PlayerReadyEvent(int destManagerId = 0, int playerId = 0, bool ready = false);   // 0x421b90
};
class PlayerSelectVehicleEvent : public SimEvent { public: int dataSize; char *data; int vehicle; };
class PlayerInfoEvent : public SimEvent
{
public:
   char name[64];                        // +0x20
   char name2[64];                       // +0x60
   BYTE byteValue;                       // +0xa0
   int playerId;                         // +0xa4
   PlayerInfoEvent(int destManagerId = 0, int playerId = 0, const char *name = NULL, const char *name2 = NULL, BYTE byteValue = 0);   // 0x421608
};
class MissionInfoEvent : public SimEvent { public: char name[64]; };
class GameStatusEvent : public SimEvent { };
class MissionEndNotifyEvent : public SimEvent { public: char *message; };
class ScoreInfoRequestEvent : public SimEvent { public: int value1; int value2; };
class PlayerSuicideEvent : public SimEvent { public: int playerId; };
class ServerPriorityMessageEvent : public SimEvent { public: char message[256]; };
class HudMapViewOffsetEvent : public SimEvent { public: Point2F offset; };
class GameInfoEvent : public SimEvent { public: char text[0x400]; };
class HostilitiesChangedEvent { public: static void post(SimManager *manager, int destManagerId); };   // 0x422364

class CDAudioCommandEvent : public SimEvent
{
public:
   int command;                          // +0x20
   int count;                            // +0x24
   int ids[64];                          // +0x28
   CDAudioCommandEvent() { type = CDAudioCommandEventType; command = 1; count = 0; }
   DECLARE_PERSISTENT(CDAudioCommandEvent);
};

class PreLoadEvent : public SimEvent
{
public:
   char name[132];                       // +0x20
   int value;                            // +0xa4
   PreLoadEvent() {}
   PreLoadEvent(int managerId, const char *in_name)
   {
      type = PreLoadEventType;
      strncpy(name, in_name, 0x80);
      name[0x80] = 0;
      value = managerId;
      flags.set(SimEvent::Guaranteed);
      flags.set(SimEvent::Ordered);
   }
   DECLARE_PERSISTENT(PreLoadEvent);
};

class PlayerManager : public SimObject
{
   typedef SimObject Parent;
public:
   int missionSequence;                  // +0x4c
   bool missionEnded;                    // +0x50
   bool missionStartRun;                 // +0x51
   char pad52[0x458 - 0x52];
   Vector<int> cdTracks;                 // +0x458
   Vector<ClientRep *> clients;          // +0x468
   int numTeamColumns;                   // +0x478
   char pad47c[0x48c - 0x47c];
   int numPlayerColumns;                 // +0x48c
   char pad490[0x4a5 - 0x490];
   bool flag4a5;                         // +0x4a5

   bool processEvent(const SimEvent *event);   // 0x41e00c

   void queueMessage(const char *msg);   // 0x41b940
   void setMapViewOffset(Point2F offset);    // 0x41b9e8
   void sendScoreBoard(int id);          // 0x41c248
   void onScoreEvent(const ScoreRowInfoEvent *ev);       // 0x41c2f8
   void sendScores(int id);              // 0x41c340
   void sendScoreInfoRequest(int id);   // 0x41c460 (was sendEvent461 (GUESS), 2026-12-04; PlayerManager_pa.cpp)
   void onScoreBoardEvent(const ScoreColumnInfoEvent *ev);   // 0x41ca2c
   void makeUniqueName(const char *name, char *out);   // 0x41d54c
   ClientRep *findClient(int id);        // 0x41d760
   void missionReset();                  // 0x41d86c
   void missionEnd();                    // 0x41dbd4
   void enterWaitRoom();                 // 0x41dcdc
   void showPriorityMessageDialog();     // 0x41fa10
   void onPlayerReady(const PlayerReadyEvent *ev);   // 0x41fbd8
   void wait_4203f0(int id, int state);  // 0x4203f0
   void wait_4204f0(int id);             // 0x4204f0
   void wait_42055c(int id);             // 0x42055c
   void wait_4205d4(int id);             // 0x4205d4
   void wait_4206ac();                   // 0x4206ac
   void setPlayerVehicle(const void *data, int size, int playerId);   // 0x420778
   void setText(const char *in_text);    // 0x420e34
   bool onSimCameraEasyEvent(const SimCameraEasyEvent *event);     // 0x422578
   bool onSimCameraOrbitEvent(const SimCameraOrbitEvent *event);   // 0x422680
};

// reconstruction (retail 1.000, 0x41e00c, 6,660 B). Name: retail (vtable override). Structure from Tribes' sibling.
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
         ClientRep *rep = new ClientRep;
         rep->score.alloc(numPlayerColumns);
         rep->id = ev->pid;
         strcpy(rep->name, ev->name);
         strcpy(rep->squad, ev->name2);
         if (Console->getBoolVariable("$pref::ChatCensor", false))
         {
            censorString(rep->name);
            censorString(rep->squad);
         }
         rep->team = ev->byteValue;
         rep->unknownA8 = ev->value1;
         rep->unknownAC = ev->value2;
         rep->unknownB4 = 0;
         rep->playerObj = NULL;
         rep->vehicleDataSize = 0;
         rep->vehicleData = NULL;
         clients.push_back(rep);
         if (ev->pid != manager->getId())
         {
            char buf[256];
            const char *fmt = SimTagDictionary::getString(manager, IDSTR_PM_JOINED);
            sprintf(buf, fmt, rep->name);
            chat41b59cSendDelayed(manager, manager->getId(), 0, buf, 0, 0.0f);
         }
         wait_42055c(rep->id);
         break;
      }
      case PlayerRemoveEventType:
      {
         int id = ((const PlayerRemoveEvent *) event)->pid;
         for (Vector<ClientRep *>::iterator i = clients.begin(); i != clients.end(); i++)
            if ((*i)->id == id)
            {
               char buf[256];
               const char *fmt = SimTagDictionary::getString(manager, IDSTR_PM_LEFT);
               sprintf(buf, fmt, (*i)->name);
               chat41b59cSendDelayed(manager, manager->getId(), 0, buf, 0, 0.0f);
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
         ClientRep *rep = findClient(ev->playerId);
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
                  rep->playerObj->update4692dc();
               for (int i = 0; i < clients.size(); i++)
               {
                  ClientRep *cl = clients[i];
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
            ClientRep *rep = findClient(ev->playerId);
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
            ClientRep *rep = findClient(ev->sourceId);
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
            if (rep->vehicleDataSize && rep->vehicleData)
            {
               Vehicle *vehicle = loadVehicleFromMemory(rep->vehicleDataSize, rep->vehicleData);
               if (vehicle)
               {
                  vehicle->setOwner(ev->sourceId);
                  vehicle->setTeam(rep->team);
                  vehicle->update4692dc();
                  vehicle->setUnknown42c(!gFlag_74d85c ? ev->vehicleId : 0);
                  rep->playerObj = vehicle;
                  manager->addObject(vehicle);
                  rep->psc->setNotifyObject(vehicle);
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
                           mate->update4692dc();
                           mate->setUnknown42c(0);
                           mate->setPilotId(squadDefs[i]->aiData);
                           mate->assignName(names[i]);
                           mate->unknown20d = true;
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
               ClientRep *cl = clients[j];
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
                  case 0: cd->playTracks(ev->count, (const unsigned long *) ev->ids); break;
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
