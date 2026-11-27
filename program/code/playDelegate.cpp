// Reconstruction (retail 1.000), Starsiege-only: SimGui::PlayDelegate, the delegate of the play screen (Esc handling, the game's key map,
// leaving the simulation). Names are GUESSES (RTTI "SimGui::PlayDelegate" verified; file name GUESS 0.5 after Tribes dlgPlay.cpp's class).
// Tribes relative: program/code/dlgPlay.cpp (playDelegate: onAdd loads its .sae maps, preRender sets the palette in game: the same two jobs
// here), not a back-port: retail's code is another 1.6 KB file.
// Bounds (evidence): code 0x53b32c-0x53b974. The file starts with the PlayDelegate constructor (first vtable user) right after the end of
// mainMenuDelegate.cpp (its part 3 ends 0x53b237 and 0x53b238 is its code; mainMenuDelegate.cpp says file 2 starts here) and ends with the
// two Responder thunks 0x53b964 / 0x53b96c. Data 0x6e4e00-0x6e5078: the two statics 0x6e4e00 (bool) / 0x6e4e04 (float), the header literals
// ".sae" ".dtb" ".dtf" (0x6e4e08, this order: simAction.h first), the literals in code order to "$Gui::OnSimExit" (ends 0x6e4f96), the
// type descriptor pointer 0x6e4f98, the vtable 0x6e4fa4 and the Responder table 0x6e5034-0x6e5078; ".sae" at 0x6e5078 starts the next file.
#include "playDelegate_p.h"
#include "hudManager_p.h"
#include "PlayerManager.h"
#include "SaveGame.h"
#include "actionCoordinator.h"
#include <string.h>

// other files' functions and objects (retail addresses; names GUESSES)
extern void flushMapView();                      // 0x512b94 (in the HudMapView file; as PlayerManager.cpp)
extern void stopShellMusic();                    // 0x55ac80 (as optionsDelegate_p.h)
extern void scanXFlush();                        // 0x52cb48 (FearDynamicDataPlugin_p.h)
extern void encyclopediaFlush();                 // 0x552608 (FearDynamicDataPlugin_p.h)
extern void missionBriefFlush();                 // 0x552b34 (missionBrief_p.h)
extern void missionBriefSetVolumes(SimManager *manager);   // 0x5528b8 (missionBrief_p.h)
extern int messageCounter;                       // 0x6b7650 (PlayerManager.cpp)

// the palette object (id 0x27d) and the HUD's palette-mode control (id 0x27e); stand-ins, only what this file calls (RTTI ESPalette 112 B,
// SimGui::HudPalModCtrl). Names: setInGame after Tribes' SimPalette::setInGame, which Tribes' playDelegate::preRender calls (GUESS 0.5).
class ESPalette : public SimObject
{
public:
   void setInGame();                             // 0x4bd6e4 (if the palette resource is loaded, SimWorld::setPalette)
};
namespace SimGui
{
class HudPalModCtrl : public SimObject
{
public:
   char pad[0x278 - sizeof(SimObject)];
   int palMode;                                  // +0x278 (GUESS 0.2: 0..7)
   void setPalMode(int mode);                    // 0x50be7c (GUESS 0.2)
};
};

namespace SimGui
{

static bool firstRender = false;                 // 0x6e4e00: set by onAdd, cleared by the first preRender
static float lastEscTime = 0;                    // 0x6e4e04: manager time of the last Esc (one per frame)

// the fade of the play screen's start (an inline helper: retail keeps the coordinator in eax, as for an argument; GUESS name 0.2)
static inline void setFade(ActionCoordinator *ac, int mode, Point3F color, float duration, float start)
{
   ac->fade.color = color;
   ac->fade.mode = mode;
   ac->fade.duration = duration;
   ac->fade.start = start;
}

// 0x53b32c
PlayDelegate::PlayDelegate()
{
}

// 0x53b364 (slot 33)
DWORD PlayDelegate::onMessage(SimObject *sender, DWORD msg)
{
   return Responder::onMessage(sender, msg);
}

// 0x53b370
bool PlayDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   canvas->captureAllInputs(false);
   if (Console->getBoolVariable("$Gui::RebuildMap", false))
   {
      flushMapView();
      Console->setBoolVariable("$Gui::RebuildMap", false);
   }
   actionMap = SimResource::get(manager)->load("gameActions.sae", true);
   setFade(ActionCoordinator::find(manager), 2, Point3F(0, 0, 0), 0, 0);
   firstRender = true;
   return true;
}

// 0x53b46c
void PlayDelegate::preRender()
{
   if (firstRender)
   {
      ESPalette *pal = (ESPalette *) manager->findObject(0x27d);
      if (pal)
         pal->setInGame();
      HudPalModCtrl *palMod = (HudPalModCtrl *) manager->findObject(0x27e);
      if (palMod)
         palMod->setPalMode(palMod->palMode);
      if (!SimGame::isPlayback)
      {
         Console->evaluate("focusServer();", false);
         Console->evaluate("onCinematicStart();", false);
         Console->evaluate("focusClient();", false);
      }
      firstRender = false;
   }
}

