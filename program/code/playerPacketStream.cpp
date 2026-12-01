// Reconstruction (Starsiege-only; draft of the 1999 source of the player's packet stream client, retail 1.000 0x4199e4-0x41b4a4; matcher ppsc, 2026-11-22).
// All member names are GUESSES (see playerPacketStream_p.h); the class name PlayerPacketStreamClient, DummyScopeObject, RecordingTimeoutEvent are retail RTTI names.
//
// File bounds (evidence). Start: 0x41977c-0x4199e4 is a copy of the Axis/Timer helper set that opens the file (the same set opens the next file at 0x41b4a8;
// two small accessors 0x419970/0x4199a8, then the constructor 0x4199e4 (first user of the vtable 0x6b7550; it also writes the base vtable 0x6b75d4) and
// setControlObject 0x419a58). The file's data starts at 0x6b7324: a bool (0x6b7324, `recordOnly`, read by processRecorderStream and set by setViewFlag)
// and a float (0x6b7328, 0.01f, written by sub_41ab00 and read by the Vehicle code), then the default-argument literals ".dtb .dtf .sae" (0x6b732c: headers
// grdBlock.h, grdFile.h, simAction.h, in that order, C38), then the literals in function order (0x6b733b "focusCamera(easyCamera);" ... 0x6b744f "exec($tempVar);"),
// which end on a dword (0x6b7460); then the vtables RecordingTimeoutEvent 0x6b746c, DummyScopeObject 0x6b74a0, SimObjectTransformEvent 0x6b751c, PlayerPacketStreamClient 0x6b7550
// and its base Net::PacketStreamClient 0x6b75d4 (end 0x6b764c: the data of the next file starts after a zero pad). Functions in retail order: the inline virtuals
// packetDropped/packetReceived (0x419a80/84), writePacket, readPacket, onDeleteNotify, notifyPlaybackOver, onRemove, onAdd, then the helpers (0x41a014 ...
// 0x41ab00) and DummyScopeObject::buildScopeAndCameraInfo 0x41ab38 (its two float constants sit behind it, 0x41afc8). 0x41afd0-0x41b4a3 is generated code and data
// of the types the file uses: the type descriptors of SimPreLoadManager, SimCameraFly, SimCameraSpline (+ ~SimCameraSpline 0x41b104), Vector<SimCameraSpline::SegmentPt>,
// DataChunker, RecordingTimeoutEvent (+ its destructor 0x41b260), DummyScopeObject (0x41b27c, destructor 0x41b2d8), SimObjectTransformEvent (0x41b30c, 0x41b36c),
// PlayerPacketStreamClient (0x41b388, destructor 0x41b3ec), Net::PacketStreamClient (0x41b418, destructor 0x41b478) and the two empty inline virtuals notifyPlaybackOver/notifyRecordOver
// of the base (0x41b4a0/0x41b4a4). End 0x41b4a8: the next file starts with the same helper set (0x41b4a8: Timer getElapsed/reset callers) and its code at 0x41b59c...
// Written here: everything from 0x419a80 (the part limit of this run: the head 0x41977c-0x419a7f (helpers, constructor 0x4199e4, setControlObject 0x419a58) belongs to the file but was
// not written) to the last function with code, DummyScopeObject::buildScopeAndCameraInfo 0x41ab38. NOT written: the inline virtuals packetDropped/packetReceived (0x419a80/84: emitted
// with the class vtable, which needs the constructor of the head), the type descriptors and the generated destructors 0x41afd0-0x41b4a3 (they come out of the class definitions: the
// four camera classes are stand-ins here, so the SimCameraFly/SimCameraSpline descriptors, ~SimCameraSpline 0x41b104 and the Vector<SimCameraSpline::SegmentPt>/DataChunker descriptors
// are not reproduced), and the vtables 0x6b746c-0x6b764c.
//
// Update (lead, 2026-11-30): onDeleteNotify (inline isPlayback()), onRemove (inline ChatScheduler::find), onAdd (SimPreLoadManager::get and one
// local for the old and the new preload manager), processRecorderStream (float start, length declared before the recordStart store) are EXACT
// and swapped as p1b, p2b, p2c with processEvent and onSimTimerEvent. Still DIFF: onTimeEvent 0x41a014 (five more spellings, none moved it),
// sub_41a498, buildScopeAndCameraInfo (beginRecording swapped as p3b, 2026-11-29). The lesson: a register copy of a member before a call is an inline's parameter.
// Status (ppsc, 2026-11-22): EXACT writePacket, readPacket, notifyPlaybackOver, recordChat, notifyRecordOver, setCamera, findCameras, currentCameraObject, cameraKindOf, setViewFlag,
// cacheTickSeconds (11 functions); functional (funcdiff -S identical after normalisation) processEvent, onSimTimerEvent; DIFF (stop rule: two rounds of variants, one permuter run):
//   [onDeleteNotify 0x419cf8 EXACT since 2026-11-30 through the inline isPlayback(); swapped as playerPacketStream_p1b.cpp]
//   onRemove 0x419e0c (-S 99.4%) and onAdd 0x419f00 (98.1%): retail loads `manager` into a callee-saved register (esi/edi) for the first findObject call and reloads it later
//   (the same recurring difference as vehicle_m5; getManager(), a local, `register`, a cast did not move it), onTimeEvent 0x41a014 (94.9%: retail keeps `this` in ecx, ours in ebx),
//   processRecorderStream 0x41a0c8 (98.3%: instruction order of the two read(4,..) set-ups and the ChatScheduler manager copy), sub_41a498 0x41a498 (96.6% since 2026-11-29: retail copies the
//   object parameter to esi at entry), [beginRecording 0x41a4dc identical since 2026-11-29: the manager as a `SimObject *` local; swapped as playerPacketStream_p3b.cpp], execRecordingScript 0x41aa70
//   (97.4%: one instruction: retail `lea eax,[esp+ebx]` for &path[n], ours `mov eax,esp / add eax,ebx`; blocks the part 0x41a860-0x41ab38, whose literals end mid-dword without it),
//   buildScopeAndCameraInfo 0x41ab38 (61%: retail's body keeps `this` and `camInfo` in stack slots, no common subexpressions; ours optimises; the retail code is -O2 output of source
//   that makes the optimiser give up (many inline temporaries); not found).
// Swapped parts: playerPacketStream_p1 (0x419a88 writePacket, readPacket), _p2 (0x419e04 notifyPlaybackOver), _p3 (0x41a444 recordChat), _p4 (0x41a6b0 notifyRecordOver, setCamera),
// _p5 (0x41ab00 cacheTickSeconds with the float 0x6b7328). The parts include only the headers they need (a part that includes vehicle_m.h or oneShotScoper_p.h grows through template
// communals that retail does not have: p3 and p1 broke the relink that way).

