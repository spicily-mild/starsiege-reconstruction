// Reconstruction (private header of playerPacketStream*.cpp; nothing else includes it). Not a 1999 header: where the 1999 source declared the class is
// unknown. The class name is verified (retail RTTI: PlayerPacketStreamClient, 144 B = 0x90, base Net::PacketStreamClient; other swapped files call it
// "PlayerPSC", the Tribes name, as a placeholder). Every member name is a GUESS (confidence 0.3-0.5) read off the retail 1.000 functions 0x4199e4-0x41ab00.
//
// Layout evidence: PacketStreamClient is a SimObject (0x4c) plus `owner` (+0x4c); the constructor 0x4199e4 (not in this file's part: it is the file head)
// stores the rest. Own members 0x50-0x90:
//   0x50 SimNetObject *scopeObj     server side: the DummyScopeObject made by onAdd (deleteNotify'd; onRemove deletes it); a client: 0
//   0x54 bool isServer              the constructor's argument (ESCSDelegate::addStreamClients: the manager is the server's)
//   0x55 bool camerasFound          set by findCameras (0x41a860), cleared by onDeleteNotify of any camera
//   0x58 SimObject *orbitCam        "orbitCamera" (SimCameraOrbit), 0x5c flyCam ("flyCamera", SimCameraFly), 0x60 easyCam ("easyCamera", SimCameraEasy),
//   0x64 SimObject *splineCam       "splineCamera" (SimCameraSpline)
//   0x68 Vehicle *controlObject     the object the player controls (setControlObject 0x419a58 clears/sets the delete notification)
//   0x6c Point3F pos                the last camera/control position (writePacket stores it from the control object or the camera; readPacket reads it
//                                   as three 16-bit values << 2 and scopes the DummyScopeObject with it)
//   0x78 int cameraKind             0 none, 4 the control object, 5 orbit, 6 easy, 7 fly, 8 spline camera (currentCameraObject 0x41a974 maps it)
//   0x7c int timePos                recording stream position of the last time stamp (rewritten by notifyRecordOver/setCamera)
//   0x80 bool playbackOver          set by notifyPlaybackOver: onRemove then returns to the shell
//   0x81 bool recordingOk           1 by the constructor; cleared when the recording file reports an error (0x41a4dc)
//   0x84 float recordStart          the manager's time when the recording started (-1.0f from the constructor)
//   0x88 float playbackEnd          the time at which a playback ends (0x41a014 compares the event time with it)
//   0x8c int timeoutSeq             sequence number of the RecordingTimeoutEvent (0x46d) posted by 0x41a4dc
#ifndef _PLAYERPACKETSTREAM_P_H_
#define _PLAYERPACKETSTREAM_P_H_
#include "simBase.h"
#include "simNetObject.h"
#include "netPacketStream.h"
#include "netGhostManager.h"
#include "simEv.h"
#include "bitstream.h"
#include "streamio.h"
#include "console.h"
#include "tVector.h"

// the game version text "V 001.000r" (retail 0x6c3b9c, esCSDelegate.cpp data; GUESS name 0.4, was recordingVersion: the same string is the net handshake
// version and the console variable Version, so one name for both; Tribes keeps it as FearVersion in version.cpp): written by beginRecording,
// compared by processRecorderStream
extern char versionString[];

// the includes the scope function and the other parts need are in the .cpp files (the parts keep their template instances to what retail has:
// vehicle_p.h for the Vehicle virtuals, vehicle_m.h for ChatEvent, oneShotScoper_p.h / simContainer.h / m_dot.h / simPreLoadManager.h for the scope code)
class Vehicle;
struct ChatEvent;
struct ChatScheduler;
struct RecordHost;

// free helper functions of other (unswapped) files; the first argument is the object (this)
extern void sub_5589e0(ChatScheduler *s);                                  // 0x5589e0 (called by onRemove when the chat scheduler 0x287 exists; GUESS 0.1)
extern Bool sub_557958(ChatEvent *e, StreamIO *s);                         // 0x557958 (reads a recorded chat event; GUESS 0.3)
extern void sub_557824(ChatEvent *e, StreamIO *s);                         // 0x557824 (writes a chat event into the recording; GUESS 0.3)
extern void sub_40682c(SimObject *cam, StreamIO *s);                       // 0x40682c (SimCameraOrbit: reads a recorded event; GUESS 0.3)
extern void sub_409fdc(SimObject *cam, StreamIO *s);                       // 0x409fdc (SimCameraEasy: reads a recorded event; GUESS 0.3)
extern void sub_48ca0c(SimObject *cam, StreamIO *s);                       // 0x48ca0c (SimCameraFly: reads a recorded event; GUESS 0.3)
extern void sub_406504(SimObject *cam, StreamIO *s);                       // 0x406504 (SimCameraOrbit: writes the recorded state; GUESS 0.3)
extern void sub_409dac(SimObject *cam, StreamIO *s);                       // 0x409dac (SimCameraEasy: writes the recorded state; GUESS 0.3)
extern void sub_48c98c(SimObject *cam, StreamIO *s);                       // 0x48c98c (SimCameraFly: writes the recorded state; GUESS 0.3)

class PlayerPacketStreamClient;
// the four camera classes (SimCameraOrbit/Easy/Fly/Spline, retail RTTI sizes 0x424, 0x3d8, 0x490, 0xb0): this header only keeps SimObject pointers to them.
// playerPacketStream.cpp (findCameras: dynamic_cast to each) includes the real headers simCameraOrbit.h, simCameraEasy_p.h, simCameraFly_p.h and
// simCameraSpline_p.h (W-049, 2026-11-28). Until then this header included cameraStandins_p.h (same-size stand-ins, W-045); including the real
// headers here would put ".sae .dtb .dtf" (simAction.h, grdBlock.h, grdFile.h) into the _DATA of the swapped parts p1-p5 and chatScheduler_p0-p8.

