// Reconstruction (private header of simCameraOrbit*.cpp, retail 1.000 0x40454c-0x408800; nothing else includes it). Not a 1999 header: where the 1999
// source declared SimCameraOrbit is unknown. Every member name is a GUESS (confidence 0.3-0.5); the class names SimCameraOrbit, SimCameraOrbitEvent and
// SimCameraOrbitKilledByEvent are verified (retail RTTI), the strings "lockOrbit", "SimCameraOrbit::maxDist", "Camera", "cameraOrbit.sae", "GhostGroup",
// "focusCamera(\"orbitCamera\");" and "orbitCamera" are retail strings.
//
// Layout evidence (camorb, 2026-11-22): retail RTTI SimCameraOrbit 1060 B (0x424), base SimCollideable (Tribes: SimContainer + transform 0x94, collision mask
// 0xcc, bounding box 0xd0-0xe7, rotate flag 0xe8; the base ends at 0xec: the constructor 0x680aac stores exactly those). Constructor 0x40454c:
//   0x0ec bool   active      set by the mount event 0x414, cleared by the unmount event 0x415 (the camera is the current one)
//   0x0ed bool   dirty       set by 0x404cc0 (a target change that moved the angles)
//   0x0ee bool   rightHeld   which axis the action events 0x7a130/0x7a134/0x7a1a4 steer (0x254 or 0x344)
//   0x0ef bool   zoomOn      the 0x7a131/0x7a132 pair: zoom enabled while the stick is outside the dead zone
//   0x0f0 double lastTime    manager time (+0x80) of the last update; onAdd and 0x405418 reset it
//   0x0f8 char   killer[0x80] string of the event 0x474 (copied with strcpy); byte 0 cleared by the constructor
//   0x178 float  minDist     (onAdd: 0; 0x406cc0 sets it from the target's radius)
//   0x17c float  maxDist     console variable SimCameraOrbit::maxDist (default 200)
//   0x184 Point3F focus      the target's position (query 0x401 fills it), 0x190 Point3F offset (0, 0, 4)
//   0x19c Point3F speed      the three axis outputs (axis 0x254 * its scale at +0x29c...), 0x1a8 Point3F, 0x1b4 Point3F accel
//   0x1c0 float  dist, 0x1c4 float azimuth, 0x1c8 float elevation  (20, pi, 0 after the constructor: 0x404968 sets the same three)
//   0x1cc TMat3F lastMat     identity, 0x34 B; the tick copies the target's transform into it
//   0x200 SimCollisionSphereImage image (0x54 B; the constructor writes radius 1.75 at +0x250, centre 0 at +0x244..)
//   0x254, 0x2cc, 0x344 three control axes of 0x78 B each (constructor 0x4839fc, the second and third are copies of the first)
//   0x3c0 SimObject *target  (deleteNotify keeps it valid), 0x3c4 SimObject *target2, 0x3c8 int
//   0x3cc bool   hasSaved, 0x3d0 SimObject *savedTarget, 0x3d4 Point3F savedAngles (the kill-cam: the previous target is restored by 0x404cc0)
//   0x3e0 bool   observer    the player manager (object 0x27c, +0x4c->+0x9e8 == 3) is a spectator
//   0x3e4 PlayerPacketStreamClient *pm   0x3e8 int targetId (net id of the target)   0x3ec Point3F sentPos, 0x3f8 Point3F sentSpeed,
//   0x404 Point3F sentAccel, 0x410 Point3F sentAngles (the last values written by 0x406504)   0x41c bool recorded
//   0x420 Resource<SimActionMap> sae   "cameraOrbit.sae"
#ifndef _SIMCAMERAORBIT_H_
#define _SIMCAMERAORBIT_H_
#include <simBase.h>
#include <simContainer.h>
#include <simCollideable.h>
#include <simCollision.h>
#include <simCollisionImages.h>
#include <simEv.h>
#include <simSetIterator.h>
#include <netPacketStream.h>
#include <netGhostManager.h>
#include <simMovement.h>
#include <simAction.h>
#include <simResource.h>
#include <resManager.h>
#include <simTerrain.h>
#include <timer.h>
#include <tVector.h>
#include <bitstream.h>
#include <streamio.h>
#include <m_mat3.h>
#include "console.h"