// 0x6b7324 / 0x6b7328: the file's two variables precede the default-argument literals of the headers below
bool recordOnly = false;               // 0x6b7324 (GUESS name 0.2; declared in simCameraOrbit.h, read by the camera files: xref.py 0x6b7324. Was `static bool gViewFlag` (0.3) until 2026-11-30)
float packetTickSeconds = 0.01f;        // 0x6b7328 (GUESS name 0.2: sub_41ab00 stores the stream's update delay in seconds; read by the Vehicle code)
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

// 0x419a80 / 0x419a84 (slots 23, 24): empty inline virtuals (declared in the class)

// 0x419a88 (slot 25): client side: the control object's state and the position of the camera in use (the server scopes around it)
bool PlayerPacketStreamClient::writePacket(BitStream *bstream, DWORD &key)
{
   if (!isServer)
   {
      if (bstream->writeFlag(controlObject != 0))
      {
         vehicle()->writePacketControlled(bstream);
         pos = vehicle()->getTransform().p;
      }
      SimObjectTransformQuery query;
      bool found = true;
      switch (cameraKind)
      {
         case 5:
            orbitCam->processQuery(&query);
            break;
         case 6:
            easyCam->processQuery(&query);
            break;
         case 7:
            flyCam->processQuery(&query);
            break;
         case 8:
            splineCam->processQuery(&query);
            break;
         default:
            found = false;
      }
      if (found)
         pos = query.tmat.p;
      if (bstream->writeFlag(controlObject == 0 || found))
      {
         int x = (int)pos.x;
         int y = (int)pos.y;
         int z = (int)pos.z;
         x >>= 2;
         y >>= 2;
         z >>= 2;
         bstream->writeSignedInt(x, 16);
         bstream->writeSignedInt(y, 16);
         bstream->writeSignedInt(z, 16);
      }
   }
   return true;
}

