// Reconstruction (private header of simCameraFly*.cpp, retail 1.000 0x48b5a8-0x48d53c; nothing else includes it). Not a 1999 header. Every member name is a
// GUESS (confidence 0.3); the class name SimCameraFly is verified (retail RTTI 0x41b034), the strings "Camera" and "camera.sae" are retail strings.
// Sources run first (sources.py SimCameraFly / QuatF / m_mul): recon has only the stubs of actionCoordinator.h/playerPacketStream_p.h (pad to 0x490), Tribes and
// the forks have no such class; QuatF/m_mul come from the Tribes Ml headers. The layout follows simCameraOrbit.h (sibling, same helper set and axes).
// Layout evidence (camfly 2026-11-26): retail RTTI SimCameraFly 1168 B (0x490), base SimCollideable (ends at 0xec as in the orbit file). Constructor 0x48b694:
//   0x0ec bool active   (mount event 0x414 sets, unmount 0x415 clears)      0x0ed bool boost  (action 0x7a135 flips it: speed limits 100 / 1000)
//   0x0f0 float lastTime (manager +0x80)                                     0x0f4 Point3F inLin, 0x100 Point3F inAng (the axis outputs 0x48c330 writes)
//   0x10c FlyLinear lin (0x2c B: position (0,0,500) after the ctor, velocity at +0x20)    0x138 FlyAngular ang (0x2c B: a QuatF, velocity at +0x20)
//   0x164 Resource<SimActionMap> sae  ("camera.sae")  0x168 SimCollisionSphereImage image (0x54 B; radius 0.5 at +0x50)
//   0x1bc PlayerPacketStreamClient *pm (object 0x27c)   0x1c0, 0x238, 0x2b0, 0x328, 0x3a0, 0x418 six CamAxis of 0x78 B (the 2nd..6th are copies of the 1st)
// Static data: 0x6c6f48 = 100.0f and 0x6c6f4c = 1000.0f (initialised data, read by the ctor and by the 0x7a135 action).
#ifndef _SIMCAMERAFLY_P_H_
#define _SIMCAMERAFLY_P_H_
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraOrbit.h"
#include <m_quat.h>
#include <m_mul.h>

// the point-mass part of the flying camera (0x2c B; ctor 0x48cea4, setter 0x48cee0, integrator 0x48cf60; names GUESSES 0.3). The ctor takes two pointers it does not use.
struct FlyLinear
{
   Point3F pos;       // +0
   float   c0c;       // +0x0c
   float   c10;       // +0x10
   float   c14;       // +0x14 (= c10 / c0c^2, set by set())
   float   c18;       // +0x18
   float   c1c;       // +0x1c
   Point3F vel;       // +0x20
   FlyLinear(Point3F &a, Point3F &b);                           // 0x48cea4
   void set(float a, float b, float c);                         // 0x48cee0 (fastcall pushes left to right: a = +0xc, b = +0x10, c = +0x18)
   void step(const Point3F *target, const QuatF *q, float dt);  // 0x48cf08 (rotates the target by q, then integrates)
   void step(const Point3F *target, const RMat3F *m, float dt); // 0x48cf30 (same with a matrix)
   void step(const Point3F *target, float dt);                  // 0x48cf60
};

// the orientation part (0x2c B; ctor 0x48d1c0, setter 0x48d210, integrator 0x48d238)
struct FlyAngular
{
   QuatF   q;         // +0
   float   c10;       // +0x10
   float   c14;       // +0x14
   float   c18;       // +0x18 (= c14 / c10^2)
   float   c1c;       // +0x1c
   Point3F vel;       // +0x20
   FlyAngular();                                       // 0x48d1c0
   void set(float a, float b, float c);                // 0x48d210
   void step(const Point3F *target, float dt);         // 0x48d238
};

extern float flySpeed;        // 0x6c6f48 = 100.0f (GUESS name 0.2)
extern float flySpeedBoost;   // 0x6c6f4c = 1000.0f (GUESS name 0.2)

class SimCameraFly : public SimCollideable
{
public:
   typedef SimCollideable Parent;
   bool   active;               // +0xec
   bool   boost;                // +0xed
   float  lastTime;             // +0xf0
   Point3F inLin;              // +0xf4
   Point3F inAng;              // +0x100
   FlyLinear  lin;             // +0x10c
   FlyAngular ang;             // +0x138
   Resource<SimActionMap> sae; // +0x164
   SimCollisionSphereImage image;   // +0x168
   PlayerPacketStreamClient *pm;    // +0x1bc
   CamAxis ax0, ax1, ax2, ax3, ax4, ax5;   // +0x1c0 .. (six separate constructor calls in retail)

   SimManager *getMgr() { return manager; }
   SimCameraFly();                                   // 0x48b694
   ~SimCameraFly();                                  // slot 7, 0x48be4c
   bool processEvent(const SimEvent *event);         // slot 8, 0x48bea4
   bool onAdd();                                     // slot 13, 0x48c000
   bool processQuery(SimQuery *query);               // slot 9, 0x48c070
   bool onSimCameraQuery(SimCameraQuery *query);     // 0x48c0dc (GUESS name)
   bool onSimObjectTransformQuery(SimObjectTransformQuery *query);   // 0x48c300 (GUESS name)
   void updateAxes();                                // 0x48c330 (GUESS name 0.3: the six axis values times their scale)
   void update(float dt);                            // 0x48c3bc (GUESS name 0.3: integrates and collides)
   void loadSae();                                   // 0x48cda8 (GUESS name 0.3)
   void attach(SimObject *target);                   // 0x48cb94 (GUESS name 0.3: takes the target's position and orientation)
   bool onSimActionEvent(const SimActionEvent *event);   // 0x48cbf8 (GUESS name 0.3)
};
void clampNear(float *v, float center, float range);   // 0x48c948 (GUESS name 0.3; fastcall pushes left to right)
extern void sub_48c98c(SimObject *cam, StreamIO *s);   // 0x48c98c (as playerPacketStream_p.h)
extern void sub_48ca0c(SimObject *cam, StreamIO *s);   // 0x48ca0c
typedef char SimCameraFly_size_check[sizeof(SimCameraFly) == 0x490 ? 1 : -1];   // retail RTTI 1168 B (W-049: was in cameraStandins_p.h / new)
#endif
