// Reconstruction (private header of vehicle_m1*.cpp = the part of the Vehicle file A between 0x4728fc and 0x475220; nothing else includes it). Everything here is a
// GUESS (0.2-0.3) read off the retail 1.000 code at the offsets named; real names only where retail RTTI gives them (ChatEvent, ESDestroyEvent, ESRegenEvent).
#ifndef _VEHICLE_M_H_
#define _VEHICLE_M_H_
#include "vehicle_p.h"
#include <simdebris.h>
#include "simDamageEv.h"
// ChatEvent / ChatScheduler / ChannelEvent: the real classes (layouts from their constructors) are in chatScheduler_p.h (2026-11-26).
// was: stand-in views here (ChatEvent senderId/senderId2/team/msg/name/extra, ChannelEvent senderId/kind/flag28/flag29; tables/placeholder_names.csv)
#include "chatScheduler_p.h"
void chat46704cSendB(SimManager *m, int client, int tag, const char *text, int msg);   // 0x46704c (sends a message id with a text to a client; the name chatHelpers_467010.cpp defines, swapped; was sub_46704c (stand-in), 2026-12-04)
#include "esPartEvents_p.h"   // ESRegenEvent, ESDestroyEvent (moved there 2026-11-27 for vehicleRenderImage_p3)
struct Obj9c8Target { char pad[0xc0]; float f0c0; };   // what Obj9c8::ref points to (veh6 GUESS 0.2: a float at +0xc0, the damage of the destruction blast)
extern int ssDamageTable;                                                              // 0x6b9cc0 (as staticShape_p.h)
void ssRadiusDamage(const Point3F *pos, const Point3F &dir, int table, float r2, float r1, SimDamageEvent *ev, int src, SimManager *m);   // 0x44bec8 (as staticShape_p.h)
// was: struct ShakeObj { char pad00[0x50]; int mode50; Point3F v54; float f60; float f64; } and ShakeObj *sub_45920c(SimManager *m): 0x45920c is
// ActionCoordinator::find and the four members its FadeState (mode, color, start, duration; actionCoordinator.h). W-052, 2026-11-29.
void sub_40741c(SimManager *m, int controlType, int tgt);   // 0x40741c (veh6 GUESS 0.1)
// typed views of the status references inside the embedded objects at Vehicle +0x9c8 (+0x20) and +0x374 (+0x24): retail calls an inline member on the sub-object (veh6 GUESS 0.2)
struct SysStatus20 { char pad00[0x20]; Sub04 *rec; bool ok() { bool r; if (rec != 0 && rec->f20 == 0) r = false; else r = true; return r; } };
struct SysStatus24 { char pad00[0x24]; Sub04 *rec; bool ok() { bool r; if (rec != 0 && rec->f20 == 0) r = false; else r = true; return r; } };
#include <SimPartDebris.h>
// was the stand-in struct Obj275 (sub_45990c, sub_459560; W-032): the object 0x275 is ActionCoordinator (actionCoordinator.h), 0x459560 its onGameStart
extern SimDebrisPartInfo vehPartInfoA[];   // 0x6c5b20 (veh6: a table of 0x18-byte SimDebrisPartInfo entries in the data of the Vehicle file A; entry 0: id 0x5dfec, mass 150, radius 5, p 0.1)
extern float debrisDetail;                 // 0x716464 (veh6 GUESS 0.2: a global float 1.0 that scales the probabilities)
// the 0x7c-byte SimNetObject at 0x458824 (retail vtable 0x6baa60) that follows a piece of debris: +0x68 the debris, +0x6c a position, +0x78 a mode (2); GUESS 0.2
class DebrisTracker : public SimNetObject
{
public:
   char data[0x7c - 0x68];
   DebrisTracker(SimObject *debris, const Point3F *pos);   // 0x458824
};
char sub_482b68(float *out, TMat3F *xf, ESShapeInstance *shape, SimObject *root);   // 0x482b68 (veh6 GUESS 0.2: the lighting coefficient of a piece of debris from the vehicle's shape)
#endif
