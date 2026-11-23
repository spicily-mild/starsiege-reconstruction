// Reconstruction (private header of simCameraWaypoint*.cpp; nothing else includes it). Not a 1999 header: where the 1999 source declared the three
// classes is unknown. Every member name is a GUESS (confidence 0.3-0.5); the class names are verified (retail RTTI), the "camera::waypoint%d" script
// function name (0x48e3cc) and the inspector ids (0x61b48/0x61b49 values, 0x61b4a/0x61b4b action buttons) are retail evidence.
//
// Layout evidence (retail RTTI sizes and constructors):
//  SimCameraWaypoint 416 B (0x1a0), base SimMarker (0x194 B in Tribes): constructor 0x48d554 stores 0.6f at +0x194, 20.0f at +0x198 and 0 at +0x19c; the
//     inspector 0x48dba0/0x48dcb4 shows +0x194 as an angle in degrees (clamped 10..170, stored times pi/360) and +0x198 as a plain value (min 1e-6).
//     A waypoint is a point of a camera path: the group parent (SimCameraPathGroup) collects them into the path rep.
//  SimCameraPathRep 172 B (0xac), base SimContainer (0x94 B): constructor 0x48de2c; +0x94 a Vector<CamWaypoint> (36-byte elements; block size 5),
//     +0xa4 char *name (the path name; strnew copy made by onNameChange, 0x48e358), +0xa8 an int written/read with 32 bits by pack/unpackUpdate.
//     netFlags (+0x4c) gets ScopeAlways (0x40) and Ghostable (0x100).
//  SimCameraPathGroup 112 B (0x70), base SimGroup (0x6c B): constructor 0x48e78c sets the SimSet byte at +0x5d (stable) and stores 0 at +0x6c: the one
//     SimCameraPathRep the group holds (addObject refuses a second one with a message box).
//  SimCameraSpline 176 B (0xb0), base SimObject: constructor 0x48ef14 (Vector at +0x78, block size 5; +0xac = 0).
#ifndef _SIMCAMERAWAYPOINT_P_H_
#define _SIMCAMERAWAYPOINT_P_H_
#include "simBase.h"
#include "simContainer.h"
#include "simMarker.h"
#include "simEv.h"
#include "inspect.h"
#include "tVector.h"
#include "bitstream.h"
#include "streamio.h"
#include "m_mat3.h"
#include "m_quat.h"

// retail 0x006c7034/0x006c70cc/0x006c7164 registration objects; tags 'SCPR' 0x10d, 'SCPW' 0x10f, 'SCPG' 0x10e (static initialiser 0x48e884)

// one point of a camera path (36 B, 0x24): position, orientation as a quaternion and the two floats of the waypoint (field of view, speed)
struct CamWaypoint
{
   Point3F pos;       // +0
   QuatF   rot;       // +0xc
   float   fov;       // +0x1c (GUESS: the inspector's angle, +0x194 of the waypoint)
   float   speed;     // +0x20 (GUESS: the waypoint's +0x198)
};

class SimCameraPathGroup;
class SimCameraPathRep;

// the event the spline posts to the path rep for each waypoint it passes (type 0x473; +0x20 the waypoint number; GUESS name)
struct CamWaypointEvent : SimEvent { int index; };

enum CamWpInspectIds { CAMWP_ID_FOV = 0x61b48, CAMWP_ID_SPEED = 0x61b49, CAMWP_ID_BTN_A = 0x61b4a, CAMWP_ID_BTN_B = 0x61b4b };

class SimCameraWaypoint : public SimMarker
{
public:
   typedef SimMarker Parent;
   float fov;          // +0x194 (GUESS)
   float speed;        // +0x198 (GUESS)
   int   unk19c;       // +0x19c

   static Persistent::TaggedClass<SimCameraWaypoint> t;   // 0x6c70cc
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5, 0x48d544

   SimCameraWaypoint();                                   // 0x48d554
   ~SimCameraWaypoint();                                  // slot 7, 0x48eb88 (implicit)
   void updatePath();                                     // 0x48d584 (GUESS name): has the group rebuild its path rep
   bool processEvent(const SimEvent *event);              // slot 8
   bool onSimObjectTransformEvent(const SimObjectTransformEvent *event);   // slot 51
   bool onSimMessageEvent(const SimMessageEvent *event);  // 0x48d5f8 (GUESS name)
   bool getDirection(Point3F *dir);                       // 0x48d804 (GUESS name)
   void getWaypoint(CamWaypoint *wp);                     // 0x48d930 (GUESS name)
   void setWaypoint(const CamWaypoint *wp);               // 0x48db18 (GUESS name)
   void inspectRead(Inspect *insp);                       // slot 11
   void inspectWrite(Inspect *insp);                      // slot 12
   Persistent::Base::Error read(StreamIO &, int version, int);    // slot 0
   Persistent::Base::Error write(StreamIO &, int version, int);   // slot 1
   virtual Int32 getDefaultShape();                       // slot 45, 0x48ee94
};

class SimCameraPathRep : public SimContainer
{
public:
   typedef SimContainer Parent;
   Vector<CamWaypoint> wp;    // +0x94 (count, size, block, flags, array at +0xa0)
   char *pathName;            // +0xa4
   int   pathId;              // +0xa8

   static Persistent::TaggedClass<SimCameraPathRep> t;    // 0x6c7034
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5, 0x48d53c

   SimCameraPathRep();                                    // 0x48de2c
   ~SimCameraPathRep();                                   // slot 7, 0x48de64
   CamWaypoint *nextTo(const Point3F *cur);           // 0x48deac (GUESS name)
   CamWaypoint *prevTo(const Point3F *cur);           // 0x48dfec (GUESS name)
   int indexOf(const Point3F *cur);                   // 0x48e120 (GUESS name)
   void onGroupAdd();                                     // slot 15, 0x48e254
   void rebuild();                                        // 0x48e27c (GUESS name)
   void onNameChange(const char *name);                   // slot 17, 0x48e358
   bool processEvent(const SimEvent *event);              // slot 8, 0x48e3b4
   bool fireWaypoint(const SimEvent *event);                                   // 0x48e3cc ("camera::waypoint%d" script function; GUESS name)
   void inspectRead(Inspect *insp);                       // slot 11, 0x48e6e4
   void inspectWrite(Inspect *insp);                      // slot 12, 0x48e6e8
   DWORD packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream);   // slot 25
   void unpackUpdate(Net::GhostManager *gm, BitStream *stream);              // slot 26
   Persistent::Base::Error read(StreamIO &, int version, int);    // slot 0
   Persistent::Base::Error write(StreamIO &, int version, int);   // slot 1
};

class SimCameraPathGroup : public SimGroup
{
public:
   typedef SimGroup Parent;
   SimCameraPathRep *pathRep;   // +0x6c

   static Persistent::TaggedClass<SimCameraPathGroup> t;  // 0x6c7164
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5, 0x48d54c

   SimCameraPathGroup();                                  // 0x48e78c
   SimObject *addObject(SimObject *obj);                  // slot 23
   void removeObject(SimObject *obj);                     // slot 24
   void rebuildRep();                                     // 0x48e874 (GUESS name)
};

#endif
