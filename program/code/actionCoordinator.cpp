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
#include "soundFX.h"            // Sfx::Manager::play 0x5af408 (was the stand-in ClientObject15::fn5af408, 2026-12-04)
#include "simCameraEasy_p.h"     // SimCameraEasy::clearMode 0x40a1ac, loadSae 0x4090f8 (were the stand-ins CameraEasyStub::sub_40a1ac / sub_4090f8, 2026-12-04)
#include "vehicle_p.h"           // Vehicle (the dynamic_cast in onSimActionEvent); was the stub of hudManager_p.h (W-046)
#include <string.h>
#include <stdio.h>
#include <windows.h>

// globals of other files (GUESS names, as in esCSDelegate.cpp / PlayerManager.cpp)
extern bool gFlag_74d85c;                // 0x74d85c (the campaign flag)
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
// CameraEasyStub (0x40a1ac sub_40a1ac, 0x4090f8 sub_4090f8) was replaced by the real SimCameraEasy (clearMode, loadSae; flagB5 = active), 2026-12-04
struct CameraOrbitStub : public SimObject { char pad[0xec - sizeof(SimObject)]; bool flagEC; void sub_406bf4(); };                       // 0x406bf4
// was ClientObject15::fn5af408 (stand-in, 0x5af408): now Sfx::Manager::play(DWORD), 2026-12-04
// was DelegateObject::sub_53b518 (stand-in, 0x53b518; unused here): now PlayDelegate::onEscape (playDelegate_p.h), 2026-12-04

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
   if (!gFlag_74d85c)
      fade.duration = 1.2f;
   else
      fade.duration = 3.0f;
}

// 0x459750 (GUESS name 0.3): the same after a pause or a dialog (map view, input config): back to play, focus the player's camera
void ActionCoordinator::onGameResume()
{
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   if (canvas->getContentControl()->getTag() == IDGUI_WAIT_ROOM || canvas->getContentControl()->getTag() == IDBMP_LOADING ||
       canvas->getContentControl()->getTag() == IDGUI_MAP_VIEW || canvas->getContentControl()->getTag() == IDGUI_INPUT_CONFIG)
   {
      canvas->onMessage(0, IDGUI_PLAY);
      Console->evaluate("GoToSimRes();", false, 0, 0);
      Console->evaluate("flushTextureCache(simCanvas);", false, 0, 0);
      Console->evaluate("clientCursorOff();", true, 0, 0);
   }
   VehicleModeView *player = (VehicleModeView *) findGhostPlayer(manager);
   if (player && player->isAlive())
      Console->evaluate("focusCamera(\"player\");", true, 0, 0);
   else
      Console->evaluate("focusCamera(\"orbitCamera\");", true, 0, 0);
   if (Console->getBoolVariable("$Gui::ResumeNoFade", false))
   {
      fade.color = Point3F(0, 0, 0);
      fade.mode = 1;
      fade.duration = 0;
      fade.start = 0;
   }
   else
   {
      fade.color = Point3F(0, 0, 0);
      fade.mode = 1;
      fade.duration = 3.0f;
      fade.start = 0;
   }
   Console->setBoolVariable("$Gui::ResumeNoFade", false);
}

// 0x45990c (GUESS name 0.2): called by the vehicle (Vehicle::onGroupAdd path) when the local player gets a vehicle
void ActionCoordinator::sub_45990c(Vehicle *)
{
   StreamClientView *client = (StreamClientView *) manager->findObject(0x27c);
   if (!client->isPlayback())
      pushActionMap();
   respawnPending = true;
}

