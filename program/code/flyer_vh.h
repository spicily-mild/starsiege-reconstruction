// Reconstruction (private header of flyer_p*.cpp; nothing else includes it). Not a 1999 header: where the 1999 source declared Flyer is
// unknown. Names are GUESSES (confidence 0.2-0.4) unless a string names them. Layout evidence: retail RTTI Flyer 3,920 B (0xf50; type
// descriptor 0x439138, base Vehicle 0xb30, vtable 0x6b9474, 77 slots, tag 'FLYR' 0x112 at 0x6b966c). Flyer members start at 0xb30.
// Vehicle is the vehicle_p.h one (another run's: included, not edited). The twin is Tank (tank_p.h: same slot order).
#ifndef _FLYER_VH_H_
#define _FLYER_VH_H_
#include "vehicle_p.h"
#include "simCollideable.h"

// the recorded controls (readRecordedControls 0x4427e8 reads six floats to +0xb40..+0xb54; writeRecordedControls 0x4426d4 writes them)
struct FlyerRecorded { EulerF e; float f4c, f50, f54; };   // e = +0xb40..+0xb4b (0x43ceb4 calls EulerF::makeMatrix on it)   // +0xb40..+0xb57; then two more floats at +0xb70, +0xb74

// the Flyer vehicle definition (retail 0x4421d4 setVehicleType reads +0x1c8 the pod count and +0x1cc.. a Point3F per pod, 12 B each; GUESS 0.3 names)
class FlyerDef : public VehicleDef
{
public:
   char   padFD[0x1c8 - sizeof(VehicleDef)];
   int    numPods;                       // +0x1c8
   Point3F podOffset[4];                 // +0x1cc
   char   padFD2a[0x20c - 0x1fc];
   float  f20c;                          // +0x20c (the collision sphere radius, definition_reads.csv: FlyerColl.sphereRad)
   float  f210, f214;                    // +0x210, +0x214 (GUESS 0.2: forward / backward speed limits read by 0x43f948)
   float  f218, f21c;                    // +0x218, +0x21c (GUESS 0.1: read by 0x43ea20: a speed limit and a scale)
   float  f220, f224, f228;              // +0x220.. (GUESS 0.1: read by 0x43b194, 0x43b1a4, 0x43b1b4)
   float  f22c, f230, f234;              // +0x22c, +0x230, +0x234 (GUESS 0.1: read by 0x43ea20 and 0x43e59c)
};

// the object embedded at Flyer +0xce4 (GUESS 0.2 name; evidence: retail 0x43ff3c-0x440008 take it as `this`, keep three object references at +8, +0xc,
// +0x10 that they register with the owner (+0) for delete notices (SimObject::deleteNotify/clearNotify), a state word at +0x2c and a mode at +0x30)
class FlyerTrack
{
public:
   SimObject *owner;                     // +0
   int    pad04;
   SimObject *refA;                      // +8 (0x43ffd8)
   SimObject *refB;                      // +0xc (0x43ff78)
   SimSet *refC;                         // +0x10 (0x43ffa8)
   Point3F pos14;                        // +0x14 (GUESS 0.2: the point looked at; copy of pos20, plus the position of a SimCollideable when set)
   Point3F pos20;                        // +0x20 (GUESS 0.2: the point passed to 0x43fc88)
   int    state2c;                       // +0x2c
   int    mode30;                        // +0x30
   char   pad34[0x38 - 0x34];
   int    mode38;                        // +0x38 (was Flyer modeD1c: GUESS 0.2: 0..2, set by event kind 0x10)
   char   pad3c;
   char   flag3d;                        // +0x3d (GUESS 0.2: set when refC holds a group)
   void   sub_43ff3c();                  // 0x43ff3c (GUESS 0.2: mode 1)
   void   sub_43ff4c();                  // 0x43ff4c (GUESS 0.2: drops every reference, mode 2)
   void   setRefB(SimObject *o);         // 0x43ff78 (GUESS 0.2)
   void   setRefC(SimObject *o);         // 0x43ffa8
   void   setRefA(SimObject *o);         // 0x43ffd8
   void   onDeleteNotify(SimObject *o); // 0x440008 (GUESS 0.2: clears the reference to a deleted object)
   char   pad3e[2];
   float  f40, f44;                      // +0x40, +0x44 (was Flyer fD24, fD28: event kind 0x80 converts two ints)
   void   sub_43fc88(SimObject *o, const Point3F *p);
   void   sub_43fe00();                  // 0x43fe00 (GUESS 0.1: step to the next member of the group refC)   // 0x43fc88 (GUESS 0.1: 376 B, not written)
};

