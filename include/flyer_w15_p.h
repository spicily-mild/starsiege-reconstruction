// flyer_w15_p.h (flyerw15, 2026-12-05): private copy of flyer_w8_p.h plus the collision chain 0x4399b4-0x43ab60 (processCollision slot 46, 0x439c6c, 0x43a1a4, 0x43a9f0). Nothing else includes it.
// flyer_ub.h (160th wg_flyer_a): copy of flyer_rb.h plus Flyer::vfunc63 (slot 63, 0x4391ac) and bool onSimActionEvent unchanged.
// flyer_rb.h (153rd wf_flyer_a): copy of flyer_q.h (itself a copy of recon/include/flyer_p.h with sndId/sndHandle at +0xb34/+0xb38 (HEADER REQUEST for flyer_p.h, 152nd we_flyer_a)
// Reconstruction (private header of flyer_p*.cpp; nothing else includes it). Not a 1999 header: where the 1999 source declared Flyer is
// unknown. Names are GUESSES (confidence 0.2-0.4) unless a string names them. Layout evidence: retail RTTI Flyer 3,920 B (0xf50; type
// descriptor 0x439138, base Vehicle 0xb30, vtable 0x6b9474, 77 slots, tag 'FLYR' 0x112 at 0x6b966c). Flyer members start at 0xb30.
// Vehicle is the vehicle_p.h one (another run's: included, not edited). The twin is Tank (tank_p.h: same slot order).
#ifndef _FLYER_W15_P_H_
#define _FLYER_W15_P_H_
#include "vehicle_p.h"
#include "soundFX.h"
#include "simCollideable.h"

// the recorded controls (readRecordedControls 0x4427e8 reads six floats to +0xb40..+0xb54; writeRecordedControls 0x4426d4 writes them)
struct FlyerRecorded { EulerF e; float f4c, f50, f54; };   // +0xb40..+0xb57; then two more floats at +0xb70, +0xb74

// the Flyer vehicle definition (retail 0x4421d4 setVehicleType reads +0x1c8 the pod count and +0x1cc.. a Point3F per pod, 12 B each; GUESS 0.3 names)
class FlyerDef : public VehicleDef
{
public:
   char   padFD[0x1c8 - sizeof(VehicleDef)];
   int    numPods;                       // +0x1c8
   Point3F podOffset[4];                 // +0x1cc
   int    snd1fc, snd200, snd204, snd208;   // +0x1fc.. (GUESS 0.3: sound ids: 0x437a50 compares them with Flyer sndId)
   char   padFD2[0x220 - 0x20c];
   float  f220, f224, f228;              // +0x220.. (GUESS 0.1: read by 0x43b194, 0x43b1a4, 0x43b1b4)
};

// the object embedded at Flyer +0xce4 (GUESS 0.2 name; evidence: retail 0x43ff3c-0x440008 take it as `this`, keep three object references at +8, +0xc,
// +0x10 that they register with the owner (+0) for delete notices (SimObject::deleteNotify/clearNotify), a state word at +0x2c and a mode at +0x30)
struct FlyerPartRef { char pad[0x18]; float maxHealth, health; char hidden; };   // w7: +0x18/+0x1c floats read by 0x43b290 (health/max GUESS 0.3), the byte at +0x20 tested by 0x43b53c   // GUESS 0.2: the object a pod's damage part id leads to (byte at +0x20 tested)
// the render image of one pod node (0x4c B; GUESS 0.2; evidence 0x4386e4: itype +4, sortValue +8, a transform at +0x14 whose rotation is copied from the vehicle image
// and whose translation is m_mul(podPos, image xform), the shape instance at +0x48)
struct FlyerPodImage { char pad0[4]; int itype; float sortValue; char padc[8]; TMat3F xform; TS::ShapeInstance *shape; };
class FlyerTrack
{
public:
   SimObject *owner;                     // +0
   char   flag04;                        // +4 (flyerw15 GUESS 0.2: tested by 0x43a9f0; was int pad04)
   char   pad05[3];
   SimObject *refA;                      // +8 (0x43ffd8)
   SimObject *refB;                      // +0xc (0x43ff78)
   SimObject *refC;                      // +0x10 (0x43ffa8)
   char   pad14[0x2c - 0x14];
   int    state2c;                       // +0x2c
   int    mode30;                        // +0x30
   int    pad34;                         // +0x34 (flyerw15)
   int    mode38;                        // +0x38 (flyerw15 GUESS 0.2: tested with mode30 by 0x43a9f0)
   void   sub_43ff3c();                  // 0x43ff3c (GUESS 0.2: mode 1)
   void   sub_43ff4c();                  // 0x43ff4c (GUESS 0.2: drops every reference, mode 2)
   void   setRefB(SimObject *o);         // 0x43ff78 (GUESS 0.2)
   void   setRefC(SimObject *o);         // 0x43ffa8
   void   setRefA(SimObject *o);         // 0x43ffd8
   void   onDeleteNotify(SimObject *o); // 0x440008 (GUESS 0.2: clears the reference to a deleted object)
   void   sub_43fc88(SimObject *o, const Point3F *p);   // 0x43fc88 (GUESS 0.1: 376 B, not written)
};

