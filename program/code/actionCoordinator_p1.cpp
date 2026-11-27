// Reconstruction (partial file p1 = HEAD of the ActionCoordinator file, Starsiege-only; retail 1.000 0x45915c-0x459750: chat helpers, find, constructor (vtable),
// onAdd, setConsoleEnabled, onDeleteNotify, clearRespawn, start, stop, onGameStart). The literal pool ends dword-aligned at 0x6bacbc. Names are GUESSES; see actionCoordinator.cpp for bounds and evidence.
// Reconstruction (retail 1.000), Starsiege-only: ActionCoordinator, with the two events it owns (FadeEvent, CameraLockFocusEvent) and the
// chat flood limiter. Written as ONE file in retail address order; the lead's swaps lines cut it into parts at function starts.
// Layout and member names: recon/include/actionCoordinator.h. EVERY NAME IS A GUESS (file name too: 0.3).
//
// Bounds (evidence): the file starts at 0x45915c, the first function after the SimContainer code (0x458fa8 + 436 B): three chat
// dispatcher helpers (0x45915c/0x459198/0x4591d0, called from here only), then 0x45920c (manager->findObject(0x275), the "find" of
// the coordinator, 24 callers in other files) and the constructor 0x459218. Its static initialiser (0x45aebc) builds the two
// Persistent::TaggedClass records at 0x6baad0 / 0x6bab68 (FadeEvent 0x45a, CameraLockFocusEvent 0x475) and the file's data runs
// from there (0x6baad0) through the string pool (0x6bac10 ".dtb .dtf .sae" default-argument literals, then the strings of the code)
// to the SimInputEvent / ActionCoordinator vtables (0x6bb140, 0x6bb174). The type descriptors in the middle of the code
// (0x45af64 HudMtrChatRecieve, 0x45b20c HudMtrCtrl ... up to Resource<GFXFont> 0x45bb1c) are communals this file needs for
// dynamic_cast<SimGui::HudMtrChatRecieve *> (object 0x27a, action TOGGLE_CHAT_DISPLAY): the inline destructors 0x45b1bc (HudMtrChatRecieve),
// 0x45b6c0 (HudMtrCtrl), 0x45b874 (HudBaseCtrl), 0x45b8f8 (ActiveCtrl) follow from the base chain of that type.
#include "grdBlock.h"          // for their literals only: retail _DATA has ".dtb", ".dtf", ".sae" before the first literal of the code (C38)
#include "grdFile.h"
#include "simAction.h"
#include "simBase.h"
#include "simGame.h"
#include "console.h"
#include "tVector.h"
#include "m_point.h"
#include "simTagDictionary.h"
#include "simGuiCanvas.h"
#include "simGuiCtrl.h"
#include "netCSDelegate.h"
#include "simGuiDelegate.h"
#include "simResource.h"
#include <dinput.h>
#include "PlayerManager.h"
#include "simGuiHudTimerEvent.h"
#include "actionCoordinator.h"
#include "SaveGame.h"                  // gSaveGame.flag16f0 at 0x74d85c (was the stand-in gFlag_74d85c)
#include <string.h>
#include <stdio.h>
#include <windows.h>

// globals of other files (GUESS names, as in esCSDelegate.cpp / PlayerManager.cpp)
// was `extern bool gFlag_74d85c;` (stand-in for 0x74d85c): it is gSaveGame.flag16f0 (SaveGame 0x74c16c + 0x16f0, sizeof 0x16f4 so gSaveGame2 0x74d860 follows)
struct CampaignInfo { char pad[0xfe80]; bool flagFE80; };
extern CampaignInfo *gCampaignInfo;      // 0x74c2fc
// 0x6c9400..0x6c9414: the DropPod file's parameters (DropPodParamEvent sets them; GUESS 0.2). Retail copies the first three dwords
// through one register (edx, the form of a Point3F struct copy) and the other three as scalars (ecx, edx, eax): a vector and three values.
struct DropPodParams { Point3F pos; int a; int b; int c; };
extern DropPodParams dropPodParams;
struct DropPodParamEvent : public SimEvent { Point3F pos; int a; int b; int c; };   // +0x20..+0x34 (retail RTTI DropPodParamEvent 56 B, event type 0x470)
extern Vehicle *findGhostPlayer(SimGroup *root);          // 0x478cc4 (vehicle_p1.cpp)
struct VehicleModeView
{
   char pad[0x210]; int mode210; char pad214[0x430 - 0x214]; char flag430;
   bool isAlive() { return mode210 == 0 && !flag430; }   // GUESS name
};
// the other objects of the manager that this file reaches by id (stand-ins; GUESS 0.1)
struct CameraEasyStub : public SimObject { char pad[0xb5 - sizeof(SimObject)]; bool flagB5; void sub_40a1ac(); void sub_4090f8(); };   // 0x40a1ac, 0x4090f8
struct CameraOrbitStub : public SimObject { char pad[0xec - sizeof(SimObject)]; bool flagEC; void sub_406bf4(); };                       // 0x406bf4
struct ClientObject15 : public SimObject { void fn5af408(int arg); };          // 0x5af408 (as in PlayerManager.cpp)
struct DelegateObject : public SimObject { void sub_53b518(); };                // 0x53b518 (GUESS 0.1)

