//------------------------------------------------------------------------------
// Reconstruction (retail 1.000), Starsiege-only. Private header of recon/program/code/actionCoordinator*.cpp (nothing else includes it).
// ActionCoordinator: the object with the well-known id 0x275 (the code calls it by id; other files name it Object275 / sceneOf, GUESSES by
// their authors). Every name below is a GUESS (0.2-0.4) unless a string or a table names it.
//
// Layout evidence (retail 1.000: RTTI ActionCoordinator 144 B = 0x90, base SimObject (0x4c), vtable 0x6bb174, 23 slots; constructor
// 0x459218, destructor 0x45b5d8, the functions 0x4592a0-0x45b61c):
//  +0x4c int   fadeTarget     compared with FadeEvent +0x20 (ctor 0, FadeEvent::unpack copies it into the event)
//  +0x50 FadeState fade      mode (1 = fade in (value 1 - t), else a cubic ease (t*t*t); 0 = no fade, 0x45aabc stops at 0), colour[3] at
//                             0x54..0x5c (copied from FadeEvent and to the camera's fade target +0x54..+0x5c), start time at 0x60
//                             (0 = not yet set; 0x45aabc then sets it to the manager's time), duration at 0x64 (1.2 s or 3.0 s from
//                             onGameStart; <= 0 becomes 0.01)
//  +0x68 float lastMuteTime   chat flood limiter (0x45abe8): the time of the last mute
//  +0x6c Vector<float> chatTimes   (count at +0x6c, array size +0x70, block 5 (short at +0x74), data +0x78): the times of the last chat lines
//  +0x7c bool  respawnPending set by 0x45990c, cleared by the respawn action
//  +0x80 Resource<SimActionMap> actionMap   "gameActions.sae" (ResourceObject* at +0x80; its +0x14 is the loaded map)
//  +0x84 bool  active         processEvent answers false while it is off (set by 0x4592fc, cleared by 0x4594b8)
//  +0x88 int   cameraState    (read only: the orbit camera case of the action handler; no store in this range)
//  +0x8c SimObject *delegate  the CSDelegate (object 0x23) of a non-loopback connection (onDeleteNotify clears it)
//------------------------------------------------------------------------------
#ifndef _ACTIONCOORDINATOR_H_
#define _ACTIONCOORDINATOR_H_

#include "simBase.h"
class Vehicle;
#include "m_point.h"
#include "simEv.h"
#include "simAction.h"
#include "persist.h"
#include "tVector.h"
#include "console.h"
#include "resManager.h"
#include "bitstream.h"
#include "netPacketStream.h"
#include "netCSDelegate.h"
#include "simGuiCanvas.h"
#include "simGuiCtrl.h"
#include "simGuiDelegate.h"
#include "simResource.h"
#include "hudManager_p.h"
#include "simGuiHud2.h"

// tags (tables/tag_refs_retail.csv; the 1999 names)
#define IDGUI_PLAY             0x186a3
#define IDGUI_WAIT_ROOM        0x186b3
#define IDGUI_MAP_VIEW         0x186bf
#define IDGUI_INPUT_CONFIG     0x186c0
#define IDBMP_LOADING          0x2712c
#define IDHUD_SIM_PREF         0x223b1
#define IDDLG_CANCEL           0x1adb2
#define IDDLG_SCORE_BOARD      0x1adba
#define IDDLG_CHAT             0x1adbb
#define IDDLG_HUD_OBJECTIVES   0x1adc1
#define IDSTR_TELL_TARGET      0x1fc7a
#define IDSTR_TELL_TEAM        0x1fc7b
#define IDSTR_TELL_ALL         0x1fc7c
#define IDSTR_MUTE_CHAT_FLOODING 0x1ff32
#define IDSFX_NO_TARGET        0x706e1
// action ids (the 1999 IDACTION_ names; the values in action.strings.cs are decimal)
#define IDACTION_TELL_TARGET            0x7a171
#define IDACTION_TELL_TEAM              0x7a172
#define IDACTION_TELL_ALL               0x7a173
#define IDACTION_TOGGLE_CHAT_DISPLAY    0x7a174
#define IDACTION_QUICKCHAT              0x7a176
#define IDACTION_TOGGLE_SCOREBOARD      0x7a17a
#define IDACTION_TOGGLE_HUD_CONFIG      0x7a17b
#define IDACTION_TOGGLE_PREF_CONFIG     0x7a17c
#define IDACTION_PAUSE                  0x7a1a3     // GUESS name: the value 500131 is not in action.strings.cs; the case pushes Pause.dlg
#define IDACTION_RESPAWN                0x7a1e8
#define IDACTION_EASY_CAMERA            0x7a1e9
#define IDACTION_FLY_CAMERA             0x7a1ea
#define IDACTION_ORBIT_CAMERA           0x7a1eb
#define IDACTION_PILOT_CAMERA           0x7a1ec
#define IDACTION_OUTLINE                0x7a1f7
#define IDACTION_COLLISION_DETAIL       0x7a1fa
#define IDACTION_DROP_IN_GAME           0x7a1fb
#define IDACTION_EXIT_SIM               0x7a1fd