#define SimCameraOrbitEventType   SimRangeNum(AppTypeRange, 19)    // 0x445
#define SimCameraOrbitKilledByEventType  0x474

// the control axis of the 1999 input code (retail 0x483a8c-0x484428, constructor 0x4839fc; the same class as Vehicle's Axis in vehicle_p.h, there kept as a
// pad). 0x78 B. All names are GUESSES; only what the constructor copy (0x40469b-0x404847) shows is declared: two scalars, three 16-byte records at +8, +0x18,
// +0x28 (the record at +4 points to the active one), five scalars at +0x38, a Timer at +0x4c (24 B), scalars at +0x64..+0x74.
struct AxisRec { unsigned int flags; float a, b, c; AxisRec &operator=(const AxisRec &r) { a = r.a; b = r.b; c = r.c; flags = r.flags; return *this; } };
struct CamAxis
{
   int       mode;            // +0
   AxisRec  *active;          // +4
   AxisRec   rec1;            // +8
   AxisRec   rec2;            // +0x18
   AxisRec   rec3;            // +0x28
   int       w38, w3c, w40;   // +0x38..0x40
   float     value;           // +0x44
   float     scale;           // +0x48 (the gain: the orbit multiplies the axis value with it)
   Timer     timer;           // +0x4c
   int       w64;             // +0x64
   char      c68;             // +0x68
   int       w6c, w70;        // +0x6c, +0x70
   char      c74;             // +0x74
   CamAxis();                                          // 0x4839fc
   void sub_483a8c(bool b, float x, float y);          // 0x483a8c
   void sub_483bd0(bool b, float x, float y, float z); // 0x483bd0
   void sub_483c9c(bool b, float x, float y, float z); // 0x483c9c
   void sub_483b04(bool b, float x, float y, float z); // 0x483b04
   void sub_484428();                                  // 0x484428 (clear)
   void sub_4843b0(float a, float b);                  // 0x4843b0 (reset)
   float get();                                        // 0x404460 (this file's copy: refreshes the value, returns it)
};
extern void axisSet(CamAxis *axis, int device, float value);   // 0x483d68
class HudManager;
extern HudManager *hudSub5093b8();                // 0x5093b8 (name as hudManager_p.h, which declares it void: retail returns the HUD manager)
extern void hudSetMode(bool a, bool b);           // 0x509350 (as hudManager_p.h)
class HudManager { public: void setStatusVisible(int index, bool visible); };   // 0x50a1e8 (as hudManager_p.h)
extern bool hudExtra;                             // 0x74d85c
extern bool recordOnly;                           // 0x6b7324 (GUESS name 0.2: the recorded-playback mode of the camera stream)
extern bool observerView;                         // 0x6b76b8 (GUESS name 0.2: a console/option flag; nextTarget tests it)
// was: extern void soundAnimRegister(SimObject *snd, SimObject *owner, SimActionMap *sae);     // 0x58b24c (GUESS 0.2, as simCameraSpline_p.h)  -> SimActionHandler::push/pop (simAction.h; classruns 2026-11-26 actev)
// was: extern void soundAnimUnregister(SimObject *snd, SimObject *owner, SimActionMap *sae);   // 0x58b2f8 (GUESS 0.2)  -> SimActionHandler::push/pop (simAction.h; classruns 2026-11-26 actev)
float tmatHeading(TMat3F *tm);                    // 0x4793e0 (as tank_p.h)
class Vehicle;
// the player manager (object 0x27c: retail RTTI PlayerPacketStreamClient, base SimObject, as esNavMarker_p.h) and the object 0x273 (PlayerManager); only what the camera reads
struct PacketConn { char pad[0x9e8]; int mode; };
class PlayerPacketStreamClient : public SimObject
{
public:
   PacketConn *conn;                    // +0x4c
   char   pad50[0x54 - 0x50];
   bool   offline;                      // +0x54
   char   pad55[0x68 - 0x55];
   Vehicle *vehicle;                    // +0x68
   char   pad6c[0x81 - 0x6c];
   bool   flag81;                       // +0x81
   bool   isPlayback() { return !offline && conn->mode == 3; }   // GUESS: inline in retail (the test of onAdd/processEvent)
   bool   isRecording() { return !offline && conn->mode == 2 && flag81; }
};
struct PlayerRepStub { char pad[4]; char name[1]; };   // the record findClient returns: the name at +4
class PlayerManager : public SimObject { public: PlayerRepStub *findClient(int id); };   // 0x41d760
struct SceneState { char pad[0x88]; int unk88; };
extern SceneState *sceneOf(SimManager *m);                          // 0x45920c (GUESS 0.2, as simCameraSpline_p.h)
extern void cameraFill(SceneState *scene, float *unk04);            // 0x45aabc (GUESS 0.2)
extern void listenerSet(SimObject *fx, TMat3F *tm, Point3F *vel);   // 0x5af93c (GUESS 0.2)
extern float worldFarPlane;                                         // 0x6eaa10 (GUESS 0.2)
// the answer of the object query 0x494 (a shape-instance query: the target hands out its shape): type, a flag byte at +8, two ints, the result at +0x18
struct ShapeInstQuery : public SimQuery
{
   int    pad4;
   char   flag8;
   char   pad9[7];
   int    unk10, unk14;
   struct { char pad[0x70]; struct { char pad[4]; float radius; Point3F center; } *shape; } *inst;   // +0x18 (the shape instance: its shape at +0x70: radius +4, centre z +0x10)
};
void clampAround(float *v, float center, float range);   // 0x4064c0 (GUESS 0.3)
void clampSymmetric(float *v, float limit);              // 0x4055e0 (GUESS 0.2)
void sub_406f34();                                       // 0x406f34 (an empty function)
// the free functions the swapped Vehicle/Tank/Herc/ES files call by these names
extern void vehicleAttachCamera(SimObject *cam, Vehicle *v);   // 0x406cc0 (GUESS 0.2)
extern void sub_4053d4(SimObject *o);                          // 0x4053d4 (GUESS 0.1)
extern SimContainer *findObject(SimManager *m, SimObjectId id, SimContainer *);   // 0x407854 (a container of the manager, by id)
extern void sub_40682c(SimObject *cam, StreamIO *s);           // 0x40682c (reads a recorded camera event)
extern void sub_406504(SimObject *cam, StreamIO *s);           // 0x406504 (writes the recorded state)
extern void sub_40741c(SimManager *m, int controlType, int tgt);   // 0x40741c