// 0x459940 (slot 8)
bool ActionCoordinator::processEvent(const SimEvent *event)
{
   if (!active)
      return false;
   switch (event->type)
   {
      case 0x40b:
         return onSimActionEvent((const SimActionEvent *) event);
      case 0x45a:
      {
         const FadeEvent *fe = (const FadeEvent *) event;
         if (fe->target == fadeTarget)
            fade = fe->fade;
         break;
      }
      case 0x403:
         pushActionMap();
         break;
      case 0x402:
         popActionMap();
         break;
      case 0x401:
      {
         switch (((const SimMessageEvent *) event)->message)
         {
            case 0:
               onGameStart();
               break;
            case 1:
               if (delegate)
               {
                  float secs = 0.001L * (long double) (GetTickCount() - delegate->getLastReceivedTick());
                  SimGui::HudBitmapCtrl *hint = (SimGui::HudBitmapCtrl *) manager->findObject(0x276);
                  if (hint)
                     hint->setLagging(secs > 0.75f);
                  SimMessageEvent::post(this, manager->getCurrentTime() + 0.375f, 1);
               }
               break;
         }
         break;
      }
      case 0x46a:
      {
         const HudTimerEvent *te = (const HudTimerEvent *) event;
         int i = 0;
         int slots = te->slot;
         for (int m = 1; m != 8; i++, m += m)
            if ((slots & m) && SimGui::hudSetTimer(manager, i, te->label, te->seconds, te->countUp))
               break;
         break;
      }
      case 0x470:
      {
         const DropPodParamEvent *de = (const DropPodParamEvent *) event;
         dropPodParams.pos = de->pos;
         dropPodParams.a = de->a;
         dropPodParams.b = de->b;
         dropPodParams.c = de->c;
         break;
      }
      case 0x475:
      {
         const CameraLockFocusEvent *ce = (const CameraLockFocusEvent *) event;
         Console->setBoolVariable("$camera::lockFocus", ce->lock);
         break;
      }
      default:
         return Parent::processEvent(event);
   }
   return true;
}

// 0x459b98 (GUESS name 0.3): during a playback (recording shown) the action ends it
void ActionCoordinator::endPlaybackIfPlaying()
{
   StreamClientView *client = (StreamClientView *) manager->findObject(0x27c);
   if (client)
   {
      if (client->isPlayback())
      {
         Net::PacketStream *ps = (Net::PacketStream *) manager->findObject(0x800);
         if (ps)
            ps->endPlayback();
      }
   }
}