// 0x53b500
void PlayDelegate::onRemove()
{
   canvas->captureAllInputs(true);
   Parent::onRemove();
}

// 0x53b510
bool PlayDelegate::processEvent(const SimEvent *event)
{
   return Parent::processEvent(event);
}

// 0x53b518
void PlayDelegate::onEscape()
{
   if (Console->getBoolVariable("$Gui::PlayingDemo", false))
      return;
   HudManager *hud = dynamic_cast<HudManager *>(manager->findObject(0x28b));
   if (manager->getCurrentTime() == lastEscTime)
      return;
   lastEscTime = manager->getCurrentTime();
   if (!hud)
      return;
   if (canvas->getTopDialog())
   {
      if (canvas->getTopDialog()->getTag() != 0x1adc2)
         canvas->onMessage(this, 0x1adb2);
      return;
   }
   if (hud->mode)
   {
      hud->setMode(0);
      return;
   }
   if (gSaveGame.flag16f0)
   {
      if (!stricmp(Console->evaluate("missionObjStatus();", true), "ALL_COMPLETED"))
         Console->setVariable("$Dlg::Exit", SimTagDictionary::getString(0x1fdad));
      else
         Console->setVariable("$Dlg::Exit", SimTagDictionary::getString(0x1fdae));
   }
   Console->evaluate("GuiPushDialog(simCanvas,\"Exit.dlg\");", false);
}

// 0x53b668 (slot 32): Esc goes to onEscape; other keys that the game map binds to one of five actions go to the ActionCoordinator
void PlayDelegate::onKeyDown(const Event &event)
{
   if (event.diKeyCode == 1)
   {
      onEscape();
      return;
   }
   SimInputEvent ev;
   ev.deviceType = 3;
   ev.deviceInst = 0;
   ev.action = 1;
   ev.objType = 10;
   ev.objInst = event.diKeyCode;
   ev.ascii = event.ascii;
   ev.modifier = event.modifier;
   SimActionMap::Node *node = actionMap->findMatch(&ev);
   if (node)
   {
      switch (node->action.action)
      {
         case 0x7a171:
         case 0x7a172:
         case 0x7a173:
         case 0x7a17a:
         case 0x7a17c:
            ActionCoordinator::find(manager)->processEvent(&node->action);
            break;
      }
   }
   Responder::onKeyDown(event);
}

// 0x53b738
void PlayDelegate::onDialogPush(Control *, Control *, Int32)
{
   HudManager *hud = dynamic_cast<HudManager *>(manager->findObject(0x28b));
   if (hud)
      hud->setMode(0);
   Console->evaluate("clientCursorOn();", true);
}

// 0x53b794
Int32 PlayDelegate::onDialogPop(Control *dialogGui, Int32 message)
{
   if (canvas->getNumDialogs() == 1)
      Console->evaluate("clientCursorOff();", false);
   if (dialogGui->getTag() == 0x1adb8 && message == 0x1adb1)
      exitToShell(false);
   return 0;
}

}

// 0x53b7ec
void exitToShell(bool abortCampaign)
{
   SimManager *manager = SimGame::get()->getManager(2);
   SimGui::Canvas *canvas = dynamic_cast<SimGui::Canvas *>(manager->findObject("simCanvas"));
   canvas->captureAllInputs(true);
   Console->evaluate("GoToShellRes();", false);
   messageCounter++;
   Console->setBoolVariable("$Gui::AbortCampaign", false);
   if (gSaveGame.flag16f0)
   {
      PlayerManager::refreshSquad();
      Console->evaluate("guiLoad(\"Loading.gui\");", false);
      if (abortCampaign)
      {
         Console->setBoolVariable("$Gui::AbortCampaign", true);
         Console->setBoolVariable("$Gui::ServerCreated", true);
         scanXFlush();
         encyclopediaFlush();
         missionBriefFlush();
         missionBriefSetVolumes(manager);
         gSaveGame.clear();
         gSaveGame2.clear();
      }
   }
   Console->evaluate(Console->getVariable("$Gui::OnSimExit"), false);
}

// the PlayerManager by its id (an inline helper: retail copies the manager to ebp first, as for an argument; as actionCoordinator.cpp's findPM)
static inline PlayerManager *findPM(SimManager *m) { return dynamic_cast<PlayerManager *>(m->findObject(0x273)); }

namespace SimGui
{

// 0x53b8fc
void PlayDelegate::onNewContentControl(Control *, Control *newGui)
{
   stopShellMusic();
   findPM(manager)->unknown4d8 = false;
   ActionCoordinator *ac = ActionCoordinator::find(manager);
   if (ac)
      ac->mapActions();
   if (newGui)
      newGui->setUpdate();
}

}