// One hull axis of the Flyer collision box as 0x43a1a4 builds it (flyerw15 GUESS 0.3 names; evidence: three 28 B records on its stack, filled from the rows of
// the collision transform: the axis, a value +0xc, the key +0x10 (|axis . plane normal|), the half extent +0x14 and the row index +0x18; 0x439c24 sorts three of them by key)
struct W15ShapeInner { float f0, f4; };
struct W15ShapeInst { char pad[0x70]; W15ShapeInner *inner; };   // obj594 viewed as in herc_w14_p.h (+0x70 -> +4 float)
struct FlyerHullAxis
{
   Point3F axis;                         // +0
   float   dotC;                         // +0xc (GUESS 0.2: axis . velocity-ish, the sign decides the flip)
   float   key;                          // +0x10
   float   half;                         // +0x14
   int     row;                          // +0x18
   bool    align(const Point3F *n, RMat3F *m, float t, float d);   // 0x439c6c (GUESS 0.3: turns the box so that axis `row` meets plane normal n; returns whether it was only a re-basis)
};
void flyerSort3(FlyerHullAxis **a, FlyerHullAxis **b, FlyerHullAxis **c);   // 0x439c24 (GUESS 0.3: sorts three pointers by key)

class Flyer : public Vehicle
{
public:
   Resource<SimActionMap> sae;           // +0xb30 ("Herc.sae": retail 0x438ea4 loads it as Tank::loadSoundAnimEvents does)
   int    sndId;                         // +0xb34 (GUESS 0.3: current sound id; evidence 0x4379bc)
   int    sndHandle;                     // +0xb38 (GUESS 0.3: its Sfx handle)
   float  fB3c;                          // +0xb3c (GUESS 0.1: copied to +0xc4c by 0x43ceb4)         // +0xb30 .. (the Tank twin has a Resource<SimActionMap> at +0xb30 and its recorded block at +0xb34; not yet decided here)
   FlyerRecorded rec;                    // +0xb40 (GUESS 0.3; evidence: 0x4427e8 reads six floats here)
   Point3F recB58;                       // +0xb58 (GUESS 0.2: recorded position, 0x43ceb4)
   char   padB64[0xb70 - 0xb64];
   float  recB70, recB74;                // +0xb70, +0xb74 (readRecordedControls reads them last; GUESS 0.3)
   float  sentTimeB78;                   // +0xb78 (vi GUESS 0.3: the step time of the last net update; Tank emptyB68)
   char   padB7c[0xb80 - 0xb7c];
   Int3   sentA, sentB;                  // +0xb80, +0xb8c (last sent curA, curB)
   Int3   sentVel;                       // +0xb98 (last sent curVel)
   char   padBA4[0xbac - 0xba4];
   // vi (161st): the quantised net values packUpdate 0x4409dc sends (GUESS 0.3 names; the Tank twin has them at +0xb94.. : here +0x18 further)
   int    curBac;                        // +0xbac (10 bits)
   Int3   curA, curB;                    // +0xbb0, +0xbbc (16 bits each: the heading euler angles, then 0x1b8..)
   Int3   curVel;                        // +0xbc8 (12 bits each)
   int    curBd4, curBd8;                // +0xbd4, +0xbd8 (5 bits each)
   Timer  watchA;                        // +0xbdc (GUESS 0.3: Tank watchA, a timer whose elapsed time the ghost step compares with 2 s)
   Timer  watchB;                        // +0xbf4 (GUESS 0.3: the 7 s mask-update timer of tick, Tank watchB)
   char   padBC[0xc0c - 0xbf4 - sizeof(Timer)];
   TMat3F poseC0c;                       // +0xc0c (vi GUESS 0.2: a copy of the pose at +0x94 that readPacketControlled takes when its last flag is set; its p (+0xc34) is then read from the stream)
   char   padC40;
   char   flagC41;                       // +0xc41 (set to 1 by readRecordedControls; GUESS 0.2)
   char   padC42[0xc48 - 0xc42];
   float  fC48, fC4c;                    // +0xc48 (now), +0xc4c (GUESS 0.1)
   Point3F lvTgtC50, avTgtC5c;           // +0xc50, +0xc5c (w8 GUESS 0.2: the linear / angular velocity targets 0x43cce8 blends towards)
   char   flagC68;                       // +0xc68 (GUESS 0.2: with flag2fd, tested by 0x43bb64 before it passes the axes to 0x43c410)
   char   padC69[0xc6c - 0xc69];
   float  tgtC6c, tgtC70;                // +0xc6c, +0xc70 (GUESS 0.2: the targets 0x43c148 eases aimVec.x and aimVec.z towards)
   Point2F v74;                          // +0xc74, +0xc78 (GUESS 0.1: cleared by 0x43ceb4)
   float  stepDelta;                     // +0xc7c (time since the last step, set by stepGate 0x4376bc; Herc +0xcb4, Tank +0xc2c)
   float  lastStep;                      // +0xc80
   float  prevStep;                      // +0xc84
   char   inStepC88;                     // +0xc88 (GUESS 0.2: set around stepIfDue by the render query, as Tank inStepC38)
   char   padC89[0xc8c - 0xc89];
   char   flagC8c, flagC8d, flagC8e;      // +0xc8c..+0xc8e (GUESS 0.1: tested by 0x43bd18, which runs the vehicle script once when the first two are set)
   char   padC8f;

