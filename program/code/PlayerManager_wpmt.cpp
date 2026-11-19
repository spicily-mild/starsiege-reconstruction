// Reconstruction (time-boxed work file "wpmt"): members of the Starsiege PlayerManager, retail 1.000 block 0x4201bc-0x420f90.
// NOT swapped: the functions use string literals and file statics; the check is per-function (funcdiff at the retail address).
// All function and member names here are GUESSES unless a comment says otherwise; offsets and sizes are from retail.
#include "simBase.h"
#include "console.h"
#include "tVector.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "simGame.h"

struct ClientRep
{
   int id;                               // +0
   char name[0xa4 - 0x04];               // +4 (printed with %-25s) GUESS 0.6
   BYTE team;                            // +0xa4 GUESS 0.5 (passed to 0x4193d0 with the manager; printed under "Team")
   char pad_a5[3];
   int kills;                            // +0xa8 GUESS 0.6 (column "Kills")
   int deaths;                           // +0xac GUESS 0.6 (column "Deaths")
   int unknown_b0;
   int ping;                             // +0xb4 GUESS 0.6 (column "Ping")
};

// minimal declarations: only size and constructor signature matter here
class MissionEndNotifyEvent : public SimEvent
{
public:
   char pad[0x24 - sizeof(SimEvent)];
   MissionEndNotifyEvent(int destManagerId, int value);
};
class PlayerSelectVehicleEvent : public SimEvent
{
public:
   char pad[0x2c - sizeof(SimEvent)];
   PlayerSelectVehicleEvent(int destManagerId, int in_playerId, int a, int b);
};
class PlayerInfoEvent : public SimEvent
{
public:
   char pad[0xa8 - sizeof(SimEvent)];
   PlayerInfoEvent(int destManagerId, int in_playerId, const char *in_name, const char *in_name2, BYTE in_byteValue);
};

// retail RTTI 0x4237b8: PlayerSuicideEvent, 36 B, base SimEvent, vtable 0x6b8d34. The constructor is inline in 0x420354.
// Member name playerId: GUESS 0.5.
class PlayerSuicideEvent : public SimEvent
{
public:
   int playerId;                         // +0x20
   PlayerSuicideEvent(int in_playerId = 0)
   {
      type = 0x463;
      playerId = in_playerId;
      flags.set(Guaranteed);
      flags.set(Ordered);
      address.set(0x273, 0x800);
   }
   DECLARE_PERSISTENT(PlayerSuicideEvent);
};

// Event with vtable 0x6b8d9c, type 0x46f, 0x420 B: a 0x400-character text for one client's manager. The constructor is
// inline in 0x420e34. Class name GameInfoEvent is from the retail RTTI (0x423c18, 1056 B); text: GUESS 0.4.
class GameInfoEvent : public SimEvent
{
public:
   char text[0x400];                     // +0x20
   GameInfoEvent(int managerId = 0, const char *in_text = NULL)
   {
      type = 0x46f;
      flags.set(Guaranteed);
      flags.set(Ordered);
      address.set(0x273, managerId);
      if (in_text && *in_text)
      {
         strncpy(text, in_text, 0x3ff);
         text[0x3ff] = 0;
      }
      else
         text[0] = 0;
   }
   DECLARE_PERSISTENT(GameInfoEvent);
};

// retail 0x4201e0: declarations for the squad refresh. All names GUESSES 0.2; only shapes matter.
struct SquadSlot
{
   char pad[0x10];
   bool active;                          // +0x10
};
extern SquadSlot *gSquadSlots[4];        // retail 0x74c2cc
class Vehicle : public SimObject    // dynamic_cast target; retail type descriptor 0x40764c is Vehicle (RTTI; real base SimMovement)
{
public:
   void squad_47826c();                  // retail 0x47826c
};
class SquadTable                         // object at retail 0x74c16c
{
public:
   void clear(int index);                         // retail 0x556fd4
   void set(int index, Vehicle *vehicle);    // retail 0x557000
};
extern SquadTable gSquadTable;

extern bool gFlag_74d85c;                // retail 0x74d85c, GUESS 0.1