class SimCameraOrbit;

// stub of the retail Vehicle (2,864 B, base SimMovement): only the members the camera reads, at their retail offsets (vehicle_p.h has the real class; it cannot be
// included here: it declares its own Axis)
class Vehicle : public SimMovement
{
public:
   char   pad1fc[0x20d - sizeof(SimMovement)];
   bool   flag20d;                      // +0x20d
   char   pad20e[0x210 - 0x20e];
   int    mode;                         // +0x210 (0: normal)
   char   pad214[0x428 - 0x214];
   unsigned int unk428;                 // +0x428 (a team/side mask)
   char   pad42c[0x430 - 0x42c];
   char   disabled;                     // +0x430
   char   pad431[0x5d8 - 0x431];
   unsigned char flags5d8;              // +0x5d8 (bit 1: remote/ghost-controlled)
   char   pad5d9[0xb30 - 0x5d9];
   bool   isGhost() { return (flags5d8 & 1) != 0; }   // GUESS: inline in retail
   bool   isDestroyed() { return mode == 0 && disabled == 0; }   // GUESS: inline in retail (mode == 0 && !disabled)
};

class SimCameraOrbitEvent : public SimEvent
{
public:
   SimNetObject *obj;       // +0x20 the vehicle to look at (sent as a ghost index; 0 when the ghost is unknown)
   Point3F p;               // +0x24, +0x28, +0x2c (GUESS: dist, azimuth, elevation of the camera, as restoreTarget takes them)
   SimCameraOrbitEvent();   // 0x40726c
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);     // 0x4072b8
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);   // 0x407348
   DECLARE_PERSISTENT(SimCameraOrbitEvent);
};

class SimCameraOrbitKilledByEvent : public SimEvent
{
public:
   char name[128];          // +0x20 (the killer's name, length coded in 7 bits)
   SimCameraOrbitKilledByEvent();   // 0x407488
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);     // 0x4074c0
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);   // 0x4074fc
   DECLARE_PERSISTENT(SimCameraOrbitKilledByEvent);
};