int sub_4ad0c8(Vehicle *v, SimSet *s);   // 0x4ad0c8 Vehicle::nearestGroupMember (stand-in: that header is vehicleOrders.h)
class Flyer : public Vehicle
{
public:
   char   padB30[0xb3c - 0xb30];
   float  fB3c;                          // +0xb3c (GUESS 0.1: copied to +0xc4c by 0x43ceb4)
   FlyerRecorded rec;                    // +0xb40 (GUESS 0.3; evidence: 0x4427e8 reads six floats here)
   Point3F recB58;                       // +0xb58 (GUESS 0.2: recorded position, 0x43ceb4)
   char   padB64[0xb70 - 0xb64];
   float  recB70, recB74;                // +0xb70, +0xb74 (readRecordedControls reads them last; GUESS 0.3)
   float  fB78;                          // +0xb78 (GUESS 0.1: set to lastStep - 1.0 by 0x43d630)
   char   padB7c[0xc41 - 0xb7c];
   char   flagC41;                       // +0xc41 (set to 1 by readRecordedControls; GUESS 0.2)
   char   padC42[0xc48 - 0xc42];
   float  fC48, fC4c;                    // +0xc48 (now), +0xc4c (GUESS 0.1)
   char   padC50[0xc74 - 0xc50];
   Point2F v74;                          // +0xc74, +0xc78 (GUESS 0.1: cleared by 0x43ceb4)
   float  stepDelta;                     // +0xc7c (time since the last step, set by stepGate 0x4376bc; Herc +0xcb4, Tank +0xc2c)
   float  lastStep;                      // +0xc80
   float  prevStep;                      // +0xc84
   char   padC88[0xc90 - 0xc88];
   float  fC90;                          // +0xc90 (GUESS 0.1: scaled by 0.02 and truncated by 0x43f9d0)
   char   padC94[0xca0 - 0xc94];
   Point3F vCA0;                         // +0xca0 (GUESS 0.2: a Point3F of the three noise amounts used by 0x43fa3c)
   char   padCAC[0xce4 - 0xcac];
   FlyerTrack notifyCE4;                // +0xce4
   char   padCE8[0xd40 - 0xce4 - sizeof(FlyerTrack)];
   Point3F vD40;                         // +0xd40 (GUESS 0.2: steering/throttle inputs, clamped to -1..1 by 0x43fa3c)
   float  fD4c;                          // +0xd4c (GUESS 0.2: throttle -1..1, set by 0x43f948)
   char   padD50[0xd58 - 0xd50];
   float  fD58;                          // +0xd58 (GUESS 0.1: a minimum height above the ground, 0x43d630)
   char   flagD5c;                       // +0xd5c (GUESS 0.1)
   char   padD5d[0xd68 - 0xd5d];
   char   flagD68;                       // +0xd68 (cleared by setVehicleType; GUESS 0.2)
   char   padD69[0xd74 - 0xd69];
   int podPart[4];            // +0xd74 (Damage parts found by id table 0x6b9704; 0 when the shape has none; GUESS 0.3)
   int partD84;               // +0xd84 (the part 0x32; GUESS 0.2)
   int partD88[4];            // +0xd88 (the parts of id table 0x6b9714; GUESS 0.3)
   char   padD98[0xee8 - 0xd98];
   int    podZero[12];                   // +0xee8 (the first numPods are cleared; GUESS 0.2)
   Point3F podPos[4];                    // +0xf18 (pod node positions; GUESS 0.3)
   int    unkF48;                        // +0xf48
   TS::ShapeInstance::Thread *thread;   // +0xf4c (GUESS 0.3: a thread created on the shape instance)