   float  spinC90;                       // +0xc90 (GUESS 0.2: its sign picks the direction of the thread of 0x43b204)
   Point3F accelC94;                     // +0xc94 (GUESS 0.2: velocity change per second of the last 0x43bd18 step)
   Point3F vCA0;                         // +0xca0 (GUESS 0.2: the three noise amounts used by 0x43fa3c; 0x43b290 computes them from the pod parts)
   float  thrustCac;                     // +0xcac (GUESS 0.2: compared with a float constant by 0x437a50)
   int    podCountCb0;                   // +0xcb0 (GUESS 0.2: the number of pod parts 0x43b53c found with the flag byte set)
   float  heightCb4;                     // +0xcb4 (GUESS 0.2: height of the body node above the hull, computed once by 0x43b53c)
   RMat3F frameCb8;                      // +0xcb8 (GUESS 0.2: flags +0xcb8, m +0xcbc..0xcdc: the hull frame built from the pod positions by 0x43b53c and inverted)
   float  scaleCe0;                      // +0xce0 (GUESS 0.2: heightCb4, halved unless all four pods are set)
   FlyerTrack notifyCE4;                // +0xce4
   char   padCE8[0xd40 - 0xce4 - sizeof(FlyerTrack)];
   Point3F vD40;                         // +0xd40 (GUESS 0.2: steering/throttle inputs, clamped to -1..1 by 0x43fa3c)
   float  fD4c;                          // +0xd4c (GUESS 0.2: throttle)
   Point3F halfExtent;                   // +0xd50 (GUESS 0.2: half the size of the collision box; .z is the minimum height above the ground)
   bool   flagD5c;                       // +0xd5c (vi GUESS 0.2: tested by packUpdate/writePacketControlled)
   char   padD5d[3];
   Axis  *axisE;                         // +0xd60 (GUESS 0.2: reset by 0x43762c like the Vehicle axes)
   Axis  *axisF;                         // +0xd64
   bool   flagD68;                       // +0xd68 (cleared by setVehicleType; GUESS 0.2)
   char   padD69[0xd6c - 0xd69];
   Resource<TS::Shape> podShapeA;        // +0xd6c (GUESS 0.2: the shape named at def+0x188, loaded by 0x4386e4)
   Resource<TS::Shape> podShapeB;        // +0xd70 (def+0x1a8)
   struct FlyerPartRef *podPart[4];            // +0xd74 (Damage parts found by id table 0x6b9704; 0 when the shape has none; GUESS 0.3)
   FlyerPartRef *partD84;               // +0xd84 (the part 0x32; GUESS 0.2)
   FlyerPartRef *partD88[4];            // +0xd88 (the parts of id table 0x6b9714; GUESS 0.3)
   FlyerPodImage pods[4];                // +0xd98 (0x4c B each)
   TS::ShapeInstance *podInstA[4];       // +0xec8
   TS::ShapeInstance *podInstB[4];       // +0xed8
   TS::ShapeInstance::Thread *podThr[12];   // +0xee8: [0..3] chosen, [4..7] of A, [8..11] of B                   // +0xee8 (the first numPods are cleared; GUESS 0.2)
   Point3F podPos[4];                    // +0xf18 (pod node positions; GUESS 0.3)
   int    unkF48;                        // +0xf48
   TS::ShapeInstance::Thread *thread;   // +0xf4c (GUESS 0.3: a thread created on the shape instance)

