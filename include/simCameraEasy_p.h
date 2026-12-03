// Reconstruction (private header of simCameraEasy*.cpp, retail 1.000 0x408800-0x40c06c; nothing else includes it). Not a 1999 header. Every member name is a
// GUESS (confidence 0.3); the class names SimCameraEasy and SimCameraEasyEvent are verified (retail RTTI), "camera.sae", "Camera" and "easyCamera" are retail strings.
// Sources run first (sources.py SimCameraEasy): recon has only the stubs of actionCoordinator.h/playerPacketStream_p.h (pad to 0x3d8), Tribes has no such class.
// The layout follows simCameraOrbit.h (sibling, same author, same helper set).
// Layout evidence (camEasy 2026-11-26): RTTI SimCameraEasy 984 B (0x3d8), base SimObject (0x4c B). Constructor 0x4089ac, destructor 0x4090ac (slot 7):
//   0x04c int mode            (cleared by 0x402/0x415; the mount event 0x414 tests it; the tick 0x409878 switches on 0..5)
//   0x050 TMat3F tmat         13 dwords: the transform event 0x405 and the query 0x401 answer (rep movsd of 13 dwords at 0x40956f/0x409350) = the camera position
//   0x084/0x088/0x08c floats  the three speeds: axis 0x104/0x17c/0x1f4 value * scale * gain 0xac (0x409430);  0x09c/0x0a0 floats: axes 0x26c/0x2e4 * scale
//   0x0a4 float               axis 0x35c * scale * gain 0xb0;  0x0ac, 0x0b0 floats (gains)
//   0x0b4 bool toggle (action 0x7a135 flips it), 0x0b5 bool active (mount 0x414 sets, unmount 0x415 clears), 0x0b6 bool playback (onAdd: pm not offline and mode 3)
//   0x0b8 int (cleared by mount and 0x403), 0x0bc PlayerPacketStreamClient *pm (object 0x27c), 0x0c0 float lastTime (manager +0x80, SimTime is float), 0x0c4 Timer (24 B)
//   0x0dc SimObject *obj1, 0x0e0 *obj2 (0x40b2ac sets both with deleteNotify), 0x0e4 int, 0x0e8 float, 0x0ec Point3F, 0x0f8 Point3F (the 0x40b30c..0x40b4c4 starters)
//   0x104, 0x17c, 0x1f4, 0x26c, 0x2e4, 0x35c six CamAxis of 0x78 B (processEvent 0x40b feeds them with axisSet 0x483d68; the action ids 0x7a12d..0x7a134)
//   0x3d4 Resource<SimActionMap> sae   "camera.sae"
#ifndef _SIMCAMERAEASY_P_H_
#define _SIMCAMERAEASY_P_H_
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraOrbit.h"

struct RecordHost;
StreamIO *sub_41a498(RecordHost *host, class Vehicle *v);   // 0x41a498 (as herc_p.h/tank_p.h: the recorder's stream for an object, or 0; same mangled name)
extern void sub_409dac(SimObject *cam, StreamIO *s);        // 0x409dac (GUESS 0.3, as playerPacketStream_p.h)
extern void sub_409fdc(SimObject *cam, StreamIO *s);        // 0x409fdc (GUESS 0.3, as playerPacketStream_p.h)

// the 0x28 B block at +0xdc of the camera: the two objects (0x40b2ac sets both with deleteNotify; onDeleteNotify tests them), 0xe4 int, 0xe8 float, two points
// (the 0x40b30c..0x40b4c4 starters; 0x409fdc reads one into a local and copies it with rep movsd of 10 dwords; the unmount event clears it with memset 0x28)
struct EasyAim { SimObject *obj1; SimObject *obj2; int unke4; float unke8; Point3F pa; Point3F pb; };

