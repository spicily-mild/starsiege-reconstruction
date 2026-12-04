// Reconstruction (private header of vehicle_m4*.cpp = the part of the Vehicle file A between 0x46ab2c and 0x46d6c4; nothing else includes it). Everything here is a GUESS
// (0.1-0.3) read off the retail 1.000 code at the offsets named (matcher veh9, 2026-11-21). Extends vehicle_m3.h without moving a member.
#ifndef _VEHICLE_M4_H_
#define _VEHICLE_M4_H_
#include "vehicle_m3.h"
// an event that names an object at +0x20 (0x46b474 reads the object's id; GUESS 0.2)
struct ObjEvent : public SimEvent { Obj604 *obj; };       // +0x20
// an event carrying one flag byte at +0x20 (0x46b4c0; GUESS 0.2)
struct FlagEvent : public SimEvent { bool flag; };        // +0x20
// the reply of processQuery case 0x494 (0x46cd0c; veh9 GUESS 0.2): what the vehicle is made of
struct Query494 { int type; unsigned bits; char team; char pad9[3]; int ctlType; int nameTag; int pad14; ESShapeInstance *shape; int mode; };
// the reply of processQuery case 0x495 (0x46cd58; veh9 GUESS 0.2): the transform and three vectors of the movement state
struct Query495 { int type; TMat3F tm; Point3F v38; Point3F v44; Point3F v50; };
// the reply of processQuery case 0x401 (0x46c930; veh9 GUESS 0.2): a transform and the offset of the shape's centre
struct Query401 { int type; TMat3F tm; Point3F off; };
// the reply of processQuery case 0x403 (SimLightQuery; 0x46c7dc): a count, the ambient colour and one light (the object at Vehicle +0x218)
// was: struct Query403 { int type; int count; Point3F ambient; TeamMarker *light0; } (stand-in; replaced 2026-11-27 by the Tribes SimLightQuery, simLightGrp.h)
// the reply of processQuery case 0x493 (0x46caf0; veh9 GUESS 0.2): type bits, team, two floats and a set of status flags
struct Query493 { int type; unsigned bits; char team; char pad9[3]; float f0c; float f10; float f14; BitSet32 flags; };
// the client object the vehicle's controller id names (0x46d208 reads its ghost manager at +0x9e0; GUESS 0.2)
struct ClientObj { char pad[0x9e0]; Net::GhostManager *gm; };
// an event that tells a vehicle that another one came into (add set) or left its contact list (0x46b4cc; veh9 GUESS 0.2)
struct ContactEvent : public SimEvent { char add; char pad21[3]; Vehicle *other; };   // +0x20, +0x24
// a trigger-like event (0x46c4d0; veh9 GUESS 0.2): a kind and a value
struct TriggerEvent : public SimEvent { int kind; float value; };   // +0x20, +0x24
WeaponData *findWeaponData(int id);        // 0x49839c (the weapon data of a weapon id; the name weaponArray_p4.cpp defines, swapped; was sub_49839c (stand-in), 2026-12-04)
#endif