   bool   hasNavTarget() const { if (!nav->unkA4) return false; return true; }   // inline helper (GUESS name; shape from 0x440a73)
   bool   isFlag4() const { return flags5d8.test(4); }       // inline helper as Tank's (GUESS name)
   virtual DWORD packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream);   // slot 25, 0x4409dc
   virtual void unpackUpdate(Net::GhostManager *gm, BitStream *stream);   // slot 26, 0x440d30
   virtual void writePacketControlled(BitStream *stream);   // slot 73, 0x44181c
   virtual void readPacketControlled(BitStream *stream);    // slot 74, 0x441d04
   virtual void setVehicleType(int id);                     // slot 64, 0x4421d4
   virtual void onDeleteNotify(SimObject *);                // slot 18, 0x43760c
   void   sub_437a50();                                     // 0x437a50 (GUESS 0.3: keeps the looping sound's phase)
   void   sub_43aba8();                                     // 0x43aba8 (GUESS 0.1; not written)
   void   resetControls();                                  // 0x43762c (GUESS 0.2)
   virtual void initialize();                              // slot 67, 0x437f0c
   virtual bool onAdd();                                    // slot 13, 0x438098
   virtual void onRemove();                                 // slot 14, 0x4381b4
   void   sub_439854(struct FlyerViewRef *v);   // 0x439854 (GUESS 0.2, added by flyer_ub)
   void   sub_43b204();   // 0x43b204 (GUESS 0.2)
   void   sub_43b24c();   // 0x43b24c (GUESS 0.2)
   void   sub_43b290();   // 0x43b290 (GUESS 0.2, w7)
   void   sub_43b53c();   // 0x43b53c (GUESS 0.2, w7)
   void   sub_43bb64();   // 0x43bb64 (GUESS 0.2, w7: the ghost step of a controlled vehicle)
   void   sub_43bc88();   // 0x43bc88 (GUESS 0.2, w7: the ghost step of an uncontrolled one)
   void   sub_43bfec();   // 0x43bfec (GUESS 0.2, w7)
   void   sub_43c148();   // 0x43c148 (GUESS 0.2, w7)
   void   sub_43c410(float a, float b, float c);   // 0x43c410 (GUESS 0.1, w7: three stack floats)
   void   sub_43c7d4(int a, int b, float c);   // 0x43c7d4 (GUESS 0.1, w7)
   virtual void *vfunc63();                                 // slot 63, 0x4391ac (added by flyer_ub)
   virtual int vfunc61();                                   // slot 61, 0x4391a8
   virtual bool vfunc65();                                  // slot 65, 0x4391c8
   bool   onSimMessageEvent(const SimMessageEvent *ev);     // 0x4386cc (processEvent case 0x401)
   void   sub_4379bc(int id);                                // 0x4379bc (GUESS 0.1: stops and releases the vehicle's sounds; called by onRemove with 0)
   void   sub_43c3cc();                                     // 0x43c3cc (GUESS 0.1: the 0x401 message handler)
   bool   sub_46ab2c(const SimMessageEvent *ev);            // 0x46ab2c (a Vehicle member in retail)
   virtual bool processCollision(MovementInfo *info);      // slot 46, 0x4399b4 (flyerw15 GUESS 0.7: SimMovement::processCollision(MovementInfo*), as Herc 0x4a1c24)
   bool   sub_43a1a4(const Point3F *pos, const Point3F *nrm, MovementInfo *info);   // 0x43a1a4 (flyerw15 GUESS 0.3: one pod-hull contact against a surface)
   void   sub_43a9f0(const Point3F *pos, float vn, float dotC);   // 0x43a9f0 (flyerw15 GUESS 0.3: crash damage / message 0x15 after a hit)
   virtual Point3F getEyePosition();                        // slot 72, 0x439330
   virtual void setMode(int newMode);                       // slot 55, 0x43ab60
   float  sub_43b194();                                     // 0x43b194 (GUESS 0.1: a float of the vehicle definition, +0x220)
   float  sub_43b1a4();                                     // 0x43b1a4 (+0x224)
   float  sub_43b1b4();                                     // 0x43b1b4 (+0x228)
   bool   sub_4400a0(const SimEvent *ev);                   // 0x4400a0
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
   void   tick();                        // 0x43777c
   virtual void loadSoundAnimEvents();                      // slot 66, 0x438ea4
   virtual bool processEvent(const SimEvent *ev);           // slot 8, 0x437b6c
   bool   onSimActionEvent(const SimActionEvent *ev);       // 0x438428 (not written)
   bool   sub_43d630(const SimEvent *ev);                   // 0x43d630 (GUESS 0.1: case 0x405; not written)
   virtual bool processQuery(SimQuery *);                   // slot 9, 0x438d0c
   virtual void inspectRead(Inspect *);                     // slot 11, 0x4381cc
   virtual void inspectWrite(Inspect *);                    // slot 12, 0x438348
   bool   onSimRenderQueryImage(SimRenderQueryImage *q);    // 0x4386e4 (processQuery case 0x402)
   bool   sub_438f94(SimQuery *q);                          // 0x438f94 (processQuery case 0x401; Tank onSimObjectTransformQuery twin)
   bool   sub_438dc8(SimCameraQuery *q);                    // 0x438dc8 (processQuery case 0x400; Tank onSimCameraQuery twin)
   void   onPreLoad(SimPreLoadManager *plm);                // slot 19, 0x438fcc (retail name; Vehicle::onPreLoad is declared non-virtual in vehicle_p.h)
   void   sub_438fb0(Point3F *out);                         // 0x438fb0 (GUESS 0.2: copies the position)
   void   sub_4394a8();                  // 0x4394a8 (GUESS 0.1: the eye transform, twin of Tank::sub_431064; not written)
   void   sub_43d068();                  // 0x43d068 (GUESS 0.1, called by tick: ghost, flagC41 set)
   void   sub_43cce8();                  // 0x43cce8 (GUESS 0.1, called by tick: ghost, flagC41 clear)
   void   sub_4404ac();                  // 0x4404ac (GUESS 0.1, called by tick: simple mode, not ghost)
   void   sub_43bd18();                  // 0x43bd18 (GUESS 0.1, called by tick when enabled and playable)
   void   sub_439438();                  // 0x439438 (GUESS 0.1, called by tick before the aim)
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
namespace hs43b0a0 { struct HsAxis { char pad[0x44]; float value; float get(); }; }   // 0x43b0a8 (helperSet_43b0a0.cpp, swapped: CamAxis::get's copy of this file)
void flyerMirror(Point3F *out, unsigned char flags, const Point3F *in);   // 0x43b4f4 (flyer_ub4.cpp, swapped)
#endif
