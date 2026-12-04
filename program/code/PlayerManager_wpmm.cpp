// Reconstruction (retail 1.000, PlayerManager block 0x41b64c-0x420f90): mission-flow members. NOT swapped: compile and
// per-function diff only (string literals and file statics belong to the whole 1999 file).
// No Tribes counterpart file; sibling for intent is tribes/program/code/PlayerManager.cpp. All names are guesses unless noted.
#include "simBase.h"
#include "simEv.h"
#include "simGame.h"
#include "console.h"
#include "tVector.h"

struct PlayerRep;                        // object at ClientRep+0xbc; byte +0x430 set at mission end

struct PlayerObjRep
{
   char pad000[0x430];
   bool missionEnded;                    // +0x430 GUESS (0.3)
};

struct ClientRep
{
   int id;                               // +0 (manager id of the client)
   char pad04[0xb0 - 0x04];
   int unknownB0;                        // +0xb0, cleared at mission end
   char padB4[0xb8 - 0xb4];
   bool wantsVehicle;                    // +0xb8 GUESS (0.3): at mission start the client gets a VehicleCreateRequestEvent
   char padB9[0xbc - 0xb9];
   PlayerObjRep *ownedObject;            // +0xbc GUESS (0.3)
   char padC0[0xc8 - 0xc0];
   bool unknownC8;                       // +0xc8, cleared by missionReset
};

// retail 1.000: constructor 0x4214d8 (eax this, edx manager id, ecx mission name), operator new size 0x60
class MissionInfoEvent : public SimEvent
{
public:
   char missionName[0x40];               // +0x20 GUESS (0.4): size from sizeof 0x60
   MissionInfoEvent(int managerId, const char *mission);
};

// retail 1.000: vtable 0x6b8e38, sizeof 32 (RTTI name GameStatusEvent: verified name), type 0x45d; constructor inline
class GameStatusEvent : public SimEvent
{
public:
   GameStatusEvent() { type = 0x45d; flags |= Guaranteed; flags |= Ordered; }
   DECLARE_PERSISTENT(GameStatusEvent);
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream);
};

// retail 1.000: vtable 0x6b8e04, sizeof 40 (RTTI name VehicleCreateRequestEvent: verified name), type 0x44c
class VehicleCreateRequestEvent : public SimEvent
{
public:
   int vehicleId;                        // +0x20 GUESS (0.3): -2 from the constructor
   int managerId;                        // +0x24 GUESS (0.4): the client's manager id
   VehicleCreateRequestEvent(int id = 0) { type = 0x44c; vehicleId = -2; managerId = id; }
   DECLARE_PERSISTENT(VehicleCreateRequestEvent);
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream);
};


static bool missionStarted;              // 0x6b764c GUESS (0.4): set when onMissionStart has run
static char curMission[64];              // 0x6b7654 GUESS (0.5): name of the mission being played / cycled to

// helper GUESS (0.4): retail copies the pointer before pushing strncpy's count, as an inlined function's parameter does
inline void setCurMission(const char *mission)
{
   strncpy(curMission, mission ? mission : "", 63);
   curMission[63] = 0;
}

// object 0x15 of a client-side manager; its member at retail 0x5af408 (eax this, edx int) is called with 0x72bf1.
// Class and function names are placeholders (GUESS 0.1): only the call shape is established.
class ClientObject15 : public SimObject
{
public:
   void fn5af408(int arg);
};

class PlayerManager : public SimObject
{
public:
   int missionEndCount;                  // +0x4c GUESS (0.4): incremented on every call of missionEnd
   bool missionEnded;                    // +0x50 GUESS (0.5): set once, guards the body of missionEnd
   bool missionStartRun;                 // +0x51 GUESS (0.5): the script onMissionStart has run
   char padA[0x468 - 0x54];
   Vector<ClientRep *> clients;          // +0x468 (array at +0x474)

   ClientRep *findClient(int id);        // 0x41d760 (52 B), name from Tribes' PlayerManager::findClient GUESS (0.6)
   void missionStart(int id);            // 0x41cac8
   void missionReset();                  // 0x41d86c
   void sendScores(int id);              // 0x41c340 (was clientReset (GUESS 0.2), 2026-12-04; PlayerManager_pa.cpp)
   void missionEnd();                    // 0x41dbd4
   void cycleToNextMission();            // 0x41de4c (name from the project's tables)
};

// reconstruction (retail 1.000, 0x41cac8, 504 B): for the client `id`: runs the script onMissionStart(id) the first time,
// sends every client a GameStatusEvent, then either handles a VehicleCreateRequestEvent for the client itself or sends
// the client message 0 addressed to object 0x275. Function name GUESS (0.4).
void PlayerManager::missionStart(int id)
{
   ClientRep *client = findClient(id);
   char buf[12];
   if (!client)
      return;
   if (!missionStartRun)
   {
      itoa(id, buf, 10);
      Console->executef(2, "onMissionStart", buf);
      missionStarted = true;
   }
   missionStartRun = true;
   // OPEN (stack slots only): retail has buf at [esp+8] and cl at [esp+0x14]; this compiles to cl at [esp+8] and buf
   // at [esp+0x10]. Tried without effect: buf in the inner block, all locals at function scope, the loop body as an
   // inline member taking the client or the index, the script call as an inline helper.
   for (int i = 0; i < clients.size(); i++)
   {
      ClientRep *cl = clients[i];
      GameStatusEvent *ev = new GameStatusEvent;
      ev->address.set(0x273, cl->id);
      manager->postCurrentEvent(ev);
   }
   if (client->wantsVehicle)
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
      ClientObject15 *obj = (ClientObject15 *) mgr->findObject(0x15);
      if (obj)
         obj->fn5af408(0x72bf1);
   }
   for (int i = 0; i < clients.size(); i++)
   {
      ClientRep *cl = clients[i];
      cl->unknownC8 = false;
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

// reconstruction (retail 1.000, 0x41dbd4, 264 B): runs the script onMissionEnd once, sends every client a
// SimMessageEvent (message 4, guaranteed and ordered) addressed to object 0x273 in the client's manager, then cycles.
// Function name GUESS (0.5).
void PlayerManager::missionEnd()
{
   missionEndCount++;
   if (missionEnded)
      return;
   missionEnded = true;
   Console->executef(1, "onMissionEnd");
   for (int i = 0; i < clients.size(); i++)
   {
      ClientRep *cl = clients[i];
      cl->unknownB0 = 0;
      sendScores(cl->id);
      SimMessageEvent *ev = new SimMessageEvent;
      ev->flags |= SimEvent::Guaranteed;
      ev->flags |= SimEvent::Ordered;
      ev->message = 4;
      ev->address.set(0x273, cl->id);
      manager->postCurrentEvent(ev);
      if (cl->ownedObject)
         cl->ownedObject->missionEnded = true;
   }
   cycleToNextMission();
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
      ClientRep *cl = clients[i];
      MissionInfoEvent *ev = new MissionInfoEvent(cl->id, curMission);
      manager->postCurrentEvent(ev);
   }
   SimMessageEvent::post(this, manager->getCurrentTime() + 0.5f, 9);
   Console->executef(2, "loadMission", curMission);
}
