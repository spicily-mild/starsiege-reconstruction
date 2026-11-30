// Reconstruction (partial file of the player's packet stream client file, Starsiege-only; retail 1.000 0x419cf8-0x419e04: onDeleteNotify (slot 18); lead 2026-11-30). A copy of
// the function of playerPacketStream.cpp, which holds the bounds and the evidence. All names are GUESSES, see playerPacketStream_p.h.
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
extern bool gPlayingDebrief;                        // 0x74d85c (onRemove picks the message of the shell by it)
struct ShellState { char pad[0x30]; bool flag30; };
extern ShellState *gShellState;                     // 0x74c2fc
// was: struct ClientScene { char pad[0x4c]; int count4c; } (what 0x45920c returns): ActionCoordinator::find, +0x4c fadeTarget (W-052, 2026-11-29)
#include "actionCoordinator.h"   // ActionCoordinator::find, getFade, cameraState (W-052; were the stand-ins SceneState/sceneOf/cameraFill)

// 0x419cf8 (slot 18): the control object of a playback went away: the easy camera takes over its place
void PlayerPacketStreamClient::onDeleteNotify(SimObject *obj)
{
   if (obj)
   {
      if (obj == controlObject)
      {
         // 2026-11-30: the inline isPlayback() (its && result is an int 0/1, `mov eax,1`, then `test al,al`) makes it exact; the
         // spelled-out bool local gave `mov al,1` and loaded controlObject before the compare (was -S 97.3%)
         if (isPlayback() && easyCam && !playbackOver)
         {
            SimObjectTransformEvent event;
            event.tmat = vehicle()->getTransform();
            easyCam->processEvent(&event);
            Console->evaluate("focusCamera(easyCamera);");
         }
         controlObject = 0;
      }
      else if (obj == scopeObj)
         scopeObj = 0;
      else
      {
         if (obj == orbitCam)
            orbitCam = 0;
         else if (obj == flyCam)
            flyCam = 0;
         else if (obj == easyCam)
            easyCam = 0;
         else if (obj == splineCam)
            splineCam = 0;
         camerasFound = false;
      }
   }
}