// 0x459be8 (GUESS name 0.4; 2560 B): the handler of the game actions of gameActions.sae. The case bodies lie in retail in the order below
// (the jump table 0x7a1e9.. points into them), so the source order is that of the retail code, not of the action ids.
bool ActionCoordinator::onSimActionEvent(const SimActionEvent *event)
{
   bool playback = ((StreamClientView *) manager->findObject(0x27c))->isPlayback();
   SimGui::Canvas *canvas;
   SimGui::Control *top;
   switch (event->action)
   {
      case IDACTION_PAUSE:
         if (!gFlag_74d85c)
            break;
         if (playback)
            break;
         Console->evaluate("guiPushDialog(simCanvas, \"Pause.dlg\");", false, 0, 0);
         break;
      case IDACTION_RESPAWN:
         if (playback)
         {
            endPlaybackIfPlaying();
            break;
         }
         if (!respawnPending)
            break;
         {
            VehicleCreateRequestEvent *ev = new VehicleCreateRequestEvent(manager->getId());
            ev->address.set(0x273, 0x800);
            manager->postCurrentEvent(ev);
         }
         respawnPending = false;
         break;
      case IDACTION_PILOT_CAMERA:
         if (!playback || !gFlag_74d85c || gCampaignInfo->flagFE80)
            Console->evaluate("playerFocusCamera(\"player\");", false, 0, 0);
         break;
      case IDACTION_EASY_CAMERA:
      {
         if (playback && gFlag_74d85c && !gCampaignInfo->flagFE80)
            break;
         StreamClientView *pc = (StreamClientView *) manager->findObject(0x27c);
         bool pb2;
         if (pc)
         {
            if (pc->isPlayback())
               pb2 = true;
            else
               pb2 = false;
         }
         else
            pb2 = false;
         if (consoleEnabled && (gFlag_74d85c || pb2))
         {
            SimCameraEasy *cam = (SimCameraEasy *) manager->findObject("easyCamera");
            if (cam && cam->active)
            {
               cam->clearMode();
               cam->loadSae();
            }
            Console->evaluate("playerFocusCamera(\"easyCamera\");", false, 0, 0);
         }
         break;
      }
      case IDACTION_FLY_CAMERA:
         if ((!playback || !gFlag_74d85c || gCampaignInfo->flagFE80) && consoleEnabled)
            Console->evaluate("playerFocusCamera(\"flyCamera\");", false, 0, 0);
         break;
      case IDACTION_ORBIT_CAMERA:
         if (!playback || !gFlag_74d85c || gCampaignInfo->flagFE80)
         {
            CameraOrbitStub *cam = (CameraOrbitStub *) manager->findObject("orbitCamera");
            if (cam)
            {
               if (cam->flagEC)
               {
                  StreamClientView *pc = (StreamClientView *) manager->findObject(0x27c);
                  VehicleView *v = (VehicleView *) pc->controlObject;
                  if (!v || v->mode210 != 0 || v->flag430 != 0 || !cameraState)
                     cam->sub_406bf4();
                  else
                     v->slot66();
               }
               else
                  Console->evaluate("playerFocusCamera(\"orbitCamera\");", false, 0, 0);
            }
         }
         break;
      case IDACTION_COLLISION_DETAIL:
         if (consoleEnabled)
            Console->evaluate("collisionDetail();", false, 0, 0);
         break;
      case IDACTION_DROP_IN_GAME:
         if (!playback)
            Console->evaluate("drop();", false, 0, 0);
         break;
      case IDACTION_OUTLINE:
         if (consoleEnabled)
            Console->evaluate("messageCanvasDevice(simCanvas, outline);", false, 0, 0);
         break;
      case IDACTION_EXIT_SIM:
         if (playback)
            endPlaybackIfPlaying();
         else
         {
            canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
            SimGui::PlayDelegate *d = dynamic_cast<SimGui::PlayDelegate *>(canvas->getDelegate());
            if (d)
               d->onEscape();
         }
         break;
      case IDACTION_TOGGLE_HUD_CONFIG:
      {
         SimObject *hud = manager->findObject(0x28b);
         if (hud)
            hud->processEvent(event);
         break;
      }
      case IDACTION_TOGGLE_PREF_CONFIG:
         canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
         top = canvas->getTopDialog();
         if (!top)
         {
            Console->evaluate("GuiPushDialog(simCanvas,\"Prefs.dlg\");", false, 0, 0);
            break;
         }
         if (top->getTag() == IDHUD_SIM_PREF)
            canvas->onMessage(0, IDDLG_CANCEL);
         break;
      case IDACTION_TELL_TARGET:
         if (gFlag_74d85c)
            break;
         if (playback)
            break;
         canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
         top = canvas->getTopDialog();
         if (!top)
         {
            SimGui::HudManager *hud = (SimGui::HudManager *) manager->findObject(0x28b);
            if (hud)
            {
               PlayerView *self = (PlayerView *) hud->player;
               if (self)
               {
                  Vehicle *target = dynamic_cast<Vehicle *>(self->targetObj);
                  if (target && self->field610)
                  {
                     Console->setIntVariable("$Tell::Target", ((TargetView *) target)->ghostId);
                     Console->setIntVariable("$Tell::Type", IDSTR_TELL_TARGET);
                     Console->evaluate("GuiPushDialog(simCanvas,\"Chat.dlg\");", false, 0, 0);
                     break;
                  }
               }
            }
            Sfx::Manager *o15 = (Sfx::Manager *) manager->findObject(0x15);
            if (o15)
               o15->play((DWORD)IDSFX_NO_TARGET);
            break;
         }
         if (top->getTag() != IDDLG_CHAT)
            break;
         if (Console->getIntVariable("$Tell::Type", 0) == IDSTR_TELL_TARGET)
            canvas->onMessage(0, IDDLG_CANCEL);
         break;
      case IDACTION_TELL_TEAM:
         if (gFlag_74d85c)
            break;
         if (playback)
            break;
         canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
         top = canvas->getTopDialog();
         if (!top)
         {
            Console->setIntVariable("$Tell::Type", IDSTR_TELL_TEAM);
            Console->evaluate("GuiPushDialog(simCanvas,\"Chat.dlg\");", false, 0, 0);
            break;
         }
         if (top->getTag() != IDDLG_CHAT)
            break;
         if (Console->getIntVariable("$Tell::Type", 0) == IDSTR_TELL_TEAM)
            canvas->onMessage(0, IDDLG_CANCEL);
         break;
      case IDACTION_TELL_ALL:
         if (gFlag_74d85c)
            break;
         if (playback)
            break;
         canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
         top = canvas->getTopDialog();
         if (!top)
         {
            Console->setIntVariable("$Tell::Type", IDSTR_TELL_ALL);
            Console->evaluate("GuiPushDialog(simCanvas,\"Chat.dlg\");", false, 0, 0);
            break;
         }
         if (top->getTag() != IDDLG_CHAT)
            break;
         if (Console->getIntVariable("$Tell::Type", 0) == IDSTR_TELL_ALL)
            canvas->onMessage(0, IDDLG_CANCEL);
         break;
      case IDACTION_TOGGLE_SCOREBOARD:
      {
         if (playback)
            break;
         canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
         top = canvas->getTopDialog();
         if (!gFlag_74d85c)
         {
            if (!top)
            {
               Console->evaluate("GuiPushDialog(simCanvas,\"ScoreBoard.dlg\");", false, 0, 0);
               break;
            }
            if (top->getTag() == IDDLG_SCORE_BOARD)
               canvas->onMessage(0, IDDLG_CANCEL);
            break;
         }
         if (!top)
         {
            Console->evaluate("GuiPushDialog(simCanvas,\"HudObjectives.dlg\");", false, 0, 0);
            break;
         }
         if (top->getTag() == IDDLG_HUD_OBJECTIVES)
            canvas->onMessage(0, IDDLG_CANCEL);
         break;
      }
      case IDACTION_TOGGLE_CHAT_DISPLAY:
      {
         SimGui::HudMtrChatRecieve *chat = dynamic_cast<SimGui::HudMtrChatRecieve *>(manager->findObject(0x27a));
         if (!chat)
            break;
         SimMessageEvent::post(chat, IDACTION_TOGGLE_CHAT_DISPLAY);
         break;
      }
      case IDACTION_QUICKCHAT:
         if (chatFlooded())
            break;
         if (gFlag_74d85c)
            break;
         if (playback)
            break;
         Console->evaluatef("QuickChat%i();", (int) event->fValue);
         break;
      default:
         return false;
   }
   return true;
}