// retail RTTI RecordingTimeoutEvent (36 B, base SimEvent, vtable 0x6b746c): posted to the stream client when a recording should end (GUESS name 0.3?
// no: the RTTI name is verified, the member is a guess)
class RecordingTimeoutEvent : public SimEvent
{
public:
   int seq;                    // +0x20 (compared with the client's timeoutSeq)
   RecordingTimeoutEvent(const int &s, const SimTime &t) { type = 0x46d; seq = s; time = t; address.set(0x27c); }
};

// event 0x459 (GUESS name 0.2): a recorded time mark; +0x20 the mode (0: set the game time), +0x24 the time
class RecordTimeEvent : public SimEvent
{
public:
   int mode;                   // +0x20
   float stamp;                // +0x24
   // 170th (fearcc4 B, case 054 ffEvent): NO inline ctor; retail stores the type 0x459 after the null-test join of `new`, so the caller
   // sets it (was 155th C6: `RecordTimeEvent() { type = 0x459; }`)
};

// retail RTTI DummyScopeObject (108 B = 0x6c, base SimNetObject 0x68): the server-side stand-in of a client that scopes the objects around the client's
// camera (its buildScopeAndCameraInfo reads the client's position and control object)
class DummyScopeObject : public SimNetObject
{
public:
   PlayerPacketStreamClient *client;   // +0x68
   DummyScopeObject(PlayerPacketStreamClient *c) { client = c; }
   void buildScopeAndCameraInfo(Net::GhostManager *gm, CameraInfo *camInfo);   // slot 27, 0x41ab38
};

class PlayerPacketStreamClient : public Net::PacketStreamClient
{
public:
   typedef Net::PacketStreamClient Parent;
   SimNetObject *scopeObj;             // +0x50
   bool isServer;                      // +0x54
   bool camerasFound;                  // +0x55
   SimObject *orbitCam;                // +0x58
   SimObject *flyCam;                  // +0x5c
   SimObject *easyCam;                 // +0x60
   SimObject *splineCam;               // +0x64
   SimObject *controlObject;           // +0x68 (a Vehicle; kept as the base class: retail compares it with a SimObject* without a conversion)
   Point3F pos;                        // +0x6c
   int cameraKind;                     // +0x78
   int timePos;                        // +0x7c
   bool playbackOver;                  // +0x80
   bool recordingOk;                   // +0x81
   float recordStart;                  // +0x84
   float playbackEnd;                  // +0x88
   int timeoutSeq;                     // +0x8c

   PlayerPacketStreamClient(bool server);                       // 0x4199e4 (file head, not written)
   Vehicle *vehicle() { return (Vehicle *)controlObject; }
   // the stream-mode tests the cameras make (inline in retail; were members of a stand-in in simCameraOrbit.h until W-049, 2026-11-28; GUESS names 0.3)
   bool isPlayback() { return !isServer && owner->getStreamMode() == Net::PacketStream::PlaybackMode; }
   bool isRecording() { return !isServer && owner->getStreamMode() == Net::PacketStream::RecordMode && recordingOk; }
   void setControlObject(Vehicle *obj);                        // 0x419a58 (file head, not written)
   void packetDropped(DWORD key) {}                            // slot 23, 0x419a80
   void packetReceived(DWORD key) {}                           // slot 24, 0x419a84
   bool writePacket(BitStream *bstream, DWORD &key);           // slot 25, 0x419a88
   void readPacket(BitStream *bstream, DWORD time);            // slot 26, 0x419bc0
   void onDeleteNotify(SimObject *obj);                        // slot 18, 0x419cf8
   void notifyPlaybackOver();                                  // slot 28, 0x419e04
   void onRemove();                                            // slot 14, 0x419e0c
   bool onAdd();                                               // slot 13, 0x419f00
   bool onTimeEvent(const RecordTimeEvent *event);             // 0x41a014 (GUESS name 0.2)
   bool processEvent(const SimEvent *event);                   // slot 8, 0x41a064
   void processRecorderStream(StreamIO *sio, DWORD time);      // slot 27, 0x41a0c8
   bool onSimTimerEvent(const SimTimerEvent *event);           // 0x41a39c (Tribes name; records the state of the camera in use)
   void recordChat(ChatEvent *event);                          // 0x41a444 (GUESS name 0.2; called by the chat dispatcher 0x558490)
   void beginRecording();                                      // 0x41a4dc (called by ESCSDelegate::addStreamClients as sub_41a4dc; GUESS name 0.3)
   void notifyRecordOver();                                    // slot 29, 0x41a6b0
   void setCamera(SimObject *cam, SimNetObject *target);       // 0x41a730 (GUESS name 0.2)
   void findCameras();                                         // 0x41a860 (GUESS name 0.3: strings "orbitCamera" ...)
   SimObject *currentCameraObject();                           // 0x41a974 (GUESS name 0.3)
   int cameraKindOf(SimObject *obj);                           // 0x41a9c8 (GUESS name 0.3)
   void setViewFlag(bool flag);                                // 0x41aa2c (GUESS name 0.2)
   void execRecordingScript();                                 // 0x41aa70 (GUESS name 0.3: strings ".cs", "$tempVar", "exec($tempVar);")
   void cacheTickSeconds();                                    // 0x41ab00 (GUESS name 0.2)
};

typedef char PlayerPacketStreamClient_size_check[sizeof(PlayerPacketStreamClient) == 0x90 ? 1 : -1];   // retail RTTI 144 B (W-049: was in cameraStandins_p.h / new)
#endif