// object ids of the manager (guessed names, see the notes in the cpp)
#define ActionCoordinatorId     0x275
#define ChatDispatcherId        0x286

// retail 0x70d550 ChatDispatcher (RTTI, persistent id 0x286): only the member this file calls. Name GUESS (0.3: the function lies in the
// ChatDispatcher run, 0x558490, "chat dispatcher" in the packet stream notes); the arguments are named by what the three callers pass.
class ChatDispatcher : public SimObject
{
public:
   // Borland __fastcall pushes the stack arguments left to right (Pascal order), so the first stack argument is the text. Parameter names GUESSES.
   void say(int dest, int tag, const char *text, int wave, int soundTag, float delay, int voiceId, int pos);   // was (sender, target, text, p4, p5, delay, p7, p8); retail types: wave is a const char *, pos a Point3F * (chatsch 2026-11-26), kept int so the callers' mangled name stays   // 0x558490
};

// The PlayerPacketStreamClient (object 0x27c; stand-in, only the fields this file reads: playerPacketStream_p.h has the whole class).
struct StreamClientView : public SimObject
{
   struct Info { char pad[0x9e8]; int state; };
   char pad4c[0x4c - sizeof(SimObject)];
   Info *info;                       // +0x4c
   char pad50[0x54 - 0x50];
   bool isServer;                    // +0x54
   char pad55[0x68 - 0x55];
   SimObject *controlObject;         // +0x68
   bool isPlayback() { return !isServer && info->state == 3; }
   bool isPlaybackV() { bool r; if (isServer || info->state != 3) r = false; else r = true; return r; }
   bool isPlaybackW() { if (isServer || info->state != 3) return false; else return true; }
   bool isPlaybackX() { if (isServer || info->state != 3) return false; return true; }
};

// a vehicle as seen from here: the two state fields and the virtual at slot 66 (0x108). The slots between SimObject (23 slots) and 66 are stubs
// named by number, as in vehicle_p.h (names unknown here).
class VehicleView : public SimObject
{
public:
   virtual void v23();
   virtual void v24();
   virtual void v25();
   virtual void v26();
   virtual void v27();
   virtual void v28();
   virtual void v29();
   virtual void v30();
   virtual void v31();
   virtual void v32();
   virtual void v33();
   virtual void v34();
   virtual void v35();
   virtual void v36();
   virtual void v37();
   virtual void v38();
   virtual void v39();
   virtual void v40();
   virtual void v41();
   virtual void v42();
   virtual void v43();
   virtual void v44();
   virtual void v45();
   virtual void v46();
   virtual void v47();
   virtual void v48();
   virtual void v49();
   virtual void v50();
   virtual void v51();
   virtual void v52();
   virtual void v53();
   virtual void v54();
   virtual void v55();
   virtual void v56();
   virtual void v57();
   virtual void v58();
   virtual void v59();
   virtual void v60();
   virtual void v61();
   virtual void v62();
   virtual void v63();
   virtual void v64();
   virtual void v65();
   virtual void slot66();
   char pad50[0x210 - 0x4c];
   int mode210;
   char pad214[0x430 - 0x214];
   char flag430;
};
struct PlayerView { char pad[0x604]; SimObject *targetObj; char pad608[0x610 - 0x608]; int field610; };    // the HUD's player vehicle: +0x604 the target, +0x610 (GUESS 0.1)
struct TargetView { char pad[0x314]; int ghostId; };                                                      // +0x314 the target's ghost id (GUESS 0.2)

// the objects of other files this file creates or calls (stand-ins; names GUESSES 0.1, sizes from the retail RTTI)
class SimCameraOrbit : public SimObject { public: char pad[0x424 - 0x4c]; SimCameraOrbit(); };       // ctor 0x40454c
class SimCameraEasy : public SimObject { public: char pad[0x3d8 - 0x4c]; SimCameraEasy(); };         // ctor 0x4089ac
class SimCameraFly : public SimObject { public: char pad[0x490 - 0x4c]; SimCameraFly(); };           // ctor 0x48b694
class SimCameraSpline : public SimObject { public: char pad[0xb0 - 0x4c]; SimCameraSpline(); };      // ctor 0x48ef14 (simCameraWaypoint_p2.cpp)
#include "playDelegate_p.h"          // SimGui::PlayDelegate (onEscape 0x53b518; was the stand-in `class PlayDelegate { void sub_53b518(); }` here)