class SimCameraOrbitEvent;
#ifndef RESHOLDER_DECLARED                 // one stand-in, declared in several private headers (each guards it)
#define RESHOLDER_DECLARED
struct ResHolder { char pad[0x60]; ResourceManager *rm; };   // what the manager returns for id 2 (as vehicle_p.h)
#endif
class SimCameraOrbit : public SimCollideable
{
public:
   typedef SimCollideable Parent;
   bool   active;               // +0xec
   bool   dirty;                // +0xed
   bool   rightHeld;            // +0xee
   bool   zoomOn;               // +0xef
   double lastTime;             // +0xf0
   char   killer[0x80];         // +0xf8
   float  minDist;              // +0x178
   float  maxDist;              // +0x17c
   int    pad180;               // +0x180
   Point3F focus;               // +0x184
   Point3F eyeOffset;           // +0x190
   Point3F speed;               // +0x19c
   Point3F speed2;              // +0x1a8
   Point3F accel;               // +0x1b4
   float  dist;                 // +0x1c0
   float  azimuth;              // +0x1c4
   float  elevation;            // +0x1c8
   TMat3F lastMat;              // +0x1cc
   SimCollisionSphereImage image;   // +0x200
   CamAxis axisA;               // +0x254
   CamAxis axisB;               // +0x2cc
   CamAxis axisC;               // +0x344
   int    pad3bc;               // +0x3bc
   SimObject *target;           // +0x3c0
   SimObject *target2;          // +0x3c4
   int    unk3c8;               // +0x3c8
   bool   hasSaved;             // +0x3cc
   SimObject *savedTarget;      // +0x3d0
   Point3F savedAngles;         // +0x3d4
   bool   observer;             // +0x3e0
   SimObject *pm;               // +0x3e4
   int    targetId;             // +0x3e8
   Point3F sentPos;             // +0x3ec
   Point3F sentSpeed;           // +0x3f8
   Point3F sentAccel;           // +0x404
   Point3F sentAngles;          // +0x410
   bool   recorded;             // +0x41c
   Resource<SimActionMap> sae;  // +0x420

   SimManager *getMgr() { return manager; }            // GUESS: the free helper functions read the manager
   SimCameraOrbit();                                   // 0x40454c
   ~SimCameraOrbit();                                  // slot 7, 0x404988
   void resetView();                                   // 0x404968 (GUESS name 0.3)
   void drawHud();                                     // 0x4049e0 (GUESS name 0.2)
   void restoreTarget(SimObject *to, float d, float azim, float elev);  // 0x404cc0 (GUESS name 0.3: attaches to a target and sets dist/azimuth/elevation from angles)
   void loadSae();                                     // 0x406bf4 (GUESS name 0.3)
   void initAxes();                                    // 0x405418 (GUESS name 0.3)
   bool terrainHeight(Point3F *pos, float *z);   // 0x406a30 (GUESS name 0.3)
   bool groundHeight(const Point3F *from, float *outZ);   // 0x406a6c (GUESS name 0.3)
   void update();                                      // 0x40565c (GUESS name 0.3: the per-frame step: moves the camera)
   void nextTarget(int dir);                           // 0x406f38 (GUESS name 0.3: cycles to the next/previous vehicle)
   void updateAxes();                                  // 0x405610 (GUESS name 0.3: the three axis values times their scale)
   bool onSimCameraQuery(SimCameraQuery *query);       // 0x405518
   bool onSimObjectTransformQuery(SimObjectTransformQuery *query);   // 0x4055c8
   bool processEvent(const SimEvent *event);           // slot 8
   bool processQuery(SimQuery *query);                 // slot 9, 0x4054ac
   bool onAdd();                                       // slot 13
   void onRemove();                                    // slot 14
   void onDeleteNotify(SimObject *object);             // slot 18
   bool onSimActionEvent(const SimActionEvent *event);   // 0x405174 (GUESS name)
   bool onSimCameraOrbitEvent(const SimCameraOrbitEvent *event);   // 0x4070d0 (GUESS name)
};

#endif
