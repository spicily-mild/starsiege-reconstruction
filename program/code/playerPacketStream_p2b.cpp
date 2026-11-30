// Reconstruction (partial file of the player's packet stream client file, Starsiege-only; retail 1.000 0x419e0c-0x41a014: onRemove (slot 14), onAdd (slot 13); lead 2026-11-30). A copy of
// the functions of playerPacketStream.cpp, which holds the bounds and the evidence. All names are GUESSES, see playerPacketStream_p.h.
#include "grdBlock.h"
#include "grdFile.h"
#include "simAction.h"
#include "playerPacketStream_p.h"
#include "vehicle_m.h"
#include "oneShotScoper_p.h"
#include "simContainer.h"
#include <m_dot.h>
#include "simPreLoadManager.h"
#include "simGuiCanvas.h"
#include "simGuiTSCtrl.h"
#include <string.h>
#include "simGame.h"
#include "simCameraOrbit.h"          // the four cameras findCameras casts to (W-049, 2026-11-28: were the stand-ins of cameraStandins_p.h)
#include "simCameraEasy_p.h"
#include "simCameraFly_p.h"
#include "simCameraSpline_p.h"

// globals and helpers of other files (retail addresses; GUESS names 0.1)
#include "SaveGame.h"   // gSaveGame 0x74c16c (2026-11-30, as actionCoordinator_p1): flag16f0 at 0x74d85c, campaign at 0x74c2fc (+0x190)
// was `extern bool gPlayingDebrief;` (0x74d85c) and `struct ShellState { char pad[0x30]; bool flag30; }; extern ShellState *gShellState;` (0x74c2fc):
// stand-ins that no delinked part defines (the relink found them unresolved); they are gSaveGame.flag16f0 and gSaveGame.campaign
struct CampaignView { char pad[0x30]; bool flag30; };   // what onRemove reads of the Campaign (+0x30, a bool; Campaign is incomplete in SaveGame.h; GUESS)
// was: struct ClientScene { char pad[0x4c]; int count4c; } (what 0x45920c returns): ActionCoordinator::find, +0x4c fadeTarget (W-052, 2026-11-29)
#include "actionCoordinator.h"   // ActionCoordinator::find, getFade, cameraState (W-052; were the stand-ins SceneState/sceneOf/cameraFill)

// 0x41a498 as the Vehicle files call it (their header calls the stream client a RecordHost): the stream of the recording, after the id byte of the object
// kind (the player's vehicle 4, a camera 5-8), or 0 when the object is none of the five
StreamIO *sub_41a498(RecordHost *host, Vehicle *v);

// 0x419e0c (slot 14): after a playback the shell comes back
void PlayerPacketStreamClient::onRemove()
{
   ChatScheduler *chat = ChatScheduler::find(manager);   // 2026-11-30: the inline makes it exact (was -S 99.4%: retail copies manager to esi first)
   if (chat)
      sub_5589e0(chat);
   if (playbackOver)
   {
      Console->evaluate("GoToShellRes();");
      Console->evaluate("cdAudioFadeStop();");
      SimGui::Canvas *canvas = (SimGui::Canvas *)manager->findObject("simCanvas");
      if (gSaveGame.flag16f0)
      {
         if (Console->getBoolVariable("$Gui::playingPreDebriefCin"))
            canvas->onMessage(0, 0x186bd);
         else
            canvas->onMessage(0, ((CampaignView *)gSaveGame.campaign)->flag30 ? 0x186c3 : 0x186b6);
      }
      else
         canvas->onMessage(0, 0x186b5);
   }
   if (scopeObj)
      manager->deleteObject(scopeObj);
   Parent::onRemove();
}

// 0x419f00 (slot 13): a client joins the camera and timer sets and replaces the preload manager; the server makes the scope stand-in
bool PlayerPacketStreamClient::onAdd()
{
   if (!Parent::onAdd())
      return false;
   if (!isServer)
   {
      addToSet(0xc);
      ActionCoordinator::find(manager)->fadeTarget++;
   }
   if (!getId())
      manager->assignId(this);
   if (isServer)
   {
      scopeObj = new DummyScopeObject(this);
      manager->addObject(scopeObj);
      deleteNotify(scopeObj);
   }
   else
   {
      SimPreLoadManager *plm = SimPreLoadManager::get(manager);   // the Tribes inline (simPreLoadManager.h:69), 2026-11-30
      if (plm)
      {
         manager->unregisterObject(plm);
         delete plm;
      }
      plm = new SimPreLoadManager;   // one local for both (2026-11-30: retail keeps the new object in esi, old's register)
      manager->addObject(plm);
      scopeObj = 0;
   }
   return true;
}