namespace SimGui { bool hudSetTimer(SimManager *m, int slot, const char *label, float seconds, int countUp); }   // 0x52614c (simGuiHudTimer_p1.cpp)

// ---- 0x45915c-0x4591d0 (GUESS names 0.2): the chat dispatcher (object 0x286) takes eight values; three callers fill different ones
void chatSendDelayed(SimManager *manager, int sender, int target, const char *text, int x2, float delay)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, x2, 0, delay, 0, 0);
}

void chatSendB(SimManager *manager, int sender, int target, const char *text, int x2)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, 0, x2, 0.0f, 0, 0);
}

void chatSendC(SimManager *manager, int sender, int target, const char *text, int x2, int x3, int x4)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, x2, 0, 0.0f, x3, x4);
}

// 0x45920c
ActionCoordinator *ActionCoordinator::find(SimManager *manager)
{
   return (ActionCoordinator *) manager->findObject(ActionCoordinatorId);
}

// 0x459218
ActionCoordinator::ActionCoordinator() : chatTimes(5)
{
   id = ActionCoordinatorId;
   respawnPending = false;
   active = false;
   consoleEnabled = false;
   fadeTarget = 0;
   delegate = 0;
   fade.color = Point3F(0, 0, 0);
   lastMuteTime = 0;
}

// 0x4592a0 (slot 13)
bool ActionCoordinator::onAdd()
{
   return Parent::onAdd();
}

bool consoleEnabled;     // 0x71ee4c

// 0x4592a8 (scripting project name; called by GuiHiddenButton::onAction)
void setConsoleEnabled(bool on)
{
   consoleEnabled = on;
   if (consoleEnabled)
      Console->evaluate("Console::enable(true);", true, 0, 0);
   else
      Console->evaluate("Console::enable(false);", true, 0, 0);
}

// 0x4592e0 (slot 18; twin job12 J12Ci::onDeleteNotify)
void ActionCoordinator::onDeleteNotify(SimObject *object)
{
   if (object == delegate)
      delegate = 0;
}

// 0x4592f4 (GUESS name 0.2): clears the flag the vehicle code sets through 0x45990c
void ActionCoordinator::clearRespawn()
{
   respawnPending = false;
}


// 0x4592fc (GUESS name 0.3): the game starts (ESCSDelegate::playDemo and the connect path call it): loads the HUD layout the first time,
// and on a real (non-loopback) connection watches the delegate and posts a message to itself
void ActionCoordinator::start()
{
   active = true;
   Hud::HudLayout *layout = (Hud::HudLayout *) manager->findObject(0x27b);
   if (!layout)
   {
      FileRStream stream;
      if (stream.open("hudLayout.prf"))
      {
         layout = new Hud::HudLayout;
         layout->read(stream, 0, 0);
         stream.close();
         manager->addObject(layout);
      }
      else
         layout = Hud::HudLayout::get(manager);
      manager->assignId(layout, 0x27b);
   }
   if (!((StreamClientView *) manager->findObject(0x27c))->isPlayback())
   {
      Net::CSDelegate *d = (Net::CSDelegate *) manager->findObject(0x23);
      if (strcmp(d->getConnectionString(0x800), "LOOPBACK"))
      {
         delegate = d;
         deleteNotify(d);
         SimMessageEvent::post(this, manager->getCurrentTime() + 0.375f, 1);
      }
   }
}

// 0x4594b8 (GUESS name 0.3): the game ends: unregisters the action map, drops the HUD's vehicle and writes the HUD layout
void ActionCoordinator::stop()
{
   active = false;
   popActionMap();
   SimGui::HudManager *hud = dynamic_cast<SimGui::HudManager *>(manager->findObject(0x28b));
   if (hud)
      hud->setVehicle(0);
   Hud::HudLayout *layout = (Hud::HudLayout *) manager->findObject(0x27b);
   if (layout)
   {
      FileWStream stream(true);
      stream.open("hudLayout.prf");
      layout->write(stream, 0, 0);
      stream.close();
   }
   delegate = 0;
}

static inline PlayerManager *findPM(SimManager *m) { return dynamic_cast<PlayerManager *>(m->findObject(0x273)); }   // GUESS: an inline helper

// 0x459560 (GUESS name 0.3): leaving the wait room / loading screen into the game: back to the play screen, the action map and the
// cameras are made, the PlayerManager is told (message 7) and a fade in starts
void ActionCoordinator::onGameStart()
{
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   if (canvas->getContentControl()->getTag() == IDGUI_WAIT_ROOM || canvas->getContentControl()->getTag() == IDBMP_LOADING)
   {
      canvas->onMessage(0, IDGUI_PLAY);
      Console->evaluate("GoToSimRes();", false, 0, 0);
      Console->evaluate("flushTextureCache(simCanvas);", false, 0, 0);
      Console->evaluate("clientCursorOff();", true, 0, 0);
      if (manager->findObject(0x28b))
      {
         pushActionMap();
         deleteCameras();
         createCameras();
      }
      if (findPM(manager))
      {
         SimMessageEvent::post(findPM(manager), 7);
      }
   }
   fade.mode = 1;
   fade.color = Point3F(0, 0, 0);
   fade.start = manager->getCurrentTime() + 2.0f;
   if (!gSaveGame.flag16f0)
      fade.duration = 1.2f;
   else
      fade.duration = 3.0f;
}