// SimGui::WaitRoomDelegate (class name from the retail vtable names; the dynamic_cast target of the canvas delegate).
// Member-function names are GUESSES 0.2; only the signatures matter here.
namespace SimGui
{
class WaitRoomDelegate : public Delegate
{
public:
   void wr_53de1c(int tag);              // retail 0x53de1c
   void wr_53def4(int id, int state);    // retail 0x53def4
   void wr_53e040(int id);               // retail 0x53e040
   void wr_53e0c0(int id);               // retail 0x53e0c0
   void wr_53e130(int id);               // retail 0x53e130
   void wr_53e188(int id);               // retail 0x53e188
   void wr_53e1d0();                     // retail 0x53e1d0
   void wr_53e1ec(void *data);           // retail 0x53e1ec
};
};

// WORKAROUND, not a reconstruction of the 1999 declaration: retail 0x4203f0 calls slot 151 (+0x25c) of the SimGui::Canvas
// vtable (retail 0x6f5e40, 153 slots; the slot holds 0x5b6108) with (NULL, 0x186b3). recon/include/simGuiCanvas.h declares
// no virtual there (its onMessage / handleDLGMessage are non-virtual), and this run may not edit shared headers, so the
// call goes through a shim class with 151 dummy virtuals. LEAD for the headers owner: make that member virtual.
#define SHIM_V1(n)  virtual void pad##n();
#define SHIM_V10(n) SHIM_V1(n##0) SHIM_V1(n##1) SHIM_V1(n##2) SHIM_V1(n##3) SHIM_V1(n##4) SHIM_V1(n##5) SHIM_V1(n##6) SHIM_V1(n##7) SHIM_V1(n##8) SHIM_V1(n##9)
class CanvasSlot151Shim
{
public:
   SHIM_V10(0) SHIM_V10(1) SHIM_V10(2) SHIM_V10(3) SHIM_V10(4) SHIM_V10(5) SHIM_V10(6) SHIM_V10(7) SHIM_V10(8) SHIM_V10(9)
   SHIM_V10(10) SHIM_V10(11) SHIM_V10(12) SHIM_V10(13) SHIM_V10(14)
   SHIM_V1(150)
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // slot 151; name GUESS 0.3 (header comment: "root handles IDGUI and IDCMD messages")
};

const char *getTeamName(BYTE team, SimManager *manager);   // retail 0x4193d0, name GUESS 0.4
extern int gSelectVehicleA;              // retail 0x74c2dc GUESS 0.2
extern int gSelectVehicleB;              // retail 0x74c2e0 GUESS 0.2

class PlayerManager : public SimObject
{
public:
   char pad0[0x58 - sizeof(SimObject)];
   char data58[0x468 - 0x58];            // +0x58: passed by address to WaitRoomDelegate 0x53e1ec (0x420710)
   Vector<ClientRep *> clients;          // +0x468 (array at +0x474)

   void setReady(bool ready);            // retail 0x41d818, name GUESS 0.3
   void selectVehicle();                 // 0x4201bc
   void sendSelectVehicle(int a, int b); // 0x4202b0 (name from the project's name table)
   void sendPlayerInfo(const char *name, const char *name2, BYTE value);  // 0x4202f0
   void refreshSquad();                  // 0x4201e0
   void suicide();                       // 0x420354
   void wait_4203f0(int id, int state);
   void wait_4204f0(int id);
   void wait_42055c(int id);
   void wait_4205d4(int id);
   void wait_420640(int id);
   void wait_4206ac();
   void wait_420710();
   void setText(const char *in_text);    // 0x420e34
   void listPlayers();                   // 0x420d6c
   void missionEndNotify(int value);     // 0x420de0
};

// reconstruction (retail 1.000, 0x4201bc): name GUESS 0.3
void PlayerManager::selectVehicle()
{
   sendSelectVehicle(gSelectVehicleA, gSelectVehicleB);
   setReady(true);
}