   virtual void setVehicleType(int id);                     // slot 64, 0x4421d4
   virtual void onDeleteNotify(SimObject *);                // slot 18, 0x43760c
   virtual void onRemove();                                 // slot 14, 0x4381b4
   virtual int vfunc61();                                   // slot 61, 0x4391a8
   virtual bool vfunc65();                                  // slot 65, 0x4391c8
   bool   onSimMessageEvent(const SimMessageEvent *ev);     // 0x4386cc (processEvent case 0x401)
   void   sub_4379bc(int a);                                // 0x4379bc (GUESS 0.1: stops and releases the vehicle's sounds; called by onRemove with 0)
   void   sub_43c3cc();                                     // 0x43c3cc (GUESS 0.1: the 0x401 message handler)
   bool   sub_46ab2c(const SimMessageEvent *ev);            // 0x46ab2c (a Vehicle member in retail)
   virtual Point3F getEyePosition();                        // slot 72, 0x439330
   virtual void setMode(int newMode);                       // slot 55, 0x43ab60
   float  sub_43b194();                                     // 0x43b194 (GUESS 0.1: a float of the vehicle definition, +0x220)
   float  sub_43b1a4();                                     // 0x43b1a4 (+0x224)
   float  sub_43b1b4();                                     // 0x43b1b4 (+0x228)
   bool   sub_4400a0(const SimEvent *ev);                   // 0x4400a0 (GUESS 0.2)
   void   sub_440234(unsigned id);                                     // 0x440234 (GUESS 0.2)
   bool   sub_44006c(const SimEvent *ev);                   // 0x44006c (GUESS 0.2: hands event types 1..4 to the tracker)
   virtual void vfunc59();                                  // slot 59, 0x43ae28
   virtual void getMountPosition(int mount, Point3F *out);  // slot 71, 0x43afd0
   virtual bool addForce(int ftype, const Point3F &vector, bool ignoreMass = false);   // SimMovement slot 53, 0x43b028
   bool   sub_43aff8(SimImageTransformQuery *q);            // 0x43aff8 (GUESS 0.1, twin of Tank::sub_432a58)
   bool   sub_43b020(SimQuery *q);                          // 0x43b020 (processQuery case 0x495, twin of Tank::sub_432a80)
   static VehicleDef *findDef(int id);   // 0x43705c
   bool   stepGate(float interval);      // 0x4376bc (GUESS names of the four, as Herc/Tank: herc_p.h; twins of Herc 0x49aefc..)
   void   onSimTimerEvent();             // 0x437718
   void   stepIfDue();                   // 0x437734
   void   sub_43ceb4();                  // 0x43ceb4 (GUESS 0.1)
   void   sub_43fa3c();                  // 0x43fa3c (GUESS 0.2)
   bool   sub_43d630(const SimEvent *ev);  // 0x43d630 (see flyer_vh3.cpp)
   void   resetControls();               // 0x43762c
   void   sub_4404ac();                  // 0x4404ac (GUESS 0.1; called by 0x43d630, 0x43fa..)
   void   sub_43ea20(float f);           // 0x43ea20 (GUESS 0.1)
   void   sub_43e59c(const Point2F &p, float f);   // 0x43e59c (GUESS 0.1)
   void   sub_43d904();                  // 0x43d904
   void   sub_43f9d0();                  // 0x43f9d0
   bool   sub_43f4f4();                  // 0x43f4f4 (GUESS 0.1)
   void   sub_43f948(float v);           // 0x43f948 (GUESS 0.2)
   void   tick();                        // 0x43777c (not written)
   virtual bool processArguments(int argc, const char **argv);   // 0x442618
   virtual void writeRecordedControls();                    // slot 75, 0x4426d4
   virtual void readRecordedControls(StreamIO *stream);     // slot 76, 0x4427e8
   Persistent::Base::Error read(StreamIO &sio, int version, int user);    // slot 0, 0x4420b4
   Persistent::Base::Error write(StreamIO &sio, int version, int user);  // slot 1, 0x442148
   DECLARE_PERSISTENT(Flyer);            // slot 5 getClass 0x4420ac, retail static 0x6b966c (TaggedClass<Flyer>, 'FLYR')
};

// the global Vector<int> of the Flyer file that starts at 0x43b080 (retail 0x71e4b4, startup anchor INIT 20; GUESS name 0.2, twin of
// tankDamageLists 0x71e494 in tank_p.h); used by flyer_p5b.cpp slot 59
extern Vector<int> flyerDamageLists;
#endif