// 0x419bc0 (slot 26): server side: reads what writePacket wrote and puts the control object / the position in scope of the client's ghost manager
void PlayerPacketStreamClient::readPacket(BitStream *bstream, DWORD time)
{
   if (isServer)
   {
      Net::GhostManager *gm = owner->getGhostManager();
      if (bstream->readFlag())
      {
         if (controlObject)
         {
            vehicle()->readPacketControlled(bstream);
            gm->setScopeObject(vehicle());
         }
      }
      if (bstream->readFlag())
      {
         int x = bstream->readSignedInt(16);
         int y = bstream->readSignedInt(16);
         int z = bstream->readSignedInt(16);
         Point3F *dst = &pos;
         Point3F p;
         p.x = (float)(x << 2);
         p.y = (float)(y << 2);
         p.z = (float)(z << 2);
         dst->x = p.x;
         dst->y = p.y;
         dst->z = p.z;
         gm->setScopeObject(scopeObj);
      }
   }
}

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

// 0x419e04 (slot 28)
void PlayerPacketStreamClient::notifyPlaybackOver()
{
   playbackOver = true;
}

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

// 0x41a014: a recorded time mark: mode 0 sets the game clock, or ends the playback when the mark is past the recorded end
bool PlayerPacketStreamClient::onTimeEvent(const RecordTimeEvent *event)
{
   switch (event->mode)
   {
      case 0:
      {
         float stamp = event->stamp;
         if (stamp > playbackEnd)
            ((Net::PacketStream *)manager->findObject(0x800))->endPlayback();
         else
            SimGame::get()->setTime(stamp);
         break;
      }
      case 1:
         break;
   }
   return true;
}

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
         if (strcmp(version, versionString) && !playOld)
         {
            Console->printf("obsolete recording (%s, current is %s)", version, versionString);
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

// 0x41a444 (called by the chat dispatcher 0x558490): a chat line goes into the recording
void PlayerPacketStreamClient::recordChat(ChatEvent *event)
{
   if (!isServer && owner->getStreamMode() == Net::PacketStream::RecordMode && recordingOk)
   {
      StreamIO *s = owner->getRecorderStream(this);
      unsigned char k = 9;
      s->write(1, &k);
      sub_557824(event, s);
   }
}

// 0x41a498 (the Vehicle/Tank/Herc recorded-controls writers call it): see the declaration above
// 2026-11-29 (round 2): v passed straight through (was a `SimObject *obj = v` local: 93.3%) gives 62 B, -S 96.6%; the one
// difference left: retail copies v to esi at entry (`mov esi,edx` / `mov edx,esi`) and reuses esi for kind. Not moved by a
// Vehicle/register local, a cast, a static inline taking v, client or both (v first or second, by pointer or reference), nested if,
// an unsigned char kind, assignment in the test (stop rule; tables/blockers.csv).
StreamIO *sub_41a498(RecordHost *host, Vehicle *v)
{
   PlayerPacketStreamClient *client = (PlayerPacketStreamClient *)host;
   int kind = client->cameraKindOf(v);
   if (!kind)
      return 0;
   StreamIO *s = client->getOwner()->getRecorderStream(client);
   unsigned char k = kind;
   s->write(1, &k);
   return s;
}

// 0x41a4dc (ESCSDelegate::addStreamClients calls it as sub_41a4dc): writes the header of a recording and posts the timeout event
void PlayerPacketStreamClient::beginRecording()
{
   if (!isServer && owner->getStreamMode() == Net::PacketStream::RecordMode && recordingOk)
   {
      StreamIO *s = owner->getRecorderStream(this);
      if (s->getStatus() != STRM_OK)
      {
         Console->printf("ERROR: recording file error, not recording");
         recordingOk = false;
      }
      else
      {
         unsigned char b = 1;
         s->write(1, &b);
         const char *version = versionString;
         unsigned char len = strlen(version);
         s->write(1, &len);
         s->write(strlen(version), version);
         float zero = 0;
         timePos = s->getPosition();
         s->write(zero);
         s->write(zero);
         SimGame::isRecording = true;
         float timeout = Console->getFloatVariable("pref::RecordTimeOut");
         if (timeout != 0.0f)
         {
            timeoutSeq++;
            // 2026-11-29: the manager as a SimObject * local (postEvent is SimObject's virtual) keeps it in a stack slot as retail does and
            // makes the function identical after normalisation (a SimManager * local took ebp: 94.2%); the time is read through manager
            SimObject *mgr = manager;
            int seq = timeoutSeq;
            float when = 60.0f * timeout + manager->getCurrentTime();
            RecordingTimeoutEvent *ev = new RecordingTimeoutEvent(seq, when);
            mgr->postEvent(ev, false);
         }
      }
   }
}

// 0x41a6b0 (slot 29): the recording is over: the length goes back into the header
void PlayerPacketStreamClient::notifyRecordOver()
{
   StreamIO *s = owner->getRecorderStream(this);
   int cur = s->getPosition();
   s->setPosition(timePos);
   float length = manager->getCurrentTime() - recordStart;
   s->write(length);
   s->setPosition(cur);
   unsigned char b = 2;
   s->write(1, &b);
   SimGame::isRecording = false;
}

// 0x41a730: the camera in use changes (the target is the object it looks at; its ghost index goes into the recording)
void PlayerPacketStreamClient::setCamera(SimObject *cam, SimNetObject *target)
{
   if (!camerasFound)
      findCameras();
   if (isServer || owner->getStreamMode() != Net::PacketStream::RecordMode || !recordingOk)
      cameraKind = cameraKindOf(cam);
   else
   {
      StreamIO *s = owner->getRecorderStream(this);
      if (cameraKind == 0)
      {
         int cur = s->getPosition();
         s->setPosition(timePos);
         float length = manager->getCurrentTime() - recordStart;
         s->write(length);
         timePos = s->getPosition();
         s->setPosition(cur);
      }
      cameraKind = cameraKindOf(cam);
      unsigned char b = 3;
      s->write(1, &b);
      unsigned char k = cameraKind;
      s->write(1, &k);
      if (target)
      {
         int index = target->getNetIndex();
         s->write(4, &index);
      }
      else
      {
         int zero = 0;
         s->write(4, &zero);
      }
   }
}

// 0x41a860: finds the four cameras by name and asks to be told when one is deleted
void PlayerPacketStreamClient::findCameras()
{
   orbitCam = dynamic_cast<SimCameraOrbit *>(manager->findObject("orbitCamera"));
   if (orbitCam)
      deleteNotify(orbitCam);
   easyCam = dynamic_cast<SimCameraEasy *>(manager->findObject("easyCamera"));
   if (easyCam)
      deleteNotify(easyCam);
   flyCam = dynamic_cast<SimCameraFly *>(manager->findObject("flyCamera"));
   if (flyCam)
      deleteNotify(flyCam);
   splineCam = dynamic_cast<SimCameraSpline *>(manager->findObject("splineCamera"));
   if (splineCam)
      deleteNotify(splineCam);
   camerasFound = true;
}

// 0x41a974
SimObject *PlayerPacketStreamClient::currentCameraObject()
{
   if (!camerasFound)
      findCameras();
   switch (cameraKind)
   {
      case 5:
         return orbitCam;
      case 7:
         return flyCam;
      case 6:
         return easyCam;
      case 8:
         return splineCam;
      case 4:
         return controlObject;
      default:
         return 0;
   }
}

// 0x41a9c8
int PlayerPacketStreamClient::cameraKindOf(SimObject *obj)
{
   if (!camerasFound)
      findCameras();
   if (obj == controlObject)
      return 4;
   if (obj == orbitCam)
      return 5;
   if (obj == easyCam)
      return 6;
   if (obj == splineCam)
      return 8;
   if (obj == flyCam)
      return 7;
   return 0;
}

// 0x41aa2c: leaving the fixed view hands the screen control back to the camera in use
void PlayerPacketStreamClient::setViewFlag(bool flag)
{
   if (recordOnly && !flag)
   {
      SimObject *cur = currentCameraObject();
      SimGui::TSControl *ts = (SimGui::TSControl *)manager->findObject(0x28b);
      ts->setObject(cur, 0);
   }
   recordOnly = flag;
}

// 0x41aa70: a playback runs the script that was saved beside the recording (the file name with the extension replaced by ".cs")
void PlayerPacketStreamClient::execRecordingScript()
{
   char path[256];
   strcpy(path, owner->getRecordingFileName());
   int n = strlen(path) - 1;
   while (n > 0 && path[n] != '.')   // 2026-11-30: the index form gives retail's `lea eax,[esp+ebx]` (the pointer form `for (char *p = &path[n]; ...)` gave mov/add, 97.4%)
      n--;
   strcpy(path + n, ".cs");
   Console->setVariable("$tempVar", path);
   Console->evaluate("exec($tempVar);");
}

// 0x41ab00: the stream's update delay in seconds
void PlayerPacketStreamClient::cacheTickSeconds()
{
   packetTickSeconds = owner->getUpdateDelay() * 0.001L;
}

// 0x6c5b14: a counter another file owns (GUESS name 0.3): every scope pass stamps the objects it put in scope with the new value
extern int gScopeSequence;

// what the scope pass reaches in the objects it scopes: SimObject flags (+0x48, bit 0x200: the object keeps a stamp) and the stamp at +0x214 (a Vehicle member; GUESS 0.2)
struct ScopeStamped { char pad[0x48]; BitSet32 flags; char pad4c[0x214 - 0x4c]; int stamp; };
// the object with id 0x289 holds the squad's vehicles at +0x4c (see forceScopeHandler_p.h ForceScopeHandler (was Object289); GUESS 0.2)
struct SquadObject : public SimObject { Vector<ScopeStamped *> members; };

// 0x41ab38 (slot 27): the server scopes, for the client, the control object, the squad, everything of interest near the client's position and the one-shot effects within 500 m
void DummyScopeObject::buildScopeAndCameraInfo(Net::GhostManager *gm, CameraInfo *camInfo)
{
   gScopeSequence++;
   camInfo->pos = client->pos;
   camInfo->orientation.set(0, 0, 0);
   camInfo->camera = this;
   camInfo->fov = 1.1f;
   if (client->controlObject)
   {
      gm->objectInScope((SimNetObject *)client->controlObject);
      ((ScopeStamped *)client->controlObject)->stamp = gScopeSequence;
   }
   SquadObject *squad = (SquadObject *)manager->findObject(0x289);
   for (int i = 0; i < squad->members.size(); i++)
   {
      gm->objectInScope((SimNetObject *)squad->members[i]);
      if (squad->members[i]->flags.test(0x200))
         squad->members[i]->stamp = gScopeSequence;
   }
   SimContainerQuery query;
   query.id = 0;
   query.type = -1;
   query.mask = 0x4210;
   query.detail = 0;
   query.box.fMin = client->pos;
   query.box.fMin -= Point3F(1200.0f, 1200.0f, 1200.0f);
   query.box.fMax = client->pos;
   query.box.fMax += Point3F(1200.0f, 1200.0f, 1200.0f);
   SimContainerList list;
   SimContainer *root = (SimContainer *)manager->findObject(7);
   root->findIntersections(query, &list);
   for (SimContainerList::iterator it = list.begin(); it != list.end(); it++)
   {
      SimNetObject *obj = (SimNetObject *)*it;
      if (obj->isScopeable())
      {
         gm->objectInScope(obj);
         if (((ScopeStamped *)obj)->flags.test(0x200))
            ((ScopeStamped *)obj)->stamp = gScopeSequence;
      }
   }
   query.box.fMin = client->pos;
   query.box.fMin -= Point3F(1000.0f, 1000.0f, 1000.0f);
   query.box.fMax = client->pos;
   query.box.fMax += Point3F(1000.0f, 1000.0f, 1000.0f);
   query.mask = 0x21400100;
   list.clear();
   root->findIntersections(query, &list);
   for (SimContainerList::iterator it = list.begin(); it != list.end(); it++)
   {
      SimNetObject *obj = (SimNetObject *)*it;
      if (obj->isScopeable())
      {
         if (((ScopeStamped *)obj)->flags.test(0x100))
            gm->objectInScope(obj);
         else
         {
            if (((char *)obj)[0x50a])
            {
               if (gm->getGhostIndex(obj) == -1)
                  continue;
            }
            gm->objectInScope(obj);
         }
      }
   }
   for (SimNetObject **it = oneShotList.begin(); it != oneShotList.end(); it++)
   {
      OneShotScoper *obj = (OneShotScoper *)*it;
      if (obj->isScopeable())
      {
         Point3F d = obj->pos - camInfo->pos;
         if (m_dot(d, d) <= 250000.0f)
            gm->objectInScope(obj);
      }
   }
}