struct FadeTarget { char pad54[0x54]; float color[3]; float alpha; };   // what the cameras hand to getFade: colour at +0x54, alpha at +0x60 (GUESS 0.2)

// six dwords that FadeEvent carries at +0x24 and the coordinator keeps at +0x50 (processEvent copies them as a block)
struct FadeState
{
   int mode;                         // 1 = fade in (value 1 - t), else the cubic ease; 0 = off. 2 bits on the wire
   Point3F color;                    // 4 bytes each on the wire (assigned from a temporary Point3F in the retail constructor and onGameStart)
   float start;                      // not sent; cleared by this constructor (retail: inline in the coordinator's and the event's constructors)
   float duration;
   FadeState() { start = 0; }
};

class FadeEvent : public SimEvent
{
public:
   int target;                       // +0x20 (the coordinator's fadeTarget: a fade is meant for one coordinator)
   FadeState fade;                   // +0x24..+0x38

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(FadeEvent);
};

class CameraLockFocusEvent : public SimEvent
{
public:
   bool lock;                        // +0x20 (one bit on the wire; the console variable $camera::lockFocus)

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(CameraLockFocusEvent);
};

class ActionCoordinator : public SimObject
{
private:
   typedef SimObject Parent;
public:
   int fadeTarget;                   // +0x4c
   FadeState fade;                   // +0x50 (mode, color[3] at 0x54, start 0x60, duration 0x64)
   float lastMuteTime;               // +0x68
   Vector<float> chatTimes;          // +0x6c
   bool respawnPending;              // +0x7c
   Resource<SimActionMap> actionMap; // +0x80
   bool active;                      // +0x84
   int cameraState;                  // +0x88
   Net::CSDelegate *delegate;        // +0x8c

   ActionCoordinator();
   static ActionCoordinator *find(SimManager *manager);               // 0x45920c
   bool onAdd();                                                      // slot 13, 0x4592a0
   void onDeleteNotify(SimObject *object);                            // slot 18, 0x4592e0
   void clearRespawn();                                               // 0x4592f4 (GUESS name 0.2)
   void start();                                                      // 0x4592fc (GUESS name 0.3)
   void stop();                                                       // 0x4594b8 (GUESS name 0.3)
   void onGameStart();                                                // 0x459560 (GUESS name 0.3)
   void onGameResume();                                               // 0x459750 (GUESS name 0.3)
   void sub_45990c(Vehicle *vehicle);                                 // 0x45990c (GUESS name 0.2; unused argument: both retail callers 0x4729e9/0x47396a pass the vehicle in edx)
   bool processEvent(const SimEvent *event);                          // slot 8, 0x459940
   void endPlaybackIfPlaying();                                       // 0x459b98 (GUESS name 0.3)
   bool onSimActionEvent(const SimActionEvent *event);                // 0x459be8 (GUESS name 0.4: Tribes name of the handler of SimActionEventType)
   void mapActions();                                                 // 0x45a5e8 (GUESS name 0.3)
   void unmapActions();                                               // 0x45a728 (GUESS name 0.3)
   void pushActionMap();                                              // 0x45a7d0 (GUESS name 0.3)
   void popActionMap();                                               // 0x45a894 (GUESS name 0.3)
   void createCameras();                                              // 0x45a8e8 (GUESS name 0.4)
   void deleteCameras();                                              // 0x45aa5c (GUESS name 0.4)
   void getFade(FadeTarget *target, int unused);                       // 0x45aabc (GUESS name 0.2; the cameras call it)
   bool chatFlooded();                                                // 0x45abe8 (GUESS name 0.4)
   void onRemove();                                                   // slot 14, 0x45b61c
   ~ActionCoordinator();                                              // slot 7, 0x45b5d8
};

// retail 0x45915c / 0x459198 / 0x4591d0 (GUESS names 0.2): three ways to send a chat-dispatcher line (which of the eight arguments they fill)
extern void chatSendDelayed(SimManager *manager, int sender, int target, const char *text, int x2, float delay);
extern void chatSendB(SimManager *manager, int sender, int target, const char *text, int x2);
extern void chatSendC(SimManager *manager, int sender, int target, const char *text, int x2, int x3, int x4);

extern bool consoleEnabled;                  // 0x71ee4c (GUESS name 0.3: set by setConsoleEnabled)
extern void setConsoleEnabled(bool on);      // 0x4592a8
// retail 0x45afc8 (GUESS name 0.4): an inline function the file emits because mapActions tests its ADDRESS (`mov edx, 0x45afc8 / test edx, edx`):
// the 1999 source has `if (isConsoleEnabled)` without the call parentheses (always true; a developer's slip).
inline bool isConsoleEnabled() { return consoleEnabled; }

#endif
