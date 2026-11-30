// Reconstruction (partial file of the player's packet stream client file, Starsiege-only; retail 1.000 0x41a064-0x41a444: processEvent (slot 8), processRecorderStream (slot 27), onSimTimerEvent; lead 2026-11-30). A copy of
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

// 0x41a064 (slot 8)
bool PlayerPacketStreamClient::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case 0x40a:
         return onSimTimerEvent((const SimTimerEvent *)event);
      case 0x459:
         return onTimeEvent((const RecordTimeEvent *)event);
      case 0x46d:
      {
         const RecordingTimeoutEvent *timeout = (const RecordingTimeoutEvent *)event;
         if (timeout->seq == timeoutSeq)
            ((Net::PacketStream *)manager->findObject(0x800))->endRecording();
         break;
      }
   }
   return Parent::processEvent(event);
}

// 0x41a0c8 (slot 27): one record of a recording
void PlayerPacketStreamClient::processRecorderStream(StreamIO *sio, DWORD time)
{
   unsigned char kind;
   sio->read(1, &kind);
   switch (kind)
   {
      case 3:
      {
         unsigned char cam;
         sio->read(1, &cam);
         cameraKind = cam;
         int ghost;
         sio->read(4, &ghost);
         SimObject *target = 0;
         if (ghost)
         {
            Net::GhostManager *gm = (Net::GhostManager *)manager->findObject(0x25);
            target = gm->resolveGhost(ghost);
         }
         if (!recordOnly)
         {
            SimObject *cur = currentCameraObject();
            SimGui::TSControl *ts = (SimGui::TSControl *)manager->findObject(0x28b);
            ts->setObject(cur, target);
         }
         break;
      }
      case 1:
      {
         unsigned char len;
         sio->read(1, &len);
         char version[256];
         sio->read(len, version);
         version[len] = 0;
         bool playOld = Console->getBoolVariable("$playOldRecording");
         if (strcmp(version, recordingVersion) && !playOld)
         {
            Console->printf("obsolete recording (%s, current is %s)", version, recordingVersion);
            owner->endPlayback();
         }
         else
         {
            float start, length;   // declared before the store (2026-11-30: exact; the store after them was 99.0%)
            recordStart = manager->getCurrentTime();
            sio->read(4, &start);
            sio->read(4, &length);
            start = recordStart + start;
            playbackEnd = length + recordStart;
            execRecordingScript();
            SimGame::get()->setTime(start);
            SimGame::isPlayback = true;
         }
         break;
      }
      case 2:
         SimGame::isPlayback = false;
         break;
      case 4:
         if (controlObject)
            vehicle()->readRecordedEvent(sio);
         else
            ((Net::PacketStream *)manager->findObject(0x800))->endRecording();
         break;
      case 5:
         if (orbitCam)
            sub_40682c(orbitCam, sio);
         else
            ((Net::PacketStream *)manager->findObject(0x800))->endRecording();
         break;
      case 6:
         if (easyCam)
            sub_409fdc(easyCam, sio);
         else
            ((Net::PacketStream *)manager->findObject(0x800))->endRecording();
         break;
      case 7:
         if (flyCam)
            sub_48ca0c(flyCam, sio);
         else
            ((Net::PacketStream *)manager->findObject(0x800))->endRecording();
         break;
      case 9:
      {
         ChatEvent *chat = new ChatEvent;
         sub_557958(chat, sio);
         ChatScheduler::find(manager)->sub_558f2c(chat);   // inline, 2026-11-30
         break;
      }
   }
}

// 0x41a39c: while recording, each timer tick writes the state of the camera in use
bool PlayerPacketStreamClient::onSimTimerEvent(const SimTimerEvent *event)
{
   if (isServer || owner->getStreamMode() != Net::PacketStream::RecordMode || !recordingOk)
      return true;
   if (cameraKind == 0 || cameraKind == 4)
      return true;
   if (!camerasFound)
      findCameras();
   StreamIO *s = owner->getRecorderStream(this);
   unsigned char k = cameraKind;
   s->write(1, &k);
   switch (cameraKind)
   {
      case 5:
         sub_406504(orbitCam, s);
         break;
      case 6:
         sub_409dac(easyCam, s);
         break;
      case 7:
         sub_48c98c(flyCam, s);
         break;
      case 8:
         break;
   }
   return true;
}