// 0x45a5e8 (GUESS name 0.3): binds the keys of the play screen into the map: Esc = exit sim, Ctrl-E = easy camera, Ctrl-F = fly camera
void ActionCoordinator::mapActions()
{
   if ((bool) actionMap)
   {
      SimInputEvent ie;
      ie.deviceInst = 0;
      ie.deviceType = SI_KEYBOARD;
      ie.objType = SI_KEY;
      ie.objInst = 1;
      ie.action = SI_MAKE;
      ie.modifier = 0;
      SimActionEvent ae;
      ae.action = IDACTION_EXIT_SIM;
      ae.fValue = 1.0f;
      ae.deadZone = 0;
      ae.scale = 0;
      actionMap->mapEvent(&ie, &ae, 1);
      if (isConsoleEnabled)                  // sic: the function's address, not a call (retail tests the address 0x45afc8)
      {
         ie.modifier = SI_CTRL;
         ie.objInst = 0x12;
         ae.action = IDACTION_EASY_CAMERA;
         actionMap->mapEvent(&ie, &ae, 1);
         ie.objInst = 0x21;
         ae.action = IDACTION_FLY_CAMERA;
         actionMap->mapEvent(&ie, &ae, 1);
      }
   }
}

// 0x45a728 (GUESS name 0.3): takes the Esc key out of the map again (make and break)
void ActionCoordinator::unmapActions()
{
   if ((bool) actionMap)
   {
      SimInputEvent ie;
      ie.deviceInst = 0;
      ie.deviceType = SI_KEYBOARD;
      ie.objType = SI_KEY;
      ie.objInst = 1;
      ie.action = SI_MAKE;
      ie.modifier = 0;
      actionMap->unmapEvent(&ie);
      ie.action = SI_BREAK;
      actionMap->unmapEvent(&ie);
   }
}

// 0x45a7d0 (GUESS name 0.3): loads gameActions.sae the first time, binds the keys and puts the map on the action handler (object 1)
void ActionCoordinator::pushActionMap()
{
   if (!(bool) actionMap)
      actionMap = SimResource::get(manager)->load("gameActions.sae", true);
   if ((bool) actionMap)
   {
      mapActions();
      SimActionHandler::find(manager)->push(this, actionMap);
   }
}

// 0x45a894 (GUESS name 0.3)
void ActionCoordinator::popActionMap()
{
   if ((bool) actionMap)
      SimActionHandler::find(manager)->pop(this, actionMap);
}

// 0x45a8e8 (GUESS name 0.4: strings "orbitCamera", "splineCamera", "flyCamera", "easyCamera"): makes the four cameras that do not exist yet and
// hands the easy camera to the HUD manager's control
void ActionCoordinator::createCameras()
{
   if (!manager->findObject("orbitCamera"))
   {
      SimManager *m = manager;
      SimCameraOrbit *cam = new SimCameraOrbit;
      m->addObject(cam);
      m->assignName(cam, "orbitCamera");
   }
   if (!manager->findObject("splineCamera"))
   {
      SimManager *m = manager;
      SimCameraSpline *cam = new SimCameraSpline;
      m->addObject(cam);
      m->assignName(cam, "splineCamera");
   }
   if (!manager->findObject("flyCamera"))
   {
      SimManager *m = manager;
      SimCameraFly *cam = new SimCameraFly;
      m->addObject(cam);
      m->assignName(cam, "flyCamera");
   }
   SimCameraEasy *easy = (SimCameraEasy *) manager->findObject("easyCamera");
   if (!easy)
   {
      SimManager *m = manager;
      easy = new SimCameraEasy;
      m->addObject(easy);
      m->assignName(easy, "easyCamera");
   }
   SimGui::HudManager *hud = dynamic_cast<SimGui::HudManager *>(manager->findObject(0x28b));
   if (hud && easy)
      hud->setObject(easy, 0);
}

