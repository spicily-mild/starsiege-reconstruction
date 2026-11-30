// Reconstruction (private header of simCameraWaypoint_p*.cpp that hold the SimCameraSpline code, retail 0x48ef14-0x49045c; nothing else includes it).
// Not a 1999 header; every member name is a GUESS (confidence 0.3-0.5); the class name SimCameraSpline is verified (retail RTTI) and "spline.sae",
// "Camera" and "trail" are retail strings. Kept apart from simCameraWaypoint_p.h so that the first file does not pull in simAction.h (its default
// argument ".sae" would add a literal that retail's first file does not have, C38).
//
// Layout evidence: retail RTTI SimCameraSpline 176 B (0xb0), base SimObject (0x4c B in Tribes), constructor 0x48ef14, setPath 0x48ef40, buildSegments
// 0x48f5f0, advance 0x4901bc, onAdd 0x48f0f8, the camera query 0x48f388:
//   0x4c Point3F pos       current camera position (query 0x401 returns it; the camera query copies it into the TMat3F)
//   0x58 QuatF   rot       current orientation (interpolated between two path segments)
//   0x68 float   fov       current field of view (interpolated between the two waypoints, camera query: cameraInfo.fov)
//   0x6c float   speed     smoothed speed factor (the timer event moves it 5% towards 0x70 each tick)
//   0x70 float   speedGoal the speed value of the waypoint the camera starts from (CamWaypoint::speed)
//   0x74 float   lastTime  the manager time (+0x80) of the last advance
//   0x78 Vector<CamSegment> seg   the sampled path between two waypoints (15 samples, count/size/block/flags/array at 0x78..0x84)
//   0x88 float   segPos    distance travelled inside the current segment
//   0x8c float   pathPos   distance travelled between the two waypoints
//   0x90 float   pathLen   length of the sampled path between the two waypoints
//   0x94 int     unk94
//   0x98 CamSegment *cur   the current segment
//   0x9c CamWaypoint *wpA  the waypoint the camera has just passed
//   0xa0 CamWaypoint *wpB  the one it flies to
//   0xa4 SimCameraPathRep *rep   the path (clearNotify/deleteNotify keep it valid)
//   0xa8 Vector<CamWaypoint> *repWps   &rep->wp (+0x94 of the rep)
//   0xac Resource<SimActionMap> sae   "spline.sae" (registered with the object that is id 1 of the manager)
#ifndef _SIMCAMERASPLINE_P_H_
#define _SIMCAMERASPLINE_P_H_
#include "simCameraWaypoint_p.h"
#include "simAction.h"
#include "simResource.h"
#include <resManager.h>
#include "simCamera.h"

// one sample of the path between two waypoints (32 B): position, orientation, distance to the next sample
struct CamSegment
{
   Point3F pos;       // +0
   QuatF   rot;       // +0xc
   float   length;    // +0x1c
};

// the event the spline posts to its path rep each time it starts a new segment (retail RTTI SplineUpdateEvent: 36 B, base SimEvent, vtable 0x6c4d24 with
// 10 slots: its non-inline functions are in another file, so no vtable is emitted here; the constructor is inline: type 0x473, flags Guaranteed and Ordered,
// +0x20 the number of the waypoint the spline flies to). The path rep's processEvent (fireWaypoint 0x48e3cc) reads the number.
class SplineUpdateEvent : public SimEvent
{
public:
   int index;   // +0x20
   SplineUpdateEvent() { flags.set(Guaranteed); flags.set(Ordered); type = 0x473; index = 0; }
   void dump();   // declared only: keeps the vtable out of this file
};

// was: extern void soundAnimRegister(SimObject *snd, SimObject *owner, SimActionMap *sae);     // 0x58b24c (GUESS 0.2, as in herc_p1.cpp)  -> SimActionHandler::push/pop (simAction.h; classruns 2026-11-26 actev)
// was: extern void soundAnimUnregister(SimObject *snd, SimObject *owner, SimActionMap *sae);   // 0x58b2f8 (GUESS 0.2)  -> SimActionHandler::push/pop (simAction.h; classruns 2026-11-26 actev)
// was: struct SceneState { pad[0x88]; int unk88; }, SceneState *sceneOf(SimManager *) 0x45920c, void cameraFill(SceneState *, float *) 0x45aabc:
// ActionCoordinator::find, cameraState +0x88 and getFade(SimCameraInfo *) (actionCoordinator.h; the camera .cpp files include it). W-052, 2026-11-29.
// was: extern void listenerSet(SimObject *fx, TMat3F *tm, Point3F *vel);   // 0x5af93c (GUESS 0.2) -> Sfx::Manager::setListenerTransform (soundFX.h; 2026-11-30)
// was: extern float worldFarPlane;   // 0x6eaa10 (GUESS 0.2) -> SimTerrain::CurrentScopeDistance (simTerrain.h, defined by the swapped simTerrain.cpp; 2026-11-30)
#include "simTerrain.h"

class SimCameraSpline : public SimObject
{
public:
   typedef SimObject Parent;
   Point3F pos;                  // +0x4c
   QuatF rot;                    // +0x58
   float fov;                    // +0x68
   float speed;                  // +0x6c
   float speedGoal;              // +0x70
   float lastTime;               // +0x74
   Vector<CamSegment> seg;       // +0x78
   float segPos;                 // +0x88
   float pathPos;                // +0x8c
   float pathLen;                // +0x90
   int unk94;                    // +0x94
   CamSegment *cur;              // +0x98
   CamWaypoint *wpA;             // +0x9c
   CamWaypoint *wpB;             // +0xa0
   SimCameraPathRep *rep;        // +0xa4
   Vector<CamWaypoint> *repWps;  // +0xa8
   Resource<SimActionMap> sae;   // +0xac

   SimCameraSpline();                                              // 0x48ef14
   void setPath(SimCameraPathRep *p);                              // 0x48ef40 (GUESS name)
   void loadSae();                                                 // 0x48efe8 (GUESS name)
   void unloadSae();                                               // 0x48f0a4 (GUESS name)
   bool onAdd();                                                   // slot 13
   bool processEvent(const SimEvent *event);                       // slot 8
   bool onSimActionEvent(const SimEvent *event);                   // 0x48f1a8
   bool onSimCameraMountEvent(const SimCameraMountEvent *event);   // 0x48f1ac
   bool onSimCameraRemountEvent(const SimCameraRemountEvent *event);   // 0x48f204
   bool onSimCameraUnmountEvent(const SimCameraUnmountEvent *event);   // 0x48f240
   bool onSimTimerEvent(const SimTimerEvent *event);               // 0x48f258
   void onDeleteNotify(SimObject *object);                         // slot 18, 0x48f354
   bool processQuery(SimQuery *query);                             // slot 9
   bool onSimCameraQuery(SimCameraQuery *query);                   // 0x48f388
   bool onSimObjectTransformQuery(SimObjectTransformQuery *query);   // 0x48f5bc
   void buildSegments(CamWaypoint *start);                         // 0x48f5f0 (GUESS name)
   void advance();                                                 // 0x4901bc (GUESS name)
};

typedef char SimCameraSpline_size_check[sizeof(SimCameraSpline) == 0xb0 ? 1 : -1];   // retail RTTI 176 B (W-049: was in cameraStandins_p.h / new)
#endif
