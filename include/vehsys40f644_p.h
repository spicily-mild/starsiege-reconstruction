// Reconstruction (private header; not a 1999 header; run vehsys40f644, 2026-11-29). Layouts of the two Vehicle subsystem objects whose code
// is retail 0x40f734-0x40fd30: the object at Vehicle +0x3ac (vehicle_p.h C3ac, declared as pad[0x38]; the cloak: Vehicle::setCloaked 0x468690 is
// its callee, component type 0x40; its record is the CloakDefinition of mountable_p.h, new 0xc8 in 0x40fa04) and the object at Vehicle +0x374
// (vehicle_p.h C374, declared pad[0x14] although 0x40fb04 writes +0x14 = Vehicle::unk388 and the constructor +0x2c: it is 0x38 B, the next
// object starts at +0x3ac; the engine: it takes the VehicleDef's +0x70/+0x74/+0x7c scaled by the record, EngineDefinition, new 0xc0 in 0x40fc84).
// The overlays CloakMem / EngineMem have the same bytes at their real offsets until the headers owner moves them into C3ac / C374 (request in
// recon/notes/reports/vehsys40f644_2026-11-29.md). Every field name is a GUESS (0.1-0.3). sources.py (CloakDefinition, EngineDefinition):
// only the 1.004 RTTI names (tables/class_diff_retail_1004.csv) and the definition ctors; no Tribes, fork or debug-build class.
#ifndef _VEHSYS40F644_P_H_
#define _VEHSYS40F644_P_H_
#include "vehicle_p.h"

struct CloakRec                                            // CloakDefinition (GUESS 0.3, name 1.004 RTTI): 0xc8 B, new 0xc8 in 0x40fa04
{
   int   id;                                               // +0
   char  pad04[0x24 - 4];
   bool  flag24;                                           // +0x24 (cleared by the creator)
   char  pad25[0xb0 - 0x25];
   bool  flagb0;                                           // +0xb0 (set by the creator)
   char  padb1[3];
   float f0b4;                                             // +0xb4 (0x40f84c: the mass above which the range grows)
   float f0b8;                                             // +0xb8
   float f0bc;                                             // +0xbc (setData: 100 / it, or 1e8, into +0x28)
   float f0c0;                                             // +0xc0 (tick: the limit the power ratio is tested against)
   float f0c4;                                             // +0xc4 (setData: 100 / it, or 1e8, into +0x2c)
   CloakRec() { flag24 = false; flagb0 = true; }
};
struct CloakDef { char pad[0x18]; float f18; float f1c; };  // the `extra` of initComponentState (a pointer; int in vehicle_p.h)
struct CloakMem                                            // 0x38 B at Vehicle +0x3ac (C3ac)
{
   CloakRec *rec;                                          // +0
   bool  armed;                                            // +4 (0x40f734 sets it when 0.5 s passed since the last stop)
   char  pad5[3];
   float lastStop;                                         // +8 (the time given to 0x40f8d4)
   float key;                                              // +0xc (the key of the registry add/remove)
   bool  flag;                                             // +0x10 (the flag the registry add sets)
   char  pad11[3];
   bool  b14;                                              // +0x14 (0x40f910 sets it)
   char  pad15[3];
   float mass;                                             // +0x18 (0x40f910; 0x40f84c compares it with rec->f0b4)
   VehicleDef *vdef;                                       // +0x1c (0x40f910)
   CloakDef *def;                                          // +0x20 (setData)
   float scale;                                            // +0x24 (setData: 1 / def->f18)
   float f28;                                              // +0x28 (setData: 1 / rec->f0bc or 1e8)
   float f2c;                                              // +0x2c (setData: 1 / rec->f0c4 or 1e8)
   bool  b30;                                              // +0x30
   bool  locked;                                           // +0x31 (0x40f8d4 does nothing while set)
   char  pad32[2];
   float f34;                                              // +0x34
   CloakMem();                                             // 0x40f8f0 (GUESS 0.1)
   void  tick(Vehicle *v, float now);                      // 0x40f764 (GUESS 0.2: while cloaked, the power ratio decides when the vehicle is shown again)
};
CloakRec *findCloakRec(int id);                            // 0x40fa04 (GUESS 0.2: lookup, else create and append)

struct ScopeObj;   // the twin recon/twins/int/code/ScopeOwner_40f84c.cpp (0x40f84c, swapped) declares these two classes itself (stand-ins, GUESS 0.3);
class ScopeOwner { public: ScopeObj *sky; char _pad[0x18 - 4]; float visibleDist; float getScope(ScopeObj **ref); };   // `this` is the cloak object, +0x18 = mass

struct EngineRec                                           // EngineDefinition (GUESS 0.3): 0xc0 B, new 0xc0 in 0x40fc84
{
   int   id;                                               // +0
   char  pad04[0x24 - 4];
   bool  flag24;
   char  pad25[0xb0 - 0x25];
   bool  flagb0;
   char  padb1[3];
   float f0b4;                                             // +0xb4 (0x40fb04: times the vehicle's +0x7c)
   float f0b8;                                             // +0xb8 (times +0x70 / +0x74, and the last value)
   float f0bc;                                             // +0xbc
   EngineRec() { flag24 = false; flagb0 = true; }
};
struct EngineDef { char pad[0x18]; float f18; };
struct EngineVdef { char pad[0x70]; float f70, f74, f78, f7c; };   // VehicleDef +0x70 / +0x74 / +0x7c (vehicle_p.h has only turn7c at +0x7c; the rest is pad6c)           // the `extra` of initComponentState
struct EngineMem                                           // 0x38 B at Vehicle +0x374 (C374)
{
   EngineRec *rec;                                         // +0
   float v4, v8, vc, v10, v14;                             // +4..+0x14 (v14 is Vehicle::unk388, recomputed by 0x40fb04)
   bool  haveVdef;                                         // +0x18
   char  pad19[3];
   float mass;                                             // +0x1c
   EngineVdef *vdef;                                       // +0x20 (a VehicleDef; 0x40fae8 stores it)
   EngineDef *def;                                         // +0x24 (setData)
   float scale;                                            // +0x28 (setData: 1 / def->f18)
   bool  b2c;                                              // +0x2c
   char  pad2d[3];
   char  pad30[8];
   EngineMem();                                            // 0x40fac8
   void  recompute();                                      // 0x40fb04
};
EngineRec *findEngineRec(int id);                          // 0x40fc84

#endif