// 0x45aa5c (GUESS name 0.4)
void ActionCoordinator::deleteCameras()
{
   SimObject *cam = manager->findObject("flyCamera");
   if (cam)
      cam->deleteObject();
   cam = manager->findObject("orbitCamera");
   if (cam)
      cam->deleteObject();
   cam = manager->findObject("easyCamera");
   if (cam)
      cam->deleteObject();
   cam = manager->findObject("splineCamera");
   if (cam)
      cam->deleteObject();
}

// 0x45aabc (GUESS name 0.2; the six camera classes call it every frame): the fade value for the camera's render target
void ActionCoordinator::getFade(SimCameraInfo *info)
{
   if (fade.mode)
   {
      SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
      canvas->resetUpdateRegions();
      if (fade.start == 0.0f)
         fade.start = manager->getCurrentTime();
      if (fade.duration <= 0.0f)
         fade.duration = 0.01f;
      float f = (manager->getCurrentTime() - fade.start) / fade.duration;
      f = (1.0f < f ? 1.0f : f) < 0.0f ? 0.0f : (1.0f < f ? 1.0f : f);       // the clamp to 0..1, expanded (min, then max)
      if (fade.mode == 1)
         f = 1.0f - f;
      else
         f = f * f * f;
      info->alphaBlend = f;
      (Point3F &) info->alphaColor = fade.color;
      if (fade.mode == 1 && fade.start + fade.duration <= manager->getCurrentTime())
         fade.mode = 0;
   }
}

// 0x45abe8 (GUESS name 0.4; strings $chat::numConsecutiveAllowed, $chat::consecutiveThreshold, $chat::mutePenalty; called by the chat controls too):
// the chat flood limiter: true when the line is not allowed (the player is muted; the message says for how long)
bool ActionCoordinator::chatFlooded()
{
   int numAllowed = Console->getIntVariable("$chat::numConsecutiveAllowed", 5);
   int threshold = Console->getIntVariable("$chat::consecutiveThreshold", 5);
   int penalty = Console->getIntVariable("$chat::mutePenalty", 15);
   float now = manager->getCurrentTime();
   if (chatTimes.size() >= numAllowed)
   {
      bool muted = false;
      if (now - lastMuteTime < (float) penalty)
         muted = true;
      if (!muted && now - chatTimes[0] < (float) threshold)
      {
         lastMuteTime = now;
         muted = true;
      }
      if (muted)
      {
         char buf[1024];
         sprintf(buf, SimTagDictionary::getString(IDSTR_MUTE_CHAT_FLOODING), penalty - (int) (now - lastMuteTime));
         chatSendDelayed(manager, manager->getId(), 0, buf, 0, 0.0f);
         return true;
      }
      chatTimes.erase(0);
   }
   chatTimes.push_back(now);
   return false;
}

// ---- the two events (retail 0x45ad30-0x45ae9c; the static initialiser 0x45aebc builds the two tag records)
IMPLEMENT_PERSISTENT_TAG(FadeEvent, 0x45a);

// 0x45ad38
void FadeEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->writeInt(fade.mode, 2);
   bs->write(fade.color.x);
   bs->write(fade.color.y);
   bs->write(fade.color.z);
   bs->write(fade.duration);
}

// 0x45adb4
void FadeEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   target = ActionCoordinator::find(manager)->getFadeTarget();   // the inline accessor: retail's mov edi,eax (actionCoordinator.h)
   fade.mode = bs->readInt(2);
   bs->read(&fade.color.x);
   bs->read(&fade.color.y);
   bs->read(&fade.color.z);
   bs->read(&fade.duration);
   address.set(ActionCoordinatorId, 0);
}

IMPLEMENT_PERSISTENT_TAG(CameraLockFocusEvent, 0x475);

// 0x45ae4c
void CameraLockFocusEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->writeFlag(lock);
}

// 0x45ae60
void CameraLockFocusEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   lock = bs->readFlag();
   address.set(ActionCoordinatorId, 0);
}

// 0x45b5d8 (slot 7) is the compiler's destructor (chatTimes, then the resource), 0x45b61c (slot 14)
void ActionCoordinator::onRemove()
{
   Parent::onRemove();
}