// reconstruction (retail 1.000, 0x4201e0): for each of the four squad slots, looks the squad member up by name in the
// server manager ("PlayerSquad\\player", "PlayerSquad\\squadmate1".."3"; the name table 0x6b7700 is copied to the stack inside the loop). Name GUESS 0.2.
void PlayerManager::refreshSquad()
{
   SimManager *serverManager = SimGame::get()->getManager(SimGame::SERVER);
   for (int i = 0; i < 4; i++)
   {
      if (gSquadSlots[i] && gSquadSlots[i]->active)
      {
         const char *names[4] = { "PlayerSquad\\player", "PlayerSquad\\squadmate1", "PlayerSquad\\squadmate2", "PlayerSquad\\squadmate3" };
         Vehicle *vehicle = dynamic_cast<Vehicle *>(serverManager->findObject(names[i]));
         if (vehicle)
         {
            vehicle->squad_47826c();
            gSquadTable.set(i, vehicle);
         }
         else
         {
            gSquadSlots[i]->active = false;
            gSquadSlots[i] = NULL;
            gSquadTable.clear(i);
         }
      }
      else
      {
         gSquadSlots[i] = NULL;
         gSquadTable.clear(i);
      }
   }
}

// reconstruction (retail 1.000, 0x4202b0)
void PlayerManager::sendSelectVehicle(int a, int b)
{
   PlayerSelectVehicleEvent *evt = new PlayerSelectVehicleEvent(0x800, manager->getId(), a, b);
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
      ((CanvasSlot151Shim *) canvas)->onMessage(NULL, 0x186b3);
      del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
      del->wr_53de1c(0x1fcd7);
   }
   if (del)
   {
      del->wr_53def4(id, state);
      del->wr_53e040(id);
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
      del->wr_53e040(id);
}

void PlayerManager::wait_42055c(int id)
{
   if (manager->isServer())
      return;
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::WaitRoomDelegate *del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   if (del)
   {
      del->wr_53e0c0(id);
      del->wr_53e188(id);
   }
}

void PlayerManager::wait_4205d4(int id)
{
   if (manager->isServer())
      return;
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::WaitRoomDelegate *del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   if (del)
      del->wr_53e130(id);
}

void PlayerManager::wait_420640(int id)
{
   if (manager->isServer())
      return;
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::WaitRoomDelegate *del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   if (del)
      del->wr_53e188(id);
}

void PlayerManager::wait_4206ac()
{
   if (manager->isServer())
      return;
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::WaitRoomDelegate *del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   if (del)
      del->wr_53e1d0();
}

void PlayerManager::wait_420710()
{
   if (manager->isServer())
      return;
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::WaitRoomDelegate *del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   if (del)
      del->wr_53e1ec(data58);
}

// reconstruction (retail 1.000, 0x420d6c): name GUESS 0.4 (console listing of the players)
void PlayerManager::listPlayers()
{
   Console->printf("Id Name Team Kills Deaths Ping");
   for (int i = 0; i < clients.size(); i++)
   {
      ClientRep *cl = clients[i];
      Console->printf("%d %-25s %-25s %3d %3d %3d", cl->id, cl->name, getTeamName(cl->team, manager), cl->kills, cl->deaths, cl->ping);
   }
}

// reconstruction (retail 1.000, 0x420de0): name GUESS 0.4 (one MissionEndNotifyEvent per player)
void PlayerManager::missionEndNotify(int value)
{
   for (int i = 0; i < clients.size(); i++)
   {
      ClientRep *cl = clients[i];
      MissionEndNotifyEvent *evt = new MissionEndNotifyEvent(cl->id, value);
      manager->postCurrentEvent(evt);
   }
}

// reconstruction (retail 1.000, 0x420e34): keeps a text of up to 0x3ff characters at +0x58; on the server manager it is
// sent to every player as an event (type 0x46f), elsewhere the wait room delegate is told (0x420710). Name GUESS 0.2.
void PlayerManager::setText(const char *in_text)
{
   if (gFlag_74d85c)
   {
      data58[0] = 0;
      return;
   }
   if (in_text)
   {
      strncpy(data58, in_text, 0x3ff);
      data58[0x3ff] = 0;
   }
   else
      data58[0] = 0;
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      for (int i = 0; i < clients.size(); i++)
      {
         ClientRep *cl = clients[i];
         GameInfoEvent *evt = new GameInfoEvent(cl->id, data58);
         manager->postCurrentEvent(evt);
      }
   }
   else
      wait_420710();
}