class SimCameraEasy : public SimObject
{
public:
   typedef SimObject Parent;
   int    mode;            // +0x4c (0..5: which camera mode the tick 0x409878 runs; 0 = none, set by the 0x40b30c.. starters; GUESS 0.4)
   TMat3F tmat;            // +0x50
   float  spd0, spd1, spd2;   // +0x84, +0x88, +0x8c
   Point3F vel;            // +0x90 (given to the listener: listenerSet(fx, tm, &vel); never written by the functions seen so far)
   float  spd3, spd4, spd5;   // +0x9c, +0xa0, +0xa4
   float  fov;             // +0xa8 (the console variable EasyCameraFOV, read by every camera query)
   float  gain0;           // +0xac
   float  gain1;           // +0xb0
   bool   toggle;          // +0xb4
   bool   active;          // +0xb5
   bool   playback;        // +0xb6
   int    unkb8;           // +0xb8
   PlayerPacketStreamClient *pm;   // +0xbc
   float  lastTime;        // +0xc0
   Timer  timer;           // +0xc4
   EasyAim aim;            // +0xdc .. +0x104 (0x28 B, copied/cleared as a whole)
   CamAxis ax0, ax1, ax2, ax3, ax4, ax5;   // +0x104, +0x17c, +0x1f4, +0x26c, +0x2e4, +0x35c (six separate constructor calls in retail, not an array)
   Resource<SimActionMap> sae;   // +0x3d4

   SimCameraEasy();                        // 0x4089ac
   ~SimCameraEasy();                       // slot 7, 0x4090ac
   SimManager *getMgr() { return manager; }   // GUESS: as the orbit's (the free recording functions read the manager)
   bool isLive();                          // 0x40898c (GUESS name 0.3: the test of the per-frame function 0x4095c8)
   bool onSimCameraQuery(SimCameraQuery *query);   // 0x4095c8 (GUESS name 0.3)
   void loadSae();                         // 0x4090f8 (GUESS name 0.3)
   void unloadSae();                       // 0x4091cc (GUESS name 0.3)
   bool processEvent(const SimEvent *event);   // slot 8, 0x409220
   void updateSpeeds();                    // 0x409430 (GUESS name 0.3)
   bool onAdd();                           // slot 13, 0x4094d4
   void setTarget(SimObject *t);           // 0x409554 (GUESS name 0.3)
   bool onEasyEvent(const SimEvent *event);   // 0x40b5d0 (GUESS name 0.2: the event 0x447)
   bool onSimObjectTransformQuery(SimObjectTransformQuery *q);   // 0x409860
   bool processQuery(SimQuery *query);     // 0x4095a8 (SimObject's virtual; was the twin stand-in SimCameraEasy_g::processQuery with onA/onB, 2026-12-03)
   void tick(float dt);                            // 0x409878 (GUESS name 0.3)
   void onDeleteNotify(SimObject *object);   // slot 18, 0x40a1cc
   void tickMode0(float dt);                       // 0x4098cc (GUESS name 0.3: free flight from the axes; strings EasyCameraSpeed)
   void tickMode1();                       // 0x40a9c0 (GUESS name 0.3)
   void tickMode23();                      // 0x40a51c (GUESS name 0.3)
   void tickMode4();                       // 0x40a1f8 (GUESS name 0.3)
   void tickMode5();                       // 0x40a514 (GUESS name 0.3: calls 0x40a1f8)
   void recordStart();                     // 0x409e84 (GUESS name 0.3: writes the mode and its parameters into the recording)
   bool groundZ(Point3F *pos, float *z);   // 0x40b570 (GUESS name 0.3: as the orbit's terrainHeight 0x406a30)
   void keepAboveGround();   // 0x40b26c (GUESS name 0.2)
   void startMode1(SimObject *a, SimObject *b, float e8, int e4);   // 0x40b30c (GUESS name 0.3)
   void startMode2(SimObject *a, SimObject *b, Point3F *p);         // 0x40b36c (GUESS name 0.3)
   void startMode3(SimObject *a, SimObject *b, Point3F *p);         // 0x40b3c4 (GUESS name 0.3)
   void startMode4(SimObject *a, Point3F *p, Point3F *q);           // 0x40b41c (GUESS name 0.3)
   void startMode5(SimObject *a, Point3F *p, Point3F *q);           // 0x40b4c4 (GUESS name 0.3)
   void setAims(SimObject *a, SimObject *b);   // 0x40b2ac (GUESS name 0.3: both with deleteNotify/clearNotify)
   void clearMode();                       // 0x40a1ac (GUESS name 0.3)
};
typedef char SimCameraEasy_size_check[sizeof(SimCameraEasy) == 0x3d8 ? 1 : -1];   // retail RTTI 984 B (W-049: was in cameraStandins_p.h / new)
#endif
