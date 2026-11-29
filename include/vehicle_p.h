// Reconstruction (private header of vehicle_p3*.cpp = the net/persist file of the Vehicle sources, a copy of the Vehicle part of tank_p.h with the members
// of the net/persist functions added at their retail offsets; nothing else includes it).
// (older text of tank_p.h:) Not a 1999 header: where the 1999 source declared Tank is
// unknown. Every name is a GUESS (confidence 0.2-0.4 unless a string or a script names it). Layout evidence: retail RTTI Tank 3,312 B
// (0xcf0; type descriptor 0x430b4c, base Vehicle 2,864 B = 0xb30, vtable 0x6b911c, 77 slots) and the offsets the retail 1.000
// functions 0x42dafc-0x430918 use (decompilation data/ghidra_export_retail). Tank's own members start at 0xb30. The Vehicle members
// below are the ones these functions touch, taken over from herc_p.h (the Herc file is the twin: the same Vehicle base, the same
// stepGate/tick/onAdd shapes); the rest is padding at its real offsets. Vehicle virtuals from slot 55 are stubs named by slot number.
#ifndef _VEHICLE_P_H_
#define _VEHICLE_P_H_
#include "simBase.h"
#include "simMovement.h"
#include "simGame.h"
#include "tVector.h"
#include "inspect.h"
#include "simEv.h"
#include "ts_shapeinst.h"
#include "simAction.h"
#include "simResource.h"
#include <resManager.h>
#include "simRenderGrp.h"
#include "simCollision.h"
#include <m_mat3.h>
#include <timer.h>
#include "sensor.h"
#include "shieldEffectList_p.h"
#include "mountable_p.h"         // the component definitions and ArmorState (C44), shared with esDamage.h (2026-11-29)
class BayesNetInstance;   // (BayesNet.h is included by vehicle_p2.cpp only: it emits the ".bay" literal, which file C does not have)

// A count and up to 12 weapon ids (13 bytes), as in Weapon.h
struct WeaponList
{
   unsigned char count;
   unsigned char ids[12];
};
struct Weapon;
struct WeaponGroup { char pad[0x10]; int mode; /* +0x10 (veh8; Weapon.h) */ bool isMember(int i); void setMember(int i, bool b); int countMembers(); void clear(); void setCurrent(int i); int getCurrent(); };   // + veh5: 0x496dc4, 0x496dec, 0x496dfc, 0x496e14 (Weapon.h)   // 0x496db0, 0x496d88 (Weapon.h)
class SimVolume;
struct SimDamageEvent;
class SimPreLoadManager;
// veh3 (GUESS 0.3: the AI pilot record that Vehicle +0x9c4 points to; +0x9bc is its id): found by id in the global list 0x74c0ac or, for ids 1..15, in the table 0x74c16c.
// +0x34 names a volume file that is opened once (the SimVolume is kept at +0x38); +0x104..+0x114 scale the AI reaction timers, +0xf4 is handed to the weapons.
struct Obj9c4 { char pad[0xc]; int id; char flag10; char pad11[0x20 - 0x11]; char *name; char pad24[0x34 - 0x24]; char *volName; SimVolume *vol; char pad3c[0xf4 - 0x3c]; float f0f4;
                char padf8[0x104 - 0xf8]; float f104, f108, f10c, f110, f114; };   // veh2: +0x10c is read by the fire spreading
struct PilotRef { int a; Obj9c4 *pilot; };                  // element of the global Vector at 0x74c0ac (8 B)
// was PilotTable / pilotTable (stand-ins, 2026-11-27): the object at 0x74c16c is gSaveGame (class SaveGame, recon/include/SaveGame.h) and find
// 0x556cdc is SaveGame::findPilot (returns Pilot *; Obj9c4 is the vehicle's view of that Pilot record; savegame report 2026-11-27).
extern Vector<PilotRef> pilotList;                          // 0x74c0ac (count), array at +0xc
// the generator at 0x71f464 (getInt = 0x645938, as vehicleOrders.h) and its inline float form
#include "randomGen_p.h"            // RandomGen (one declaration since 2026-11-28, W-042)
extern Random globalRandom;
// (the reaction timers at Vehicle +0x878.. are Tribes DeltaTimers (timer.h; set 0x55dd84, reset 0x55dda4, update 0x55ddb0, operator bool = the trip bits): veh3 found them)
// Order type masks (copied from vehicleOrders.h; GUESS names)
enum VehicleOrderType
{
   ORD_Clear = 0x1, ORD_Attack = 0x2, ORD_Guard = 0x4, ORD_Formation = 0x8, ORD_Speed = 0x10, ORD_Retreat = 0x20, ORD_Rotation = 0x40,
   ORD_ZigZag = 0x200, ORD_Acknowledge = 0x400, ORD_MakeLeader = 0x4000000, ORD_HoldFire = 0x8000000, ORD_HoldPosition = 0x10000000,
   ORD_Cloak = 0x20000000, ORD_UseActiveRadar = 0x40000000, ORD_ShutDown = 0x80000000
};
extern double unk6b4810;                  // 0x6b4810 (veh3 GUESS 0.1: a double the AI tick compares with 0)
extern bool missionStarted;               // 0x6b764c (as tank_p.h)
extern bool unk6b76ba;                    // 0x6b76ba (veh4 GUESS 0.1: a global flag that selects the net flags)
extern bool unk6c5b04;                    // 0x6c5b04 (as tank_p.h)
extern bool unk6c5b12;                    // 0x6c5b12 (veh3 GUESS 0.1: voice sounds enabled)
int  sub_4194c4(char team);               // 0x4194c4 (veh3 GUESS 0.2: 1, 2, 4, 8 -> 0, 1, 2, 3; else -1)
extern char hostileMask[];                // 0x71e074 (veh3 GUESS 0.2: per team index the teams that are hostile to it)
void sub_42d8b8();                        // 0x42d8b8 (veh10 GUESS 0.1: called by onRemove for the local player's vehicle when the global 0x74d85c is set)
// STAND-IN, kept for unswapped drafts only: the object is gSaveGame.flag16f0 (0x74c16c+0x16f0), SaveGame.h; swapped files use that (2026-11-27, job B).
extern bool hudExtra;                     // 0x74d85c (veh5; as staticShape_p.h / tank_p1.cpp)
extern int visibleDistance;               // 0x6c5b18 (veh8 GUESS 0.2: an int that divides the distance in getUpdatePriority)
extern bool unk6c5b1c;                    // 0x6c5b1c (veh8 GUESS 0.1: set once sub_46ff84 has sent the 2-weapon group command)
struct ShieldRec { char pad[0x18]; float f18; float f1c; };   // veh5 GUESS 0.2: what Vehicle +0xb08 points to (maximum and current value)
struct ObjHazard { char pad[0x1fc]; unsigned char flags1fc; char pad1fd[0x20c - 0x1fd]; float f20c; bool notBit2() { return !(flags1fc & 2); } };   // veh5 GUESS 0.2: what an object with type bit 0x1000 is read as (+0x1fc bit 2, a float at +0x20c)
#include "reporter_p.h"              // Reporter reporter 0x74c13c (one declaration since 2026-11-28)
struct PlayerMgrObj { char pad[0x468]; void sub_420a18(int killerId, int victimId); };   // 0x420a18 (veh5: the manager's object 0x273 is the PlayerManager, onPlayerKilled in PlayerManager.h)
// the event 0x44b of the collision handlers (retail RTTI VehicleCollisionEvent; veh5: the layout is read off 0x475220 (which builds it) and 0x475b18 (which applies it); names GUESS 0.2)
struct VehicleCollisionEvent : public SimEvent
{
   int     objectId;             // +0x20 (the id of the vehicle that was hit: passed to the radius damage)
   Point3F dir24;                // +0x24 (the unit vector between the two vehicles, scaled)
   Point3F dir30;                // +0x30 (the unit vector from the hit point to the other vehicle's velocity side)
   float   speed3c;              // +0x3c (the closing speed)
   float   zoff40;               // +0x40
   float   scale44;              // +0x44
   float   mass48;               // +0x48 (the other vehicle's mass)
   float   factor4c;             // +0x4c (the product of the two "bit 0x800000" factors)
   int     kind;                 // +0x50 (0: both vehicles hostile?, 1/2: ...)
   char    flag54;               // +0x54 (set when the collision may damage)
   VehicleCollisionEvent() { type = 0x44b; kind = 0; flag54 = 1; }
};
class Vehicle;
void __cdecl executeVehicleScript(Vehicle *v, int argc, const char *name, const char *a, const char *b);
const char *__cdecl executeVehicleScript(Vehicle *v, int argc, char **name, ...);   // 0x47868c (veh4: the real form: the name is the address of a script-name slot, then argc-1 string arguments; defined in vehicle_p1.cpp)   // 0x47868c (cdecl; vehicleEvent__executeScript, GUESS signature; as vehicleOrders.h)
void sub_4bd0d0(SimObject *o, Point3F *out);   // 0x4bd0d0 (GUESS 0.2: the position of an object)
// the weapon stubs: the same names and offsets as Weapon.h (veh2: the file before the net file reads them; Weapon.h cannot be included here, it declares its own Vehicle)
class WeaponData
{
public:
   char  pad00[0xa8];
   int   effectId;                       // +0xa8 (veh4 GUESS 0.3: the id of the weapon's effect record; Weapon.h and the weaponAmmo/weaponEnergy
                                         //  script column say projectileId, DatPlugin cases 0x3d/0x3e, 2026-11-26)
   char  loadName[0x20];                // +0xac (veh6: Weapon.h; the shape name of the weapon, used for its debris)
   char  pad_cc[0xd4 - 0xcc];
   char  useAmmo;                        // +0xd4 (Weapon.h; char, was bool: retail reads it with movsx, weaparr 2026-11-26)
   bool  hasCooldown;                    // +0xd5
   char  padD6[0xd9 - 0xd6];
   char  shapeName1[0x20];               // +0xd9 (veh4 GUESS 0.3: shape names that Vehicle::onPreLoad preloads)
   char  shapeName2[0x20];               // +0xf9
   char  pad119[0x12c - 0x119];
   float cooldownTime;                   // +0x12c
   char  pad130[0x140 - 0x130];
   float mass140;                        // +0x140 (veh4 GUESS 0.3: the weapon's mass, summed by Vehicle::weaponMass; NOTE weaponEnergy writes
                                         //  its Charge_rate column here (Weapon.h chargeRate), DatPlugin case 0x3e, 2026-11-26: the name is doubtful)
   bool  cooldownDone(float elapsed) { if (!hasCooldown) return false; return cooldownTime <= elapsed; }   // Weapon.h
};
class ProjectileData { public: char pad00[0x6c]; float range; };   // +0x6c (Weapon.h)
class Weapon : public SimObject
{
public:
   int   typeId;                         // +0x4c
   char  pad50[0x54 - 0x50];
   WeaponData *data;                     // +0x54
   char  pad58[0x64 - 0x58];
   bool  noShape;                        // +0x64 (veh6: Weapon.h; no shape name: server or shapeless weapon)
   char  pad65[0x80 - 0x65];
   float nextFireTime;                   // +0x80
   float cooldownTime;                   // +0x84
   char  pad88[0x194 - 0x88];
   ProjectileData *projData;             // +0x194
   char  pad198[0x1a0 - 0x198];
   int   ammo;                           // +0x1a0
   int   ammoMax;                        // +0x1a4 (veh9 GUESS 0.3: the capacity of the ammunition; the trigger event adds a fraction of it)
   int   ammo1a8;                        // +0x1a8 (veh4 GUESS 0.2: cleared together with the ammunition)
   char  pad1ac[0x260 - 0x1ac];          // (veh9: the real class is 0x260 bytes, see Weapon.h; 0x46c4d0 allocates it)
   Weapon(int id);                       // 0x498188 (Weapon.h)
   bool  usesCooldown() { return data->hasCooldown; }   // Weapon.h
   bool  cooldownReady()                 // Weapon.h has data->cooldownDone(time - cooldownTime); retail 0x47c6f4 shows the test first, the elapsed time after it
   {
      return data->hasCooldown ? (data->cooldownTime <= manager->getCurrentTime() - cooldownTime) : false;
   }
   void  stampCooldown() { cooldownTime = manager->getCurrentTime(); }                                // Weapon.h
   float getReloadTime();                // 0x499ff4 (Weapon.h)
   TMat3F *getMountTransform();          // 0x49a000 (veh6; Weapon.h)
   bool  sub_499204(Vehicle *v, struct Obj604 *target, Point3F *out, int zero, int part);   // 0x499204 (veh3 GUESS 0.2: finds an aim point on the target for the mount)
   void  setNextFireTime(float t) { nextFireTime = t; }   // GUESS name (an inline in retail: the value goes through a stack temporary)
};
struct WeaponMount { char pad00[0x20]; int nodeIdx; /* +0x20 (veh7 GUESS 0.2: the index of the shape node the weapon sits on, -1: none) */ char pad24[0xc8 - 0x24]; Weapon *weapon; char padcc[0x138 - 0xcc]; };   // 0x138-byte element of WeaponArray::mounts (Weapon.h, GUESS names)
class WeaponArray : public SimSet
{
public:
   Vector<WeaponMount> mounts;           // +0x60 (count at +0x60, array at +0x6c)
   char   pad70[0xe0 - 0x70];
   int    curGroup;                      // +0xe0 (veh5: Weapon.h names it; the recorded-controls functions use it)
   unsigned char firedMask;              // +0xe4
   char   pade5[0xfc - 0xe5];
   char   hasList;                       // +0xfc (veh4 GUESS 0.3: a weapon id list is set)
   WeaponList list;                      // +0xfd (veh4: count and up to 12 weapon ids, as WeaponArray::setSelection takes)
   char   pad10a[0x10c - 0x10a];
   WeaponArray();                        // 0x496204
   void   setSelection(WeaponList *src); // 0x496284
   int    getCount();                    // 0x495b28 (Weapon.h)
   void   applyList(WeaponList *list);   // 0x495794 (Weapon.h; veh10)
   float  getTotalMass();                // 0x495c58 (Weapon.h; veh10)
   float  getTotalCombatValue();                // 0x495cf0 (Weapon.h; veh10)
   int    getMaxTechLevel();                  // 0x495d88 (Weapon.h; veh10)
   void   aimAll(float *angles, TMat3F *base, char force);   // 0x496128 (Weapon.h)
   void   sub_4964f4(void *list);        // 0x4964f4 (tank3 GUESS 0.2: sets up the weapons from the definition's list at +0x128)
   WeaponGroup *getGroup(int i);         // 0x4965e8 (Weapon.h)
   void   writeIds(BitStream *s);        // 0x495f30
   void   writeFiredMask(BitStream *s);  // 0x496ef8 (veh5; Weapon_p15.cpp)
   void   readFiredMask(BitStream *s);   // 0x496f2c (veh5; Weapon_p15.cpp)
   void   updateEffects(float arg);   // 0x497230 (Weapon.h has (int, int, float): the retail callers load no edx/ecx, so this stub declares the float only)
   void   writeAmmo(BitStream *s);       // 0x495b2c
   void   readIds(BitStream *s);         // 0x495f6c
   void   readAmmo(BitStream *s);        // 0x495bac
   void   readSelection(StreamIO *s);    // 0x495e48
   void   writeSelection(StreamIO *s);   // 0x495e94
   void   removeAt(int i);               // 0x49720c (veh6; Weapon_p16.cpp)
   Weapon *getCurrentWeapon();           // 0x4965f8
   void   resetCooldowns();              // 0x496c94 (veh8; Weapon.h)
   bool   anyCooldownReady();            // 0x496ce4 (veh8; Weapon.h)
   void   command(int id, float arg);    // 0x496f88 (veh8; Weapon.h has (int, int, float): the retail caller loads no ecx, so this stub declares the two arguments)
   void   nextInGroup();                 // 0x496774
   void   selectInitial();               // 0x4967e0
   Weapon *getWeapon(int i) { if (i < mounts.size()) return mounts[i].weapon; return 0; }   // inline (Weapon.h)
   bool   setWeaponAt(int i, Weapon *w, Weapon **old);   // 0x496000 (Weapon.h; veh9)
   char   sub_4973fc(int mult);          // 0x4973fc (veh4 GUESS 0.2: the ammunition capacity multiplier; true when it changed)
   bool   fire(int i, Vehicle *v, void *p, struct Obj604 *c, int b);   // 0x495354 (Weapon.h; the arguments are GUESSES)
};
// (was the stand-in class EffectManager, the simulation object 0x15: it is Sfx::Manager of soundFX.h; 2026-11-26, 74th session the
// drafts use soundFX.h: isPlaying -> selectHandle 0x5aedac, create -> playAt 0x5aefe8, sub_5af408/start -> play 0x5af408/0x5af5d0)


// The object at Vehicle +0x594 is an ESShapeInstance (esShapeInstance.h, the one definition; the stand-in member names of this header
// are mapped to it there).
#include "esShapeInstance.h"
// a node transform of the shape instance: the same 13 dwords as a TMat3F, but retail copies it with one `rep movsd`, so it is a plain struct
struct NodeXform { int flags; float m[9]; float p[3]; };
// was struct Shape (stand-in: radius +4, center +8, findNode/findDetail; vehicle_p.h also count0c0 +0xc0) = TS::Shape (fRadius, fCenter,
// fDetails.size(); W-008, 2026-11-24, layout from Dynamix's June 1999 dmts3.pdb). was struct ShapeHdr { pad[0x14]; ShapeDef *def; } = the
// ResourceObject (+0x14 resource) and struct ShapeDef { pad[0xc0]; int count; } = TS::Shape (+0xc0 fDetails.element_count).
// was struct ShapeNode (stand-in: mat +0, parentMat +4, flag9 +9, next +0x10, child +0x14) = TS::ShapeInstance::NodeInstance
// (fpTransform, fpParentTransform, fActive, fpNext, fpChild; ts_shapeInst.h, same offsets; W-014, 2026-11-25).

// A control axis (the objects at Vehicle +0x5b0..+0x5bc); functions 0x483d68, 0x483fa4, 0x4843b0, 0x4843e0, 0x484428. GUESS (0.2).
struct Axis
{
   char   pad[0x44];
   float  value;                         // +0x44
   float  scale;                         // +0x48 (GUESS 0.2: the gain the controls multiply the value with)
   void   clear();                       // 0x430bd0 (GUESS 0.3: value = 0)
   void   sub_4843b0();                  // 0x4843b0 (vehicle-p3 GUESS 0.2)
   float  get();                         // 0x430bd8 (GUESS 0.3: updates from the device (0x484010), returns value)
   float  sub_466f3c();                  // 0x466f3c (veh5 GUESS 0.2: the value of the axis as the packet writer reads it)
};
struct IntRef
{
   int    *p;
   int    get() { return p ? *p : 0; }   // GUESS 0.3: retail reads it through an inline member (lea this, test, load)
};
struct Sub04 { char pad[0x20]; char f20; };   // what +0xb04 points to (GUESS 0.2: a flag byte at +0x20 blocks the controls)
struct NavTarget { char pad[0x48]; BitSet32 flags48; char pad4c[0x214 - 0x4c]; int unk214; };   // tank4 GUESS 0.2 (a Vehicle)
struct Navigator
{
   char   pad[0x78];
   NavTarget *target78;                  // +0x78 (tank4 GUESS 0.2: the object the navigator follows; a Vehicle: +0x48 flags, +0x214)
   char   pad7c[0xa4 - 0x7c];
   int    unkA4;
   char   pada8[0xe4 - 0xa8];
   int    maneuver;                      // +0xe4 (tank4: 7 is tested by sub_432cd8; as vehicleOrders.h)
   char   pade8[0x195 - 0xe8];
   char   flag195;                       // +0x195 (set to the same value navInit was given)
   void   sub_429e54(int a, int b);      // 0x429e54 (tank4 GUESS 0.2)
   void   sub_42a4b4(SimObject *obj);    // 0x42a4b4 (veh10 GUESS 0.1: told of a deleted object)
   void   sub_42d800(TMat3F *m, Point3F *pos);   // 0x42d800 (veh4 GUESS 0.2: the pose the navigator wants for the vehicle)
   void   sub_42d834(bool b);            // 0x42d834 (veh3 GUESS 0.2: set by aiTick from the zigzag output / true)
   int    getManeuver() { return maneuver; }   // inline in retail (tank4 GUESS: sub_432cd8 reloads the navigator pointer for each)
   NavTarget *getTarget() { return target78; }
};

// What +0x204 of a vehicle points to (the vehicle definition read from the datablock scripts, 1999 `hercData`). GUESS names.
// a pair of ints with Point2I's inline operator== (Point2I itself has a constructor, which a union member cannot have)
struct Int3 { int x, y, z; int operator ==(const Int3 &c) const { return (x == c.x) && (y == c.y) && (z == c.z); }
                          int operator !=(const Int3 &c) const { return (x != c.x) || (y != c.y) || (z != c.z); } };   // like a Point3I (no constructor)
struct IntPair { int x, y; int operator ==(const IntPair &c) const { return (x == c.x) && (y == c.y); } };
#include "posCode_p.h"              // PosCode (0x1c B; was a 0x28 B stand-in here that held lastPos +0x5f8 too, 2026-11-28)
#ifndef RESHOLDER_DECLARED                 // one stand-in, declared in several private headers (SaveGame.h, vehicle_p.h guard it)
#define RESHOLDER_DECLARED
struct ResHolder { char pad[0x60]; ResourceManager *rm; };   // what the manager returns for id 2: the resource manager at +0x60 (as in SaveGame.h, GUESS)
#endif
class VehicleDef
{
public:
   int   id0;                            // +0x00
   int   id;                             // +0x04 (the lookup 0x49aacc compares it with the vehicle id)
   unsigned char flags08;                // +0x08 (veh4 GUESS 0.2: bit 2 is tested by getNetFlags)
   char  pad09[0x0c - 0x09];
   char  noSim;                          // +0x0c (GUESS 0.2: set -> the per-step client/ghost/aim work is skipped)
   char  pad0d[0x10 - 0x0d];
   int   nameTag;                        // +0x10 (veh4 GUESS 0.4: the tag id of the vehicle type's display name; setDisplayName looks it up)
   char  field14[0x19 - 0x14];           // +0x14 (vehicle-p3 GUESS 0.1: passed by address to AimObj::sub_4bc2e8)
   char  shapeName[0x3c - 0x19];         // +0x19 (tank3: the shape resource name setVehicleType loads, GUESS 0.4; veh7: it ends at +0x3c, retail 0x471520 copies the three floats from there)
   Point3F eyeOffset;                    // +0x3c (veh7 GUESS 0.3: copied to Vehicle +0x4e0 by initShapeNodes)
   Point3F pos48;                        // +0x48 (GUESS 0.2: passed by value to the setup of the embedded object at Vehicle +0x518)
   float unk54;                          // +0x54 (passed to the navigator setup; a float: retail pushes it from memory)
   float unk58;                          // +0x58 (the mass: passed to the mass setter)
   float massLimit5c;                    // +0x5c (veh4 GUESS 0.4: the largest mass: the lab compares the vehicle mass with it)
   float combat60;                       // +0x60 (veh10 GUESS 0.3: added to the combat value by recalcMass)
   int   tech64;                         // +0x64 (veh10 GUESS 0.3: the tech level, maximum with the components')
   float f68;                            // +0x68 (veh9 GUESS 0.2: added to the float of the object at Vehicle +0xaa8 by processQuery case 0x493)
   char  pad6c[4];
   float f70;                            // +0x70 (the engine 0x40fb04: times EngineDefinition +0xb8, capped by it; was EngineVdef, vehsys40f644_p.h)
   float f74;                            // +0x74 (the same)
   char  pad78[4];
   float turn7c;                         // +0x7c (tank4 GUESS 0.2: turn rate terms of sub_43372c)
   char  pad80[0x88 - 0x80];
   float turn88, turn8c;                 // +0x88, +0x8c
   char  fireNet[0x20];                  // +0x90 (veh3: the names of the four .ai nets, passed by loadAIData)
   char  targetPartNet[0x20];            // +0xb0
   char  maneuverNet[0x20];              // +0xd0
   char  retreatNet[0x20];               // +0xf0
   char  smooth;                         // +0x110 (GUESS 0.3: 0 = the aim angles jump to their targets, else they ease by aimRate)
   char  pad111[0x118 - 0x111];
   struct { int count; int getCount() { return count; } } slotList;   // +0x118 (the slot count; read through an inline member in retail: write() takes the address first)
   char  pad11c[0x124 - 0x11c];
   struct SlotDef *slotDefs;             // +0x124 (veh4: the 0x10-byte mount slot definitions)
   union { unsigned char numBytes; int numMounts; };   // +0x128 (numMounts: veh7 GUESS 0.3: read as an int by getMountPosition, the number of weapon mounts of the definition)
   char  pad12c[0x138 - 0x12c];
   char  list138[0x10];                  // +0x138 (tank3: a list passed to Obj234::sub_463b08)
   char  list148[0x10];                  // +0x148
   unsigned char bytes[0x164 - 0x158];   // +0x158 (copied into a local buffer for the weapon array)
   short slots[14];                      // +0x164 (numSlots shorts, copied to the vehicle at +0x728; the array runs on past +0x188; veh6: the int at +0x180 is read by the damage code)
   int   f180;                           // +0x180 (veh6 GUESS 0.2: nonzero -> the vehicle replicates part damage/repair to the clients; overlaps the slot array in the old layout)
   short slots2[2];                      // +0x184
   float aimRate;                        // +0x188 (GUESS 0.3: the largest change of an aim angle per second)
   short slotsTail[10];                  // +0x18c (was [6], which put soundId at +0x198: Tank::soundStart 0x42fa44 reads +0x1a0, 74th session)
   int   soundId;                        // +0x1a0 (GUESS 0.3: the id of the vehicle's looping sound; -1: none)
};

// the global Vector<int> of the second Tank file (retail 0x71e494; defined in tank_p2.cpp, its static constructor/destructor are 0x432ae0/0x432af0)
extern Vector<int> tankDamageLists;

// Retail: a global Vector of the Tank definitions (0x71e484 count, 0x71e490 array; its static constructor
// and destructor are in the end block of the file). GUESS name.
extern Vector<VehicleDef *> tankDefs;

struct AimData
{
   Point3F a;                            // +0 (reset on the vehicle sets a.x only through v450; kept as one block)
   Point3F b;                            // +0xc (1.3066, 0, 0 after reset)
   char d6a;                             // +0x18 (+0x474 of the vehicle)
   char flag475;                         // +0x19 (veh10 GUESS 0.2: set by onDeleteNotify when the target went away and obj0af8 says so)
   char d6c, d6d;
};

// The 0x2e4-byte record at Vehicle +0x598 (allocated by Tank::onAdd on clients, constructor 0x481f34); only what onAdd uses. GUESS (0.2).
struct HercImage
{
   HercImage();                          // 0x481f34
   char   pad00[0x58];
   TMat3F xform;                         // +0x58
   char   pad8c[0x224 - 0x8c];
   char   flag224;                       // +0x224 (GUESS 0.2)
   char   pad225[0x234 - 0x225];
   ESShapeInstance *unk234;                       // +0x234 (tank3: was int; setVehicleType stores the shape instance here)
   char   flag238;                       // +0x238 (veh10 GUESS 0.2: set by Vehicle::setCloaked to the on/off choice)
   char   pad239[0x2c0 - 0x239];
   Vector<int> cockpitNodes;             // +0x2c0 (veh7 GUESS 0.2: the indices of the shape nodes "cockpit", "cockpit1", ... found by Vehicle::initShapeNodes)
   Vector<int> headNodes;                // +0x2d0 (veh7 GUESS 0.2: the nodes "head", "head0", "head1", ...)
   int    unk2e0;                        // +0x2e0 (veh7 GUESS 0.2: the result of the virtual 61 when a cockpit node exists, else -1)
   void   sub_4831bc();                  // 0x4831bc (veh6 GUESS 0.1)
   void   sub_482b60();                  // 0x482b60 (veh7 GUESS 0.1: clears the byte at +0x239, as sub_4831bc does)

};

struct RecordHost;
StreamIO *sub_41a498(RecordHost *host, class Vehicle *v);   // 0x41a498 (tank3 GUESS 0.2: the recorder's stream for an object, or 0)
float tmatHeading(TMat3F *tm);            // 0x4793e0 (GUESS 0.2: the heading of a transform)
struct NavMarker;   // vehicle_m5.h (veh10)
struct NavInfo { Point3F pos; float dist; float f10; int f14; char kind; char pad19[7]; };   // one entry of the vehicle's marker list at +0x624 (veh10 GUESS 0.2; 0x20 B)
VehicleDef *findVehicleDefinition(int id);   // 0x4670c0 (was sub_4670c0, 2026-11-26: the name PlayerManager.cpp, esCSDelegate, hostDelegate use; GUESS 0.4)

struct CollImg { char pad00[0x10]; TMat3F xf10; int flag44; ESShapeInstance *shape48; };   // veh5 GUESS 0.2: the vehicle's own collision image (+0x10 transform, +0x44 a flag the damage code clears while it tests)
struct Sub518 { char pad[0x44]; int f44; CollImg *img48; char pad4c[0x78 - 0x4c]; void sub_46d460(ESShapeInstance *o, bool b, Point3F v, float f); };   // veh5: +0x44 (Vehicle +0x55c) an int the radius damage saves and restores, +0x48 (Vehicle +0x560) the own collision image   // 0x46d460 (GUESS 0.2: an embedded helper object; size unknown)
struct Part69c                           // what +0x69c points to (GUESS 0.2: a child vehicle part with its own transform and velocity)
{
   char    pad00[0x94];
   TMat3F  xf94;                         // +0x94
   char    pad_c8[0x194 - 0x94 - sizeof(TMat3F)];
   Point3F vel194;                       // +0x194
   char    pad1a0[0x308 - 0x1a0];
   float   t308;                         // +0x308
};
class ESShapeInstance;
struct DmgNote { char pad00[4]; int part; };   // veh6 GUESS 0.2: an entry of the damage lists of Obj234 (+4: the part code: < 0x33 vehicle parts, 0x38..0x3f weapon mounts, 0x43 ...)
// The vehicle files' view of the embedded damage object at Vehicle +0x234 (was struct Obj234): Damage and its subclass ESDamage, whose
// full declarations are recon/include/esDamage.h (class run sstimer, 2026-11-22; names there are guesses). Members keep the class that
// defines them, so a swapped vehicle file reaches the same mangled name as the swapped esDamage part; sub_ names wait for their function.
struct Damage { struct Component { char pad00[0x18]; float maxHealth; float health; bool destroyed; };   /* the part (esDamage.h Damage::Component, 80 B; only the members the
      vehicle subsystems read: the `extra` of initComponentState and ProbeA::r14 are this, +0x18 / +0x1c / +0x20, headers 2026-11-29) */ char pad00[0x38]; VectorPtr<DmgNote *> destroyed;   /* +0x38 (Vehicle +0x26c; veh6 GUESS 0.3) */ VectorPtr<DmgNote *> regen;   /* +0x48 (Vehicle +0x27c) */ char pad58[0xc0 - 0x58];
   char hasPart(int a); char sub_462e44(int a, float v); /* 0x462e44 adjustAll (veh9 GUESS 0.2) */ float getHealthFraction(int a); void removePart(int a);
   int sub_463538(int a, int b, int c); /* 0x463538 addPart */ unsigned char *getPart(int a); void sub_462f20(int a, ESShapeInstance *o); /* 0x462f20 addProfile */
   void collectIds(int lo, int hi, Vector<int> *out); };
struct ESDamage : Damage { int computeStates();   /* return type as the callers were matched with */ void sub_463b08(bool a, bool b, void *l1, void *l2); /* 0x463b08 build */ void packUpdate(BitStream *s);
   void writeStates(BitStream *s); void unpackUpdate(BitStream *s); void readStates(BitStream *s); };   // +0xc0
typedef ESDamage Obj234;   // the older name of this view
struct ShapeHdr2 { char pad[4]; struct Part4 *p4; };
struct Part4 { char pad[0x98]; Point3F pos98; };
// vehicle-p3 helper stubs (GUESS names 0.2; layouts from the offsets the net functions use)
struct FxData                                          // veh4 GUESS 0.3: a weapon effect record found by id (0x4487dc): shape and sound names for onPreLoad
{
   char pad00[4];
   char shape1[0x20];                    // +4
   char shape2[0x20];                    // +0x24
   char pad44[0xa4 - 0x44];
   char hasSounds;                       // +0xa4
   char sound1[0x20];                    // +0xa5
   char sound2[0x20];                    // +0xc5
};
FxData *sub_4487dc(int id);               // 0x4487dc (veh4 GUESS 0.3)
// was struct SeqThread { pad[0x18]; float f18; sub_61d114(int, char, int); } (typedef Elem18) = TS::ShapeInstance::Thread (+0x18 fTimeScale;
// 0x61d114 = Thread::SetSequence(int, RealF, bool): it sets fpSequence +0x20, fPosition +0x1c, fPriority +0, fState +4, fIsDirty +0x41; W-014)
struct PairA { int id; TS::ShapeInstance::Thread *p; };   // list5a0 element (8 B): a sequence index and the thread that plays it
struct SlotDef { int id; int maxSize; float f8; int mask; float getF8() { return f8; } };   // veh4 GUESS 0.3: a 0x10-byte mount slot of the vehicle definition (+4 the largest size, +0xc the type mask)
struct PairB { union { int a; SlotDef *slot; }; int b; };   // list718 element (8 B; veh4: the slot definition and the component id mounted in it)
struct CompRec { int id; int typeMask; int size; float f0c; int i10; char pad14[0x18 - 0x14]; float f18; float f1c; char pad20[0x24 - 0x20]; char b24; char pad25[0xac - 0x25]; float f0ac; float getF0ac() { return f0ac; } };   // veh4 GUESS 0.2: a component record (found by id, 0x4192a8; +4 = the initComponentState type)
// ProbeA / ToggledSystem: full layout from the constructors 0x40e5ac / 0x40eabc and setActive 0x40e5d0 / 0x40eae0 (inputconfigp run 2026-11-27,
// ecm_p1.cpp / thermalDiffuser_p1.cpp): +0 on, +1 ready (set by the registry add, then 1), +4 drain (the registry key), +8 timer (the tick adds
// the time step), +0xc team (compared with a vehicle's team), +0x10 the 0xc4-byte record found by id (setData), +0x14 setData's second argument.
// Code analysis names the objects vehicle+0x3E4 ECM and +0x3FC thermal diffuser (confidence 0.45). Field names are GUESSES (0.2).
typedef ECMDefinition ProbeData;   // was struct ProbeData here (0xc4 B; GUESS name): ECMDefinition / ThermalDiffuserDefinition of mountable_p.h (1.004 RTTI names, 2026-11-29)
class SimContainer;
struct ProbeA                                          // 0x18 B at Vehicle +0x3e4 (the helper 0x47f140)
{
   bool   on;                                          // +0 (bool: setActive compares it with its bool argument)
   bool   ready;                                       // +1
   float  drain;                                       // +4
   float  timer;                                       // +8
   SimObject *owner;                                   // +0xc (ecmthermal 2026-11-29: the owning vehicle, compared with a projectile's shooter; was int team)
   ECMDefinition *q10;                  // +0x10 (the record found by id, setData; 0 when none)
   Damage::Component *r14;                             // +0x14 (setData's second argument, the `extra` of initComponentState: the part; was an unnamed struct with f = +0x1c, now health)
   ProbeA();                                           // 0x40e5ac (the Vehicle constructor 0x4670f8 calls it)
   void   sub_40e898(int a, int b);                    // 0x40e898 (veh4 GUESS 0.1: setData)
   float  sub_466f74();                                // 0x466f74 (veh9 GUESS 0.2: a float of the record at +0x10, 0 when none)
   bool   sub_466f4c();                                // 0x466f4c (veh5 GUESS 0.2: the original of the inline that 0x47f140 copies)
   bool   sub_47f140();                                // 0x47f140 (retail out-of-line copy of an inline: on && r14->f > 0)
   void   sub_40e5d0(bool on, Obj9c8 *o);              // 0x40e5d0 (GUESS 0.2; the twin of ToggledSystem::setActive)
   void   tick(Point3F *pos, SimContainer *root, float dt, Obj9c8 *reactor);   // 0x40e630 (ecmthermal: written as the free function ecmTick with the self first; same registers)
};
struct ToggledSystem                                   // at Vehicle +0x3fc (retail name ToggledSystem from code analysis, 0x40eae0 setActive; 0x18 B)
{
   bool   on;                                          // +0 (bool: setActive compares it with its bool argument)
   bool   ready;                                       // +1
   float  drain;                                       // +4
   float  timer;                                       // +8
   SimObject *owner;                                   // +0xc (ecmthermal 2026-11-29: the owning vehicle, compared with a projectile's shooter; was int team)
   ThermalDiffuserDefinition *q10;      // +0x10 (the record found by id, setData; 0 when none)
   Damage::Component *r14;                             // +0x14 (setData's second argument, the `extra` of initComponentState: the part; was an unnamed struct with f = +0x1c, now health)
   ToggledSystem();                                    // 0x40eabc
   void   sub_40eda8(int a, int b);                    // 0x40eda8 (veh4 GUESS 0.1: setData)
   float  sub_466fb8();                                // 0x466fb8 (veh9 GUESS 0.2: a float of the record at +0x10, 0 when none)
   bool   sub_466f90();                                // 0x466f90 (veh5 GUESS 0.2: the original of the inline that 0x47f184 copies)
   bool   sub_47f184();                                // 0x47f184 (retail out-of-line copy of an inline)
   void   setActive(bool on, Obj9c8 *o);               // 0x40eae0 (retail name)
   void   tick(Point3F *pos, SimContainer *root, float dt, Obj9c8 *reactor);   // 0x40eb40 (ecmthermal: written as the free function toggledTick with the self first; same registers)
};
// The subsystem objects of Vehicle +0xaa8..+0xb04 (layouts: run vehsys40d5 / filec40eec8 overlays, 2026-11-29). GUESS names XxxState (0.3) after
// shieldState.h ShieldModulatorState, the object of the same kind at +0xa08, with the definition names of mountable_p.h; the old names stay as typedefs.
struct BoosterState                                    // 0x14 B at Vehicle +0xad0 (ctor 0x40da9c; was ToggleB, 8 B declared + padAD8; component types 0x10000 / 0x40000)
{
   float  energy;                                      // +0 (was pad0)
   bool   on;                                          // +4 (was v: retail passes the byte to writeFlag unchanged)
   char   pad5[3];
   BoosterDefinition *rec;                             // +8
   Damage::Component *def;                             // +0xc (the `extra` of initComponentState)
   float  scale;                                       // +0x10 (1 / def->maxHealth)
   BoosterState();                                     // 0x40da9c
   bool   toggle();                                    // 0x40dab0 (GUESS 0.2)
   void   sub_40dacc(bool b);                          // 0x40dacc
   float  getFactor();                                 // 0x40daf8 (called by Tank 0x433d9c, ESPluginInstance 0x49d620)
   float  getFraction();                               // 0x40db2c (called by Vehicle 0x4766cc, the HUD meter 0x51fea8)
   void   tick(float dt);                              // 0x40db5c (Vehicle 0x469938)
   void   sub_40dba0(int a, int b, Obj9c8 *o);         // 0x40dba0 (setData; b is a Damage::Component pointer, int as the swapped caller vehicle_p1.cpp passes it)
};
typedef char BoosterState_size_check[sizeof(BoosterState) == 0x14 ? 1 : -1];
typedef BoosterState ToggleB;   // placeholder name
class Vehicle;
struct TeamMarker { char pad00[4]; char hidden; char pad05[0x48 - 5]; Point3F color48; char pad54[0xa4 - 0x54]; Point3F pos; };   // veh4 GUESS 0.2
void sub_419558(int team, Point3F *out);   // 0x419558 (veh4 GUESS 0.2: the colour of a team)
// The engine (+0x374) and the cloak (+0x3ac): layouts from the overlays EngineMem / CloakMem of the run vehsys40f644 (vehsys40f644_p.h, removed by
// headers109 2026-11-29). GUESS names EngineState / CloakState (0.3, as the XxxState objects above; records EngineDefinition / CloakDefinition, 1.004 RTTI).
struct EngineState                                     // 0x30 B at Vehicle +0x374 (ctor 0x40fac8; was C374, pad[0x14]; component type 4)
{                                                      // size: the engine code 0x40fac8-0x40fd30 writes up to +0x2c (the ctor clears it); +0x30 / +0x34 are the
                                                       // Vehicle members ammoPack / f3a8 (veh4, vehicle-p3); the run's 0x38 was the bound to +0x3ac
   EngineDefinition *rec;                              // +0
   float  v4, v8, vc, v10;                             // +4..+0x10 (0x40fb04: the turn term, its inverse, the two VehicleDef terms)
   float  v14;                                         // +0x14 (was Vehicle::unk388, tank4 GUESS 0.2: a factor of the turn rate in sub_43372c; recomputed by 0x40fb04)
   bool   haveVdef;                                    // +0x18
   char   pad19[3];
   float  mass;                                        // +0x1c
   VehicleDef *vdef;                                   // +0x20 (0x40fae8 stores it)
   Damage::Component *def;                             // +0x24 (setData; was Vehicle::pad398, veh6: the status reference of the object at +0x374, vehicle_m.h SysStatus24)
   float  scale;                                       // +0x28 (setData: 1 / def->maxHealth)
   bool   failAnnounced;                               // +0x2c (was Vehicle::flag3a0, veh6: set when its failure was announced; the ctor clears it; GUESS name 0.3)
   char   pad2d[3];
   EngineState();                                      // 0x40fac8 (GUESS 0.1)
   void   sub_40fae8(VehicleDef *def, float mass);     // 0x40fae8 (veh10 GUESS 0.3: Vehicle::recalcMass sets the vehicle definition and the mass)
   void   recompute();                                 // 0x40fb04 (GUESS 0.2)
   void   sub_40fc08(int a, int b);                    // 0x40fc08 (veh4 GUESS 0.1: setData; b is the part, int as vehicle_p1.cpp passes it)
};
typedef char EngineState_size_check[sizeof(EngineState) == 0x30 ? 1 : -1];
typedef EngineState C374;   // placeholder name
struct CloakState                                      // 0x38 B at Vehicle +0x3ac (ctor 0x40f8f0; was C3ac, pad[0x38]; component type 0x40; callee of Vehicle::setCloaked)
{
   CloakDefinition *rec;                               // +0
   bool   armed;                                       // +4 (0x40f734 sets it when 0.5 s passed since the last stop)
   char   pad5[3];
   float  lastStop;                                    // +8 (the time given to 0x40f8d4)
   float  key;                                         // +0xc (the key of the registry add/remove)
   bool   flag;                                        // +0x10 (the flag the registry add sets)
   char   pad11[3];
   bool   b14;                                         // +0x14 (0x40f910 sets it)
   char   pad15[3];
   float  mass;                                        // +0x18 (0x40f910; getScope compares it with rec->f0b4)
   VehicleDef *vdef;                                   // +0x1c (0x40f910)
   Damage::Component *def;                             // +0x20 (setData)
   float  scale;                                       // +0x24 (setData: 1 / def->maxHealth)
   float  f28;                                         // +0x28 (setData: 100 / rec->f0bc or 1e8)
   float  f2c;                                         // +0x2c (setData: 100 / rec->f0c4 or 1e8)
   bool   b30;                                         // +0x30
   bool   locked;                                      // +0x31 (0x40f8d4 does nothing while set)
   char   pad32[2];
   float  f34;                                         // +0x34
   char   sub_40f734(float t);                         // 0x40f734 (veh10 GUESS 0.2: starts, false when too soon)
   void   tick(Vehicle *v, float now);                 // 0x40f764 (GUESS 0.2: while cloaked, the power ratio decides when the vehicle is shown again)
   void   sub_40f814(bool on, Obj9c8 *o);              // 0x40f814 (updates with the +0x9c8 object)
   float  getScope(Obj9c8 *o);                         // 0x40f84c (was the twin's ScopeOwner::getScope(ScopeObj **), W-057; GUESS name 0.3, the twin's)
   void   sub_40f8d4(float t);                         // 0x40f8d4 (stops)
   CloakState();                                       // 0x40f8f0 (GUESS 0.1)
   void   sub_40f910(VehicleDef *def, float mass);     // 0x40f910 (veh10 GUESS 0.3: as 0x40fae8 for this object)
   void   sub_40f924(int a, int b);                    // 0x40f924 (veh4 GUESS 0.1: setData)
};
typedef char CloakState_size_check[sizeof(CloakState) == 0x38 ? 1 : -1];
typedef CloakState C3ac;   // placeholder name
struct Part3a4 { char pad[0x20]; char flag20; };               // the ammo pack component (veh4 GUESS 0.2)
struct RepairModState                                  // 0x14 B at Vehicle +0xae4 (ctor 0x40eec8; was C0ae4, pad[0x14]; component type 0x1000; filec40eec8_p.h C0ae4Mem)
{
   float  key;                                         // +0 (the key of the registry add)
   bool   flag;                                        // +4 (the flag the registry add sets)
   char   pad5[3];
   RepairModDefinition *rec;                           // +8
   Damage::Component *def;                             // +0xc
   float  scale;                                       // +0x10 (1 / def->maxHealth)
   RepairModState();                                   // 0x40eec8 (GUESS 0.1)
   int    sub_40eedc(ESDamage *dm, SimObject *target, float dt, bool *changed);   // 0x40eedc (GUESS 0.1: the repair tick; returns 0)
   void   sub_40f000(int a, int b, Obj9c8 *o);         // 0x40f000 (veh4 GUESS 0.1: setData; b is the part, int as vehicle_p1.cpp passes it)
};
typedef char RepairModState_size_check[sizeof(RepairModState) == 0x14 ? 1 : -1];
typedef RepairModState C0ae4;   // placeholder name
typedef ComputerDefinition TeamRec;   // was struct TeamRec { pad[0x14]; int kind; } (veh6): the record of ComputerState, kind = MountableDefinition +0x14   // veh6 GUESS 0.2: what Vehicle +0xafc points to (+0x14: 1 or 2, a side/difficulty selector that shifts the message ids by 200)
struct ComputerState                                   // 0xc B at Vehicle +0xaf8 (ctor 0x40ded8; was C0af8; component type 0x20)
{
   float  scale;                                       // +0 (1 / def->maxHealth at 0x40e084)
   ComputerDefinition *rec;                            // +4 (was TeamRec *rec04)
   Damage::Component *def;                             // +8
   ComputerState();                                    // 0x40ded8
   bool   usable() { return rec != 0 && def != 0 && !def->destroyed; }   // inline (vehsys40d5 GUESS 0.1)
   char   sub_40dee4();                                // 0x40dee4 (veh10 GUESS 0.1; char as the swapped callers were matched)
   bool   sub_40df28();                                // 0x40df28 (GUESS 0.1: usable and def->health * scale > rec->f0bc; the HUD files still call AimC0af8's)
   bool   sub_40df6c();                                // 0x40df6c (the same with +0xc0)
   bool   sub_40dfb0();                                // 0x40dfb0 (the same with +0xc4)
   float  sub_40dff4();                                // 0x40dff4 (0 when not usable, else def->health * scale * rec->f0b8)
   float  sub_40e028();                                // 0x40e028 (veh7 GUESS 0.1)
   void   sub_40e084(int a, int b);                    // 0x40e084 (veh4 GUESS 0.1: setData; b is the part, int as vehicle_p1.cpp passes it)
};
typedef char ComputerState_size_check[sizeof(ComputerState) == 0xc ? 1 : -1];
typedef ComputerState C0af8;   // placeholder name
// the embedded pointer at Vehicle +0x424 (veh7 GUESS 0.2): its record has a nonzero word at +0x14 while it is usable; retail tests and reads it through inline members
struct Rec424 { char pad00[0x14]; int f14; };
struct Ref424 { Rec424 *p; bool ok() { if (p == 0 || p->f14 == 0) return false; return true; } int val() { if (p) return p->f14; return 0; } };
// 0x58b2f8 (veh7 GUESS 0.1: the object with id 1 of the manager is told about the vehicle and a value)
struct Obj1Sink : public SimObject { void sub_58b2f8(class Vehicle *v, int val); };   // veh6: +0xafc is a pointer (still 0xc bytes)   // 0x40e084 (veh4 GUESS 0.1)
struct C04 { char pad[0xc]; void sub_466c84(int a, int b); };   // 0x466c84 (veh4 GUESS 0.1)
struct C10 { char pad[0x10]; void sub_466dc8(int a, int b); };   // 0x466dc8 (veh4 GUESS 0.1)
typedef ArmorState C44;   // placeholder name; was struct C44 { rec (pad[0x154], float v); pad4[4] }: ArmorState of mountable_p.h, = esDamage.h DamageSink (2026-11-29)
struct CapacitorState                                  // 0x10 B at Vehicle +0xab0 and +0xac0 (ctor 0x40e1bc; was PartBC, pad[0x10]; component types 0x8000 / 0x100000)
{
   float  energy;                                      // +0
   CapacitorDefinition *rec;                           // +4
   Damage::Component *def;                             // +8
   float  scale;                                       // +0xc (1.0, or 1 / def->maxHealth)
   CapacitorState();                                   // 0x40e1bc
   void   limit();                                     // 0x40e1d4 (clamps the energy to def->health * scale * rec->f0b4)
   bool   sub_40e204(float *f, Vehicle *v, float val, bool server);   // 0x40e204 (veh3 GUESS 0.2)
   float  sub_40e338();                                // 0x40e338 (energy / cap after limit(); 0 without a record, a cap or a part)
   void   sub_40e37c(int a, int b, Obj9c8 *o);         // 0x40e37c (setData; b is the part, int as vehicle_p1.cpp passes it)
};
typedef char CapacitorState_size_check[sizeof(CapacitorState) == 0x10 ? 1 : -1];
typedef CapacitorState PartBC;   // placeholder name
typedef PartBC C4c;   // C4c and PartBC are one class (veh9; TWO-NAMES fix 2026-11-22: retail has one name for 0x40e204)
// was struct Part60 (0x5c B, with C44 o44 at +0x44 and C4c o4c at +0x4c) = class Sensor (0x44 B, retail RTTI; sensor.h) followed by
// the Vehicle members obj0aa8 and part0ab0 (W-004, 2026-11-24: Vehicle ctor 0x4670f8 builds them apart); SensorEntry/SensorList: sensor.h
struct FloatTarget { char pad[0xb4]; float f0b4; float f0b8; };   // +0xb8 (veh4 GUESS 0.2: added to the weapon mass by weaponMass)
struct ShieldUpdate { char pad[16]; void write(BitStream *stream, int a, int c, int b); };   // 0x466950 (name and layout: shieldState.h, run shield 2026-11-23; was PackBuf::sub_466950)
typedef ShieldUpdate PackBuf;   // veh5 GUESS 0.1: the 16-byte record 0x466680 fills and 0x466950 writes (retail pushes the last two arguments 0, 5)
struct ShieldState                                      // (was Sub0a04; the first 0x60 B are ShieldState, shieldState.h, run shield 2026-11-23) the object at Vehicle +0xa04 (GUESS 0.2, size unknown beyond +0xd4)
{
   IntRef ref;                                         // +0
   C04    o04;                                         // +4 (vehicle +0xa08)
   C10    o10;                                         // +0x10 (vehicle +0xa14)
   float  f20;                                         // +0x20 (vehicle +0xa24: veh3, passed to the helper 0x40e204)
   char   pad24[0x30 - 0x24];
   bool   f30;                                         // +0x30 (vehicle +0xa34: read by unpackUpdate)
   char   pad31;
   char   f32;                                         // +0x32 (vehicle +0xa36)
   char   pad33[0x3c - 0x33];
   char   f3c, f3d, f3e;                               // +0x3c.. (set by packUpdate when mask & 0x200)
   char   pad3f[0x54 - 0x3f];
   ShieldRec *rec54;                                   // +0x54 (vehicle +0xa58; veh6 GUESS 0.2: a record with a value at +0x1c)
   float  scale58;                                     // +0x58
   char   pad5c[0x60 - 0x5c];
   float  level() { return rec54 ? rec54->f1c * scale58 : 0.0f; }   // veh6 inline (GUESS name 0.2)
   // was: Part60 p60 (+0x60), PartBC pbc (+0xbc), ToggleB tgl (+0xcc): Vehicle members sensor, part0ac0, toggle0ad0 (W-004, 2026-11-24)
   void   packRecord(ShieldUpdate *out, int a, int c, int b);   // 0x466680 (name: shieldState.h; was sub_466680)
   float  getCapacity();                               // 0x4656d4 (name: shieldState.h; was sub_4656d4)
   float  sub_46565c();                                // 0x46565c (GUESS 0.2: returns a 0..1 float)
   void   sub_466b74(int a, int b);                    // 0x466b74 (veh4 GUESS 0.1)
   void   sub_4662f8(BitStream *stream, int a, int c, int b);   // 0x4662f8 (retail pushes the last two arguments in the order 7, 5)
   void   sub_466438(BitStream *stream, int a, int c, int b);   // 0x466438 (the reader twin)
   void   setLevel(float c);                           // name: shieldState.h; was sub_465704                         // 0x465704 (GUESS 0.1; veh4: the one stack argument of the call in 0x47a090 is the float 0)
   float  getTargetF() { return ref.p ? ((FloatTarget *)ref.p)->f0b4 : 0.0f; }   // inline in retail (GUESS: reads +0xb4 of what the pointer at +0 refers to)
   void   markAll() { f3c = f3d = f3e = 1; }          // inline in retail (lea eax,[this]; mov dl,1; three byte stores)
};
typedef ShieldState Sub0a04;                            // the old name, kept for the other users

// SimGui::HudManager (RTTI 0x288 B, base SimGui::TSControl): declared in hudManager_p.h, which vehicle_m1.cpp (its one user here, sub_509ca4)
// includes. Was a stub `class HudManager : public SimObject` (pad to 0x288, sub_509ca4) under the real name (W-046, 2026-11-28).
namespace SimGui { class HudManager; }
struct MountAI                           // one record per weapon mount (0x38 B; GUESS names 0.3): the state floats bound to the fire net
{
   char   pad00[4];
   Point3F target;                       // +4 (GUESS 0.2: passed to WeaponArray::fire)
   char   pad10[0x1c - 0x10];
   float  range;                         // +0x1c ("Range")
   float  weaponLock;                    // +0x20 ("Weapon Lock")
   float  weaponReady;                   // +0x24 ("Weapon Ready")
   float  fire;                          // +0x28 ("Fire")
   char   pad2c[0x30 - 0x2c];
   char   hasAim;                        // +0x30 (veh3 GUESS 0.3: the weapon found an aim point)
   char   pad31[0x34 - 0x31];
   BayesNetInstance *net;                // +0x34
};
// A view of StaticShape for vehicle_p1e (TWO-NAMES fix 2026-11-22; no TU includes staticShape_p.h together with this header):
// flag363 at +0x363 and the member 0x454a78 (StaticShape::sub_454a78 in staticShape_p1e).
struct StaticShape { char pad000[0x363]; char flag363; int sub_454a78(int team); };
struct Obj604 : public SimMovement          // the object at Vehicle +0x604 (veh2 GUESS 0.2: the controlling/target object: a SimMovement, its position is read, +0x48 type bits)
{
   char   pad1fc[0x20c - 0x1fc];
   char   flag20c;                       // +0x20c (veh4 GUESS 0.2: set by the vehicle that targets it)
   char   pad20d[0x360 - 0x20d];
   unsigned char team360;                // +0x360 (veh3 GUESS 0.2: a side/team bit mask of the non-vehicle objects (type bit 0x800000))
   char   pad361[0x363 - 0x361];
   char   flag363;                       // +0x363 (veh4 GUESS 0.2: set by the vehicle that targets a static shape)
   char   pad364[0x428 - 0x364];
   unsigned char team428;                // +0x428 (the same for vehicles (type bit 0x200); Vehicle +0x428 is this value)
   unsigned char getTeam() { return team428; }   // inline in retail (veh8 GUESS name: 0x46fd84 evaluates the argument through a stack temporary)
   bool   isVehicleType() { BitSet32 a = type; return a & 0x200; }   // inline (veh8 GUESS)
   DWORD  getGhostId() { return netIndex; }   // veh5 GUESS 0.2 (+0x50: the ghost index the recorded target is written as)
   unsigned char getSide()               // inline in retail (GUESS name)
   {
      unsigned char r = 0;
      BitSet32 a = type;
      if (a & 0x200)
         r = team428;
      else
      {
         BitSet32 b = type;
         if (b & 0x800000)
            r = team360;
      }
      return r;
   }
   BitSet32 getType() { return type; }   // GUESS (inline in retail: the value is copied to a temporary)
   void    sub_46963c(int controlType, int a);   // 0x46963c (GUESS 0.1)
   int     sub_46fca4(int team);          // 0x46fca4 (veh4 GUESS 0.1: a Vehicle member, called for type bit 0x200; veh8: returns a name string, as an int here because the older callers store it in unk610)
   int     sub_454a78(int team);          // 0x454a78 (veh4 GUESS 0.1: a StaticShape member, called for type bit 0x20)
};
// retail RTTI IssueOrderEvent (52 B, base SimEvent; a copy of vehicleOrders.h, which cannot be included here because it declares its own Vehicle)
class IssueOrderEvent : public SimEvent
{
public:
   bool  playSound;      // +0x20
   int   order;          // +0x24
   int   targetId;       // +0x28
   void *param;          // +0x2c
   int   speed;          // +0x30
   IssueOrderEvent() { type = 0x464; }
};
// 0x1c B: a Timer plus a started flag at +0x18 (inline pair in retail; the copies 0x47b080/0x47b08c belong to the helper set of this file). GUESS 0.3.
struct RunTimer
{
   Timer t;
   bool  started;
   void   reset();            // 0x47b080 (not expanded inline in retail: a call; the copies are in the helper set of each Vehicle file)
   double getElapsed();       // 0x47b08c
};
class Vehicle : public SimMovement
{
public:
   // ---- nested order classes (copied from vehicleOrders.h: GUESS names; the RTTI names are Vehicle::OrderAttack, Vehicle::OrderRetreat) ----
   class Order
   {
   public:
      Vehicle *vehicle;     // +4
      int      type;        // +8   VehicleOrderType
      int      target;      // +0xc object id (0: none)
      Order() {}
      virtual bool accept();            // slot 0: put the order on the stack
      virtual void update(int arg) = 0; // slot 1
   };
   class OrderAttack : public Order          // 0x1c B
   {
   public:
      int   unk10;
      float unk14;
      float unk18;                           // +0x18
      OrderAttack() {}
      virtual bool accept();
      virtual void update(int arg);
   };
   class OrderRetreat : public Order         // 0x28 B
   {
   public:
      int     unk10;
      Point3F pos;                           // +0x14
      int     groupId;                       // +0x20
      int     index;                         // +0x24
      OrderRetreat() {}
      virtual bool accept();
      virtual void update(int arg);
   };
   Vehicle();                            // 0x4670f8
   ~Vehicle();                           // virtual in retail (slot 7); the base destructor
   int    unk1fc;                        // +0x1fc (veh4 GUESS 0.1: returned by 0x479ed4)
   // ---- 0x200 .. 0xb30; names GUESSES (0.2), only what the Tank functions of this file use ----
   int    vehicleId;                     // +0x200
   VehicleDef *def;                      // +0x204
   VehicleDef *getDef() { return def; }  // inline in retail (tank4 GUESS: sub_43372c loads the definition twice)
   char   pad208[0x209 - 0x208];
   bool   ready;                         // +0x209 (set at the end of the initialisation, vfunc 67)
   bool   flag20a;                       // +0x20a (set for the vehicle the local player drives?)
   bool   flag20b;                       // +0x20b (veh4 GUESS 0.3: the team marker is in the set 0xe)
   char   flag20c;                       // +0x20c (veh8 GUESS 0.2: set by the vehicle that targets this one; sub_46fca4 and sub_46fd84 read it; Obj604 has the same byte)
   bool   flag20d;                       // +0x20d (vehicle-p3, GUESS 0.2: a flag packUpdate sends right after the controlled flag)
   char   pad20e[0x210 - 0x20e];
   int    mode;                          // +0x210 (0: normal, 1 and 2: other modes)
   int    unk214;                        // +0x214 (tank4 GUESS 0.2: compared with a global by sub_432cd8)
   struct TeamMarker *marker218;         // +0x218 (veh4 GUESS 0.2: an object with a Point3F at +0x48 and a flag byte at +4: the team marker shown for a vehicle on another machine)
   int    id21c;                         // +0x21c (veh3 GUESS 0.2: an object id; the container query results are read through it)
   union { char zone220[0x14];           // +0x220 (memset by reset)
           struct { char pad220[8]; struct Obj604 *lastTarget; IntPair lastAim; } ctl; };   // tank3: +0x22c (the last quantised aim and turn values sent: a Point2I, GUESS 0.3)
   Obj234 obj234;                        // +0x234 (0xc0 B; tank3: only the two members setVehicleType calls)
   Navigator *nav;                // +0x2f4 (the Navigator object)
   struct RecordHost *recHost;           // +0x2f8 (tank3: the object the recorded-controls functions ask for a stream; GUESS 0.2)
   char   flag2fc;                       // +0x2fc (vehicle-p3: tested at the end of packUpdate; 0x47793c is called when set)
   bool   flag2fd;                       // +0x2fd
   char   pad2fe[0x300 - 0x2fe];
   char   flag300;                       // +0x300 (veh5 GUESS 0.2: set -> the collision handler uses the vector at +0x304 instead of the velocity)
   char   pad301[0x304 - 0x301];
   Point3F vel304;                       // +0x304 (veh5 GUESS 0.2: a velocity-like vector (the speed of the last step?) that the collision damage reads the length of)
   char   pad310[0x314 - 0x310];
   int    controlType;                   // +0x314 (0x800 = remote?)
   WeaponArray *weapons;                 // +0x318
   Vector<PairB> list31c;               // +0x31c (veh8 GUESS 0.2: count +0x31c, array +0x328; 8-byte elements, searched by sub_46fc4c (second word) and sub_46fc80 (first word))
   char   scriptsPending;                // +0x32c (veh4 GUESS 0.3: set until the script handler names are looked up: fire_vehicleScriptCallback)
   char   idString[0x338 - 0x32d];       // +0x32d (the id as text, passed to the scripts)
   char  *name338;                       // +0x338 (vehicle-p3: a name string written by write(), writeCharString; GUESS 0.3)
   // veh4: +0x33c..+0x370 are 14 script handler names (char *: the function names found by fire_vehicleScriptCallback: onAdd 33c, onAttacked 340, onEnabled 344, onDisabled 348,
   // onDestroyed 34c, onArrived 350, onNewLeader 354, onNewTarget 358, onScan 35c, onSpot 360, onTargeted 368, onMessage 36c, onAction 370; 364 unused); the older uses pass their address
   char  *scr33c;                        // +0x33c (onAdd)
   union { char scriptA[4]; char *scr340; };   // +0x340 (onAttacked; the attack announcement passes its address)
   char  *scr344, *scr348, *scr34c, *scr350, *scr354;   // +0x344 onEnabled, 348 onDisabled, 34c onDestroyed, 350 onArrived, 354 onNewLeader
   union { char scriptC[4]; char *scr358; };   // +0x358 (onNewTarget; veh2: the script name passed to executeVehicleScript with the target id, GUESS 0.2)
   char  *scr35c, *scr360, *scr364, *scr368, *scr36c, *scr370;   // +0x35c onScan, 360 onSpot, 364 (unused), 368 onTargeted, 36c onMessage, 370 onAction
   C374   obj374;                        // +0x374 (EngineState, 0x30 B; initComponentState type 4; holds the former Vehicle members unk388 +0x388, pad398, flag3a0 +0x3a0)
   Part3a4 *ammoPack;                    // +0x3a4 (veh4 GUESS 0.3: the mounted ammo pack component, +0x20 a flag; 0 when none)
   float  f3a8;                          // +0x3a8 (vehicle-p3: sent with writeFloat(f, 3) by packUpdate; GUESS 0.2)
   C3ac   obj3ac;                        // +0x3ac (veh4: 0x38 B, GUESS 0.1; initComponentState type 0x40)
   char   pad3e4a[0x3e4 - 0x3ac - sizeof(C3ac)];
   ProbeA probe3e4;                      // +0x3e4 (vehicle-p3: 0x18 B, isOn() = 0x47f140)
   ToggledSystem probe3fc;                      // +0x3fc (isOn() = 0x47f184)
   float  mass414;                      // +0x414 (veh4 GUESS 0.4: the vehicle's mass as the limit checks compare it with the mass limit: IDSTR_ERR_EXCEED_MASS)
   float  combat418;                     // +0x418 (veh4 GUESS 0.4: the combat value: IDSTR_ERR_EXCEED_COMBAT)
   int    tech41c;                       // +0x41c (veh4 GUESS 0.4: the tech level: IDSTR_ERR_EXCEED_TECH)
   float  baseMass420;                   // +0x420 (veh10 GUESS 0.3: the start value of recalcMass's mass)
   Ref424 ref424;                        // +0x424 (veh7 GUESS 0.2: a pointer to a record whose field +0x14 is a flag; the inline test/read pair is in vehicle_m2.cpp; see Ref424)
   int    unk428;                        // +0x428 (vehicle-p3: a 4-bit value sent with the shape name; written by write())
   int    unk42c;                        // +0x42c (-1: none)
   bool   disabled;                      // +0x430
   char   pad431[3];
   float  levelNow;                      // +0x434 (veh7 GUESS 0.2: a smoothed level; see sub_471734: follows levelGoal at 4/3 of the elapsed time per step, never below obj0af8's value)
   float  levelTime;                     // +0x438 (the manager time of the last step)
   float  levelGoal;                     // +0x43c (set by sub_47170c)
   char   levelRamp;                     // +0x440 (set by sub_47170c, cleared when the goal is reached)
   char   pad441[3];
   Point3F aimVec;                       // +0x444 (zeroed by the camera-mount event)
   Point3F v450;                         // +0x450 (reset: 1.3066 (0x3fa78d36), 0, 0)
   AimData aimBlock;                     // +0x45c (0x1c B; the aim vector, see updateAimVector)
   TMat3F xform;                         // +0x478 (its translation at +0x28 = +0x4a0)
   TMat3F xform2;                        // +0x4ac (copied into the camera query reply)
   Point3F eyePos;                       // +0x4e0 (GUESS 0.3: the eye/camera offset the eye transform is built with)
   bool   controlled;                    // +0x4ec (a char: retail tests it with cmp byte ptr)
   char   pad4ed[0x4f0 - 0x4ed];
   float  unk4f0, unk4f4, unk4f8, unk4fc, unk500;   // +0x4f0..+0x500
   float  unk504;                        // +0x504 (tank4: a float, the turn input; was int)
   char   pad508[0x514 - 0x508];
   bool   computerOn;                    // +0x514 (GUESS 0.2: the computer-on state, HudManager::setVehicle/onPreRender copy it, as simGuiHud.h HudVehicle;
                                         // tested by sub_46f244: when clear the lock is dropped; was char flag514, W-046 2026-11-28)
   char   pad515[3];
   Sub518 sub518;                        // +0x518 (an embedded object; 0x46d460 is its member, GUESS 0.2)
   Resource<TS::Shape> hdr590;            // +0x590 (W-008: was Resource<ShapeHdr>/Resource<Shape>; tank3: was ShapeHdr*; retail: a ResourceObject*, +0x14 is the resource) (GUESS 0.2: what the vehicle was made from; +0x14 -> definition, +0xc0 the node count)
   ESShapeInstance *obj594;                       // +0x594 (owned, deleted by the destructor)
   HercImage *image;                     // +0x598
   const char *name59c;                  // +0x59c (vehicle-p3: a name string; when 0 the name comes from obj594 (0x4bc574))
   Vector<PairA> list5a0;                // +0x5a0 (vehicle-p3: count at +0x5a0, array at +0x5ac, elements of 8 bytes)
   Axis  *axisA;                         // +0x5b0 (control axis objects: 0x5b0, 0x5b4, 0x5b8, 0x5bc)
   Axis  *axisB;                         // +0x5b4
   Axis  *axisC;                         // +0x5b8
   Axis  *axisD;                         // +0x5bc
   int    effectHandle5c0;               // +0x5c0 (veh10 GUESS 0.2: the effect object's handle for a looping sound; released by onRemove)
   int    nodeIndex;                     // +0x5c4 (GUESS 0.3: the index of the vehicle's node/transform in the obj594 arrays)
   char   pad5c8[0x5d0 - 0x5c8];
   BitSet32 flags5d0;                    // +0x5d0
   BitSet32 flags5d4;                    // +0x5d4 (bit 0x40: powered)
   BitSet32 flags5d8;                    // +0x5d8 (bit 1: remote/ghost-controlled?)
   PosCode pos5dc;                       // +0x5dc (0x1c B: the position coder; the Vehicle ctor 0x4670f8 calls its ctor 0x490884 on +0x5dc)
   Point3F lastPos;                      // +0x5f8 (was pos5dc.lastPos in the 0x28 B stand-in; GUESS 0.2)
   struct Obj604 *unk604;                // +0x604 (veh2: an object with the type bits at +0x48, GUESS 0.2: the controlling player/client object)
   struct Obj604 *unk608;               // +0x608 (veh8 GUESS 0.2: the target the weapons were last locked/reset for; see sub_46f0ac, sub_46f1bc)
   char   pad60c[0x610 - 0x60c];
   int    unk610;                        // +0x610 (veh4 GUESS 0.2: what the target object's member returned for this vehicle's team)
   char   pad614[0x61c - 0x614];
   float  f61c;                          // +0x61c (veh5 GUESS 0.2: a time the packet writer compares with the manager's time)
   int    markerId620;                   // +0x620 (veh10 GUESS 0.2: the id of the selected navigation marker; -1 none)
   Vector<NavInfo> markers624;           // +0x624 (veh10 GUESS 0.2: count +0x624, array +0x630; 0x20 B entries, rebuilt by sub_469174)

   int    attackerId;                    // +0x634 (veh6 GUESS 0.3: the id of whoever damaged the vehicle last)
   char   pad638[0x63c - 0x638];
   bool   flag63c;                       // +0x63c (veh9 GUESS 0.2: set by an action event (0x46b4c0), read and cleared by processQuery case 0x496)
   char   outOfAmmoSent;                 // +0x63d (veh4 GUESS 0.3: the ArtilleryOutOfAmmo script event was sent)
   char   pad63e[0x644 - 0x63e];
   class SimTerrain *terrain;            // +0x644 (veh5 GUESS 0.3: the terrain object, found by a message when 0; sub_4760ac asks it for the ground height)
   Point3F v648;                         // +0x648 (GUESS 0.2: a direction the vehicle keeps normalised)
   Point3F v654;                         // +0x654 (veh10 GUESS 0.2: the smoothed shake offset added to the eye position +0x4e0 by 0x468e78)

   int    unk660;                        // +0x660 (the first index of the damage lookup table)
   int    unk664;                        // +0x664
   Vector<int> *unk668;                  // +0x668 (points at a global Vector in the Tank file)
   int   *list66c;                       // +0x66c (vehicle-p3: a new[] block, count first, then the part ids; GUESS 0.3)
   char   pad670[0x67c - 0x670];
   char   *unk67c;                       // +0x67c (the damage lookup table, indexed by part minus unk660)
   int    unk680;                        // +0x680 (vehicle-p3: a part index, -1: none)
   float  f684, f688, f68c, f690, f694, f698;   // +0x684.. (vehicle-p3: velocity components sent scaled)
   Point3F &hitMomentum() { return *(Point3F *)&f684; }   // veh6 (typed view of the three floats at +0x684: the momentum of the hit that destroyed a part)
   Point3F &hitPos() { return *(Point3F *)&f690; }         // veh6 (typed view of +0x690: the hit position relative to the vehicle)
   Part69c *part69c;                     // +0x69c
   TMat3F xform6a0;                      // +0x6a0 (GUESS 0.3: the base transform of the part)
   char   pad6d4[0x708 - 0x6a0 - sizeof(TMat3F)];
   int    unk708;                        // +0x708 (veh10 GUESS 0.2: a 2-bit value sent with unk70c; passed on to sub_46963c as its second argument)
   int    unk70c;                        // +0x70c (veh10 GUESS 0.2: 0 or 0x800 + a 10-bit value; the first argument of sub_46963c)
   char   flag710;                       // +0x710 (veh8 GUESS 0.2: the lock-on notice was sent for the current target)
   char   pad711[3];
   BitSet32 flags714;                    // +0x714 (bit 0x8000 tested by setMode: GUESS 0.2)
   Vector<PairB> list718;                // +0x718 (vehicle-p3: count +0x718, array +0x724; elements of 8 bytes)
   short  slotCopy[1];                  // +0x728 (VehicleDef::slots are copied here)
   char   pad72a[0x750 - 0x72a];
   BitSet32 flags750;                    // +0x750 (veh2: bit 0x8000000 skips the fire AI, GUESS 0.2)
   Vector<Order *> orders;               // +0x754 (veh3: as vehicleOrders.h; count, max, block, array +0x760)
   // ---- the AI state floats (veh2: the names are the state names the four .ai nets are bound to by loadFireAI/loadTargetPartAI/loadManeuverAI/loadRetreatAI,
   // 0x47c9d8-0x47d2c8; the member names are GUESSES 0.4, the offsets are the bound addresses). Several nets bind the same float.
   float  ai_zigzag;                     // +0x764
   BayesNetInstance *netTargetPart;      // +0x768 (loadTargetPartAI)
   BayesNetInstance *netManeuver;        // +0x76c (loadManeuverAI)
   BayesNetInstance *netRetreat;         // +0x770 (loadRetreatAI)
   float  ai_TrgtYes, ai_TrgtNo, ai_TFYes, ai_TFNo;            // +0x774..+0x780
   float  ai_Undetected, ai_Detected;                          // +0x784, +0x788
   float  ai_Targetuers1, ai_Targetuers2, ai_Targetuersn;      // +0x78c..+0x794
   float  ai_AgrHi, ai_AgrLo, ai_fitHi, ai_f7a4, ai_fitLo;     // +0x798..+0x7a8
   float  ai_Frontal, ai_Behind, ai_armed, ai_unarmed;         // +0x7ac..+0x7b8
   float  ai_imArmed, ai_imUnarmed;                            // +0x7bc, +0x7c0
   float  ai_DmgHi, ai_DmgMed, ai_DmgLo;                       // +0x7c4..+0x7cc
   float  ai_circle, ai_flank, ai_snipe, ai_ram, ai_straffe, ai_straightstop;   // +0x7d0..+0x7e4
   float  ai_Veteran, ai_Rookie, ai_retreat;                   // +0x7e8..+0x7f0
   float  ai_Left, ai_Right, ai_Straight;                      // +0x7f4..+0x7fc
   float  ai_targetLeftBody, ai_targetRightBody, ai_targetBody, ai_targetWeapon, ai_targetRandom;   // +0x800..+0x810
   char   pad814[0x828 - 0x814];
   int    targetPart;                    // +0x828 (veh2/veh3: the part index aiChooseTargetPart picked)
   MountAI *mountAI;                     // +0x82c (a new[] array with one 0x38-byte record per weapon mount)
   char pad830[0x86c - 0x830];
   Point3F aimCenter;                    // +0x86c (veh3 GUESS 0.3: the mean aim point of the mounts, or the target position)
   DeltaTimer aiTimer[7];                // +0x878..+0x8e8 (veh3 GUESS 0.3: aiTick: 0 target, 1 target part + maneuver pick, 2 fire, 3 visibility, 4 (set only), 5 nearby targets, 6 maneuver)
   RunTimer timer8e8;                    // +0x8e8 (0x1c B: a Timer and a started flag; reset 0x47b080, getElapsed 0x47b08c)
   char pad904[0x91c - 0x904];
   Timer  timer91c;                      // +0x91c (veh10 GUESS 0.3: 0x18 B; the pilot-message interval of sub_46963c)
   char pad934[0x94c - 0x934];
   Timer  timer94c;                      // +0x94c (0x18 B)
   bool   flag964;                       // +0x964 (veh10 GUESS 0.2: a pilot message of kind 2 is pending)
   char pad965[3];
   int    unk968;                        // +0x968 (veh10 GUESS 0.2: the id of the controlling object a message of kind 0/2 was for; -1 own)
   float  f96c, f970;                    // +0x96c, +0x970 (veh3: the sound/voice intervals compared with timer94c)
   char pad974[0x984 - 0x974];
   Vector<int> ignoreIds;                // +0x984 (veh4 GUESS 0.3: object ids this vehicle's pilot does not attack: count +0x984, array +0x990; 0x479fbc finds an id in it)
   Timer  timer994;                      // +0x994 (veh6 GUESS 0.3: the time since the last hostile hit message)
   float  unk9ac, unk9b0, unk9b4;        // +0x9ac..
   char   unk9b8;                        // +0x9b8 (a flag byte: no pilot AI when set)
   char   pad9b9[3];
   int    unk9bc;                        // +0x9bc (vehicle-p3: written by write())
   char  *str9c0;                        // +0x9c0 (vehicle-p3: a string read by the initial unpackUpdate; GUESS 0.2)
   struct Obj9c4 *obj9c4;
   Obj9c8 obj9c8;                   // +0x9c8 (an object with a member taking the step time, 0x54cbf0)
   bool   powered;                       // +0x9d0
   char   pad9d1[0x9e8 - 0x9d1];
   char   pad9e8[4];                     // +0x9e8 (veh6: the status reference of the embedded object at +0x9c8, see vehicle_m.h SysStatus20)
   char   pad9ec[0xa00 - 0x9ec];
   char   flagA00;                       // +0xa00 (its flag)
   char   padA01[3];
   Sub0a04 sub0a04;                      // +0xa04 (vehicle-p3: the object tank_p.h calls refA04; ref at its +0)
   Sensor  sensor;                       // +0xa64 (ctor 0x54d550 in the Vehicle ctor 0x4670f8; was sub0a04.p60)
   C44     obj0aa8;                      // +0xaa8 (ctor 0x40d560; was sub0a04.p60.o44)
   PartBC  part0ab0;                     // +0xab0 (ctor 0x40e1bc; was sub0a04.p60.o4c)
   PartBC  part0ac0;                     // +0xac0 (ctor 0x40e1bc; was sub0a04.pbc)
   ToggleB toggle0ad0;                   // +0xad0 (ctor 0x40da9c; was sub0a04.tgl; toggle0ad0.on = +0xad4 is a bool; 0x14 B, the old padAD8 is its tail: retail passes the byte to writeFlag unchanged)
   C0ae4  obj0ae4;                       // +0xae4 (veh4 GUESS 0.1)
   C0af8  obj0af8;                       // +0xaf8 (veh4 GUESS 0.1)
   Sub04 *ptrB04;                        // +0xb04
   int    unkB08, unkB0c, unkB10, unkB14;   // +0xb08..+0xb14 (veh4 GUESS 0.1: set by initComponentState for the types 0x800000, 0x800, 0x20000, 0x200000)
   char   padB18[0xb1c - 0xb18];
   struct NavMarker *markerB1c;          // +0xb1c (veh10 GUESS 0.2: a marker object the server tells its label and team, see sub_4692dc)
   bool   flagB20;                       // +0xb20 (veh5 GUESS 0.2: a pending value is to be sent)
   char   padB21[3];
   float  fB24, fB28;                    // +0xb24, +0xb28 (veh5 GUESS 0.2: the two floats sent with it)
   char  *strB2c;                        // +0xb2c (vehicle-p3: a string, written last by write(); GUESS 0.3)
   virtual bool processEvent(const SimEvent *);
   virtual bool processQuery(SimQuery *);
   virtual void inspectRead(Inspect *);
   virtual void inspectWrite(Inspect *);
   virtual bool onAdd();
   virtual void onRemove();
   virtual void onGroupAdd();
   virtual void onDeleteNotify(SimObject *);
   virtual float getUpdatePriority(CameraInfo *camInfo, DWORD updateMask, int updateSkips);   // slot 23 (SimNetObject; Vehicle 0x46eed0, veh8)
   virtual void setMode(int newMode);    // slot 55 (GUESS 0.3, Tank 0x432328)
   virtual int vfunc56();
   virtual void setPowered(bool on);       // slot 57 (retail name Vehicle::setPowered)
   virtual void vfunc58(const Point3F *v);   // slot 58 (Tank 0x4324f0)
   virtual void vfunc59();               // slot 59 (Tank 0x43296c; builds the damage lookup)
   virtual void initShapeNodes();        // slot 60 (retail name Vehicle::initShapeNodes)
   virtual int vfunc61();
   virtual void getEyeTransform(TMat3F *out);   // slot 62 (Tank 0x430df4; scripting-table name)
   virtual void *vfunc63();
   virtual void setVehicleType(int id);  // slot 64 (retail name Vehicle::setVehicleType, scripting tables)
   virtual bool vfunc65();
   virtual void loadSoundAnimEvents();   // slot 66 (retail name Vehicle::loadSoundAnimEvents, scripting tables)
   virtual void initialize();            // slot 67 (retail name Vehicle::initialize, scripting tables)
   virtual void vfunc68();
   virtual void updateAimVector();       // slot 69 (retail name Vehicle::updateAimVector, scripting tables)
   virtual void setAimFromVector(const Point3F *v);   // slot 70 (Tank 0x430940; scripting-table name)
   virtual void getMountPosition(int mount, Point3F *out);   // slot 71 (retail: Vehicle 0x470218; scripting-table name)
   virtual Point3F getEyePosition();     // slot 72 (Tank 0x430cc4; scripting-table name)
   virtual void writePacketControlled(BitStream *stream);   // slot 73 (Vehicle 0x47621c; GUESS name from the Tank twin of slot 74, retail name readPacketControlled)
   virtual void readPacketControlled(BitStream *stream);    // slot 74 (Vehicle 0x4766cc, retail name Tank::readPacketControlled)
   virtual void writeRecordedControls();                    // slot 75 (retail name)
   virtual void readRecordedControls(StreamIO *stream);     // slot 76 (retail name)
   DECLARE_PERSISTENT(Vehicle);          // slot 5 getClass 0x481380, retail static 0x6c66d0 (TaggedClass<Vehicle>, tag 'VEHI')
   Persistent::Base::Error read(StreamIO &sio, int version, int user);    // slot 0, Vehicle 0x481388
   Persistent::Base::Error write(StreamIO &sio, int version, int user);  // slot 1, Vehicle 0x48194c
   DWORD  packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream);   // slot 25, Vehicle 0x47f4b0
   void   unpackUpdate(Net::GhostManager *gm, BitStream *stream);          // slot 26 (Vehicle: address unknown, GUESS)
   bool   sub_46fc4c(int id);            // 0x46fc4c (vehicle-p3)
   void   setCloaked(bool b);            // 0x468690
   char   sub_4740c8(SimDamageEvent *ev);   // 0x4740c8 (veh6 GUESS 0.3: applies a damage event: the lists of destroyed/regenerated parts, the alert messages, orders and, once the vehicle is dead, the kill reports; true while parts are destroyed)
   void   sub_478d0c(char a, int b);     // 0x478d0c (veh4: sets or clears the team bits and the team marker; GUESS name setTeam 0.3)
   void   sub_4728fc(int a);             // 0x4728fc
   void   sub_4738f4();                  // 0x4738f4
   void   sub_479640(int a, char b);     // 0x479640
   void   sub_479718(int a);             // 0x479718
   void   sub_4695b0(BitStream *stream); // 0x4695b0 (the reader twin of 0x469560)
   void   sub_469560(BitStream *stream); // 0x469560
   void   sub_47793c();                  // 0x47793c
   void   sub_47f204(BitStream *stream);   // 0x47f204 (vehicle-p3)
   void   sub_47f2f4(BitStream *stream);   // 0x47f2f4 (vehicle-p3)
   void   sub_477cc0();                  // 0x477cc0 (tank3 GUESS 0.2: copies the definition's slot list)
   bool   mountComponent(int slot, int comp);   // 0x478128 (retail name)
   void   unmountComponent(int slot);    // 0x4780c4 (veh4 GUESS 0.3)
   void   initComponentState(int type, int comp, int extra);   // 0x477d44 (retail name)
   int    getAmmoMultiplier();           // 0x478028 (retail name)
   void   updateComponentMask();         // 0x478054 (retail name)
   void   findScriptFn(const char *fn, const char *prefix, char **out);   // 0x4782a4 (veh4 GUESS 0.4)
   void   resolveScripts();              // 0x4784a8 (veh4 GUESS 0.4; retail tables: fire_vehicleScriptCallback)
   bool   withinLimits(float techLimit, float massLimit, float combatLimit);   // 0x4786fc (veh4 GUESS 0.5: the limit check of the vehicle lab; a limit of 0 is not checked)
   const char *limitError(float techLimit, float massLimit, float combatLimit);   // 0x4789c8 (veh4 GUESS 0.5: the same check, returns the message IDSTR_ERR_EXCEED_*)
   bool   withinTeamLimits(float massLimit, float teamMass, float combatLimit, float teamCombat);   // 0x4788c4 (veh4 GUESS 0.5: the team's totals plus this vehicle against the team limits)
   const char *teamLimitError(float massLimit, float teamMass, float combatLimit, float teamCombat);   // 0x478bb0 (veh4 GUESS 0.5: the same, returns the message IDSTR_ERR_EXCEED_TEAM_*)
   float  weaponMass();                  // 0x478de0 (veh4 GUESS 0.3: the mass of the weapons plus the +0xb8 part of the +0xa04 object plus 0.005)
   void   sub_4792fc();                  // 0x4792fc (veh4 GUESS 0.2: tells the target object (vehicle or static shape) that it is targeted and stores its answer)
   float  getPrimaryRange();             // 0x479374 (veh4 GUESS 0.3: the range of the first weapon's projectile)
   void   saveToMemory(char **mem, int *len);   // 0x479468 (retail name)
   const char *getDisplayName();         // 0x47951c (veh4 GUESS 0.4)
   void   setDisplayName(const char *name);   // 0x47953c (veh4 GUESS 0.4: the name with ".veh", or the vehicle's tag text or "Vehicle %d" with ".fvh")
   int    getWeaponCount();              // 0x4797c4 (veh4 GUESS 0.3)
   int    sub_4797e4(int n);             // 0x4797e4 (veh4 GUESS 0.3: the type id of the n-th mounted weapon, -1: none)
   bool   sub_4760ac(const Point3F *pos, float *z);   // 0x4760ac (veh4 GUESS 0.2: the height of the ground below a position; false when there is none)
   void   sub_4793c4();                  // 0x4793c4 (veh4 GUESS 0.2: a vehicle whose navigator is in maneuver 7 is put at the navigator's pose)
   void   placeAtNavigator();            // 0x478eb0 (veh4 GUESS 0.4)
   int    countLiveComponents();         // 0x479850 (veh4 GUESS 0.3: the mounted components whose damage record is above 0)
   int    liveComponent(int n);          // 0x479898 (veh4 GUESS 0.3: the id of the n-th of them, -1: none)
   void   aiArtilleryFired(int shell);   // 0x4798f4 (veh4 GUESS 0.3: ArtilleryFired script event)
   int    getUnk1fc();                   // 0x479ed4 (veh4 GUESS 0.1)
   int    getNetFlags();                 // 0x47a068 (veh4 GUESS 0.3: 1..3 | 4)
   void   clearAmmo(int a, int b);       // 0x47a090 (veh4 GUESS 0.3: empties the weapons, the +0xa04 and +0x9c8 objects)
   void   sub_46d208(int a);             // 0x46d208 (veh4 GUESS 0.1: called with 0x18 on the server)
   void   addIgnoredId(int id);          // 0x479edc (veh4 GUESS 0.3: id 0 clears the list; an id that is the current target drops the target through an attack-order event)
   void   removeIgnoredId(int id);       // 0x479ff0 (veh4 GUESS 0.3)
   void   onPreLoad(SimPreLoadManager *plm);   // 0x479da4 (retail name; preloads the shapes and sounds the vehicle and its weapons use)
   void   sub_47826c();                  // 0x47826c (veh4 GUESS 0.2: unmounts the components whose slot object is spent)
   bool   sub_46cd58(SimQuery *q);       // 0x46cd58 (veh9 GUESS 0.2: processQuery case 0x495; one name for every caller since 2026-11-21, Tank/Herc call it too)
   void   buildDamageLookup(int a, int b, bool c);   // 0x468950 (retail name Vehicle::buildDamageLookup)
   void   recalcMass();                  // 0x467ef8 (retail name Vehicle::recalcMass)
   void   sub_586878(TMat3F tm, bool flag);   // 0x586878 (tank4 GUESS 0.2: a SimMovement member taking the transform by value)
   void   setTransformMat(TMat3F *tm);   // 0x586508 (GUESS 0.2: a SimMovement member)
   bool   baseMessageEvent(const SimMessageEvent *ev);   // 0x46ab2c (GUESS)
   bool   baseActionEvent(const SimActionEvent *ev);   // 0x46b6f8 (GUESS 0.2: the Vehicle handler of the other actions)
   // veh2: the AI net loaders (0x47c9d8-0x47d2c8; retail names, scripting tables) and the other members of the file before the net file (GUESS names 0.2)
   bool   aiArtilleryFire();                     // 0x479954 (retail name Vehicle::aiArtilleryFire)
   void   setPilotId(int id);                    // 0x47b0a8 (veh3 GUESS 0.3: stores the pilot id +0x9bc; loads the AI data when the vehicle is in a manager)
   Obj9c4 *loadAIData();                         // 0x47b0bc (retail name; returns the pilot record)
   void   aiTick(float dt);                      // 0x47b56c (veh3 GUESS 0.3: the per-step AI/timer update, called from the Tank/Herc tick)
   void   aiAcquireNearby();
   void   aiUpdateAim();                         // 0x47bd10 (veh3 GUESS 0.3: the aim point of the weapons, sets the aim vector)
   void   aiChooseTargetPart();                  // 0x47e1ac (veh2 GUESS)
   void   aiUpdateManeuver();                    // 0x4ad060 (vehicleOrders.h)
   void   popOrder();                            // 0x4ac798 (vehicleOrders.h)
   void   promoteLeader();                       // 0x4ad684 (vehicleOrders.h; GUESS 0.3)
   bool   isFlag20() const { return flags5d8.test(0x20); }                     // 0x47ba48 (veh3 GUESS 0.3)
   bool   sub_479fbc(int id);                    // 0x479fbc (veh3 GUESS 0.2: the id is in the vector at +0x984)
   void   aiFire();                              // 0x47c498 (GUESS name 0.3: the per-step fire AI of the weapon mounts)
   void   aiSetRange();                          // 0x47c638 (GUESS 0.3: the Range inputs of the fire nets)
   void   aiSetReady();                          // 0x47c6f4 (GUESS 0.3: the Weapon Lock inputs)
   void   aiSetMountInputs(Weapon *w, int mount);   // 0x47d2c8 (GUESS 0.3: the other inputs of one mount's fire net)
   float  aiRangeScale(Obj604 *o);               // 0x47d8cc (GUESS 0.2)
   void   aiSpreadFire(int mount);
   bool   aiOutOfAmmo();                         // 0x47efe8 (GUESS 0.3: all weapons that use ammunition are empty: sets flags750 bit 0x2000000)
   bool   canSee(const Point3F *to, int objId);    // 0x47e648 (GUESS 0.3: a line from the vehicle to `to` hits the object with this id first; true for artillery)
   void   aiUpdateVisible();                     // 0x47e744 (GUESS 0.3: sets flags5d8 bit 0x80 from canSee of the target)
   void   aiUpdateTarget();                      // 0x47d93c (GUESS 0.3)
   Obj604 *aiChooseTarget();                  // 0x47dae4 (GUESS 0.3)
   void   aiEvaluateRetreat();                   // 0x47efd4 (GUESS 0.3: evaluates the retreat net)               // 0x47c7b4 (GUESS 0.3)
   int    nextSameType(int mount);               // 0x47c8fc (GUESS 0.3: the next mount holding a weapon of the same type, -1: none)
   bool   loadFireAI(const char *name);          // 0x47c9d8
   bool   loadTargetPartAI(const char *name);    // 0x47cbc0
   bool   loadManeuverAI(const char *name);   // 0x47cd94 (veh3: the second int parameter veh2 had is not needed: the 4-byte local is the Resource)
   bool   loadRetreatAI(const char *name);       // 0x47d130
   void   pushOrder(Order *o);                   // 0x4ac760 (vehicleOrders)
   void   setTarget(SimObject *obj);             // 0x46f30c (vehicleOrders.h)
   bool   playOrderSound(int sound, int prio, float a, float b, int unk);   // 0x4799f8 (vehicleOrders.h)
   void   pushAttack(int tgt)                    // inline in retail (as vehicleOrders.h)
   {
      OrderAttack *o = new OrderAttack;
      o->type = ORD_Attack;
      o->target = tgt;
      o->unk18 = 0;
      pushOrder(o);
   }
   void   pushRetreat(int tgt, const Point3F *p)   // inline in retail (as vehicleOrders.h)
   {
      OrderRetreat *o = new OrderRetreat;
      o->type = ORD_Retreat;
      o->target = tgt;
      o->unk10 = 0;
      if (p)
         o->pos = *p;
      else
         o->pos.set(0, 0, 0);
      pushOrder(o);
   }
   // ---- veh5 (0x475220-0x477cc0; names GUESSES 0.2-0.3) ----
   bool   readRecordedEvent(StreamIO *s);           // 0x47766c (reads one recorded event: 0 an action, 1 the controls, 2 the target, 3 the weapon mask, 4 the groups, 5 the current group, 6 a targeted notice)
   void   writeRecordedAction(const SimActionEvent *ev);   // 0x4777c0
   void   writeRecordedFireMask();        // 0x477824 (the fired mask and the current weapon of the group)
   void   writeRecordedTarget();                    // 0x4778cc
   void   readRecordedGroups(StreamIO *s);          // 0x477a30
   int    sub_46fd84();                             // 0x46fd84 (veh5 GUESS 0.2: the id of whoever last damaged the vehicle, the killer)
   void   sub_472724(int a);                        // 0x472724 (veh5 GUESS 0.1)
   void   sub_475dc0(const Point3F *p, int id, float radius, float dmg);   // 0x475dc0 (veh5 GUESS 0.2: radius damage / collision against the objects around p)
   void   sub_4757d4(Obj604 *other, const Point3F *p, char applyDamage);   // 0x4757d4 (veh5 GUESS 0.3: collision damage to the other object)
   bool   sub_471854(const SimEvent *ev);           // 0x471854 (as tank_p.h: a Vehicle member in retail)
   bool   sub_475b18(const SimEvent *ev);           // 0x475b18 (as tank_p.h: a Vehicle member in retail; veh5 GUESS 0.3: the collision event handler)
   void   sub_475220(Vehicle *other, const Point3F &hit);   // 0x475220 (veh5 GUESS 0.3: two vehicles collide at hit: builds the collision events and sends each vehicle the other's)
   float  ratioB08() { return unkB08 ? ((ShieldRec *)unkB08)->f1c / ((ShieldRec *)unkB08)->f18 : 0.0f; }   // inline in retail (veh5 GUESS 0.2: the part at +0xb08 (type 0x800000): current over maximum)
   void   sub_477ac8();                             // 0x477ac8 (PlayerManager_wpmb.cpp declares it as PlayerObj::unlink: a Vehicle member in retail; called by PlayerManager::removeClient)
   // ---- veh6 (0x4728fc-0x475220; names GUESSES 0.2-0.3) ----
   void   sub_474d68();                             // 0x474d68 (veh6 GUESS 0.2: a client whose +0x9c8 object says so announces message 0x72bfa)
   void   sub_474ec0(int mount, SimDamageEvent *ev);   // 0x474ec0 (veh6 GUESS 0.3: the weapon of a destroyed mount flies off as debris)
   void   sub_47233c(int part);                     // 0x47233c (veh6: called by 0x473b44)
   void   sub_471f70(int part, Point3F *out, char shapeFrame);   // 0x471f70 (veh6: the position of a part)
   void   sub_473b44(int part, SimDamageEvent *ev);   // 0x473b44 (veh6 GUESS 0.3: a part is destroyed: the vehicle's state and the radius damage on the server, an ESDestroyEvent to every client)
   void   sub_472368(int part);                     // 0x472368 (veh6: called by 0x473f88)
   void   sub_473f88(int part);                     // 0x473f88 (veh6 GUESS 0.3: a part of the vehicle is regenerated: tells every client with an ESRegenEvent)
   void   announce(int msg, const char *text);      // 0x474d98 (veh6 GUESS 0.3: the server sends the message to the controlling client, a client posts a ChatEvent to the object 0x287; the ids shift by 200 for rec04->kind 1 or 2)
   // ---- veh7 (0x4701c4-0x4728fc; names GUESSES 0.1-0.3) ----
   void   sub_4701c4();                             // 0x4701c4 (veh7 GUESS 0.2: when the record at +0x424 is usable, object 1 of the manager is told about the vehicle)
   void   sub_47170c(float goal);                   // 0x47170c (veh7 GUESS 0.2: sets the goal of the smoothed level and starts the ramp)
   float  sub_471734();                             // 0x471734 (veh7 GUESS 0.2: steps the smoothed level toward its goal, returns it)
   bool   sub_471ee4(const SimEvent *ev);           // 0x471ee4 (veh7 GUESS 0.2: the handler of the regen event: hides... see sub_472688)
   void   sub_471ef0();                             // 0x471ef0 (veh7 GUESS 0.2: releases the +0x66c list)
   void   sub_472394(int part, const Point3F &at, const Point3F &vel, char whole);   // 0x472394 (veh7 GUESS 0.2)
   void   sub_472688(int part);                     // 0x472688 (veh7 GUESS 0.2)
   void   sub_4721e4(int part, Box3F *out);         // 0x4721e4 (veh7 GUESS 0.3)
   bool   isFlag5d4_20() { return flags5d4.test(0x20); }   // inline in retail (veh7 GUESS name; the double test)
   void   sub_4704a4();                             // 0x4704a4 (veh7 GUESS 0.2)
   void   sub_471390();                             // 0x471390 (veh7 GUESS 0.2)
   TS::ShapeInstance::NodeInstance *sub_4688fc(int part, int idx);            // 0x4688fc (veh7 GUESS 0.2: the node of a part, idx -1: the last)
   float  sumComponentMass();                       // 0x477b68
   unsigned short *getSlotCopy() { unsigned short *r = (unsigned short *)slotCopy; return r; }   // inline in retail (veh5 GUESS: the lea into a temporary before the loop pointer is set)
   float  sumComponentF18();                        // 0x477be0
   int    maxComponentSize();                       // 0x477c54
   bool   isFlagged() const { return flags5d8.test(1); }
   bool   isFlag10() const { return flags5d8.test(0x10); }
   bool   isFlag4() const { return flags5d8.test(4); }       // inline in retail (tank3, GUESS name: the packUpdate tests show a bool-returning helper)
   bool   isMode0() { return mode == 0; }                  // inline in retail (GUESS names)
   bool   isPlayable() { return mode == 0 && !disabled; }   // inline in retail (the 0x49afbc test)
   bool   isRemote() { return (flags5d8 & 1) != 0; }      // GUESS name 0.2 (W-049): inline in retail (the orbit camera 0x406cc0/0x406f38 tests bit 1 as a bool: test byte, setne)
   // ---- veh8 (0x46d6c4-0x4701c4; names GUESSES 0.1-0.3) ----
   void   sub_46f0ac();                              // 0x46f0ac (veh8 GUESS 0.2: the weapons' cooldowns are reset and the locked target becomes the current one)
   bool   sub_46f10c(Point3F *out);                  // 0x46f10c (veh8 GUESS 0.2: the target's position (stored in out when given) lies in front of the eye position)
   bool   sub_46f1bc();                              // 0x46f1bc (veh8 GUESS 0.2: the current target is the locked one, the current weapon is ready and the target is in front)
   bool   sub_46f244();                              // 0x46f244 (veh8 GUESS 0.2: lock-on test: a target that is not the locked one resets the lock; on the server's own manager the lock is kept while a weapon is ready and the target is in front, and a vehicle target (bit 0x200) is told once)
   int    sub_46fca4(int team);                      // 0x46fca4 (veh8: the Vehicle member that Obj604::sub_46fca4 stands for; returns a name string, as an int because the older callers store it in unk610)
   void   sub_46fb34(char friendly);                 // 0x46fb34 (veh8 GUESS 0.3: updates the sensor and targets the first contact (type bits 0x800200) that is hostile (friendly set: allied) to this side; none: no target)
   void   sub_46fe20();                              // 0x46fe20 (veh8 GUESS 0.3: on a client for the local player's vehicle: stores the sensor state and the weapon group settings in the $hudPref:: variables)
   void   sub_46fe98();                              // 0x46fe98 (veh8 GUESS 0.3: the weapon group part of it)
   void   sub_46ff84();                              // 0x46ff84 (veh8 GUESS 0.3: the reverse: loads the $hudPref:: variables; and, once, selects the 2-weapon group command 0x7a126)
   void   sub_46f844(char friendly);                 // 0x46f844 (veh8 GUESS 0.3: the next such contact after the current target, wrapping around; the current target again ends in no target)
   void   sub_46f9c0(char friendly);                 // 0x46f9c0 (veh8 GUESS 0.3: the previous such contact)
   int    sub_46fc80(int id);                        // 0x46fc80 (veh8 GUESS 0.2: the index of an id in the vector at +0x31c, -1: none)
   // ---- veh9 (0x46ab2c-0x46d6c4; names GUESSES 0.1-0.3) ----
   bool   sub_46b474(const SimEvent *ev);            // 0x46b474 (veh9 GUESS 0.2: an event naming an object: the onScan script is called with the object's id)
   bool   sub_46b4cc(const struct ContactEvent *ev);            // 0x46b4cc (veh9 GUESS 0.2: another vehicle enters or leaves the contact list at +0x31c; scripts onTargeted gets the id)
   bool   sub_46c4d0(const struct TriggerEvent *ev);  // 0x46c4d0 (veh9 GUESS 0.2: processEvent case 0x44x, a trigger event: kind 3 and 4)
   bool   sub_46b4c0(const SimEvent *ev);            // 0x46b4c0 (veh9 GUESS 0.2: stores a flag byte of the event at +0x63c)
   bool   sub_46c930(SimQuery *q);                   // 0x46c930 (veh9 GUESS 0.2: processQuery case 0x401)
   bool   sub_46caf0(SimQuery *q);                   // 0x46caf0 (veh9 GUESS 0.2: processQuery case 0x493, the status flags)
   bool   sub_46cd0c(SimQuery *q);                   // 0x46cd0c (veh9 GUESS 0.2: processQuery case 0x494)
   void   sub_46d0c0();                              // 0x46d0c0 (veh9 GUESS 0.2)
   void   sub_46d13c();                              // 0x46d13c (veh9 GUESS 0.2)
   // ---- veh10: the head of file A (0x4679ec-0x46ab2c) ----
   // 0x468e78 is the free function sub_468e78(Vehicle *) (tank_p1.cpp's name; herc_p1*.cpp call it vehicleGhostStep): eye shake, see vehicle_m5.cpp (veh10 GUESS 0.2: eye shake: random noise when the hit direction +0x648 is not zero, then eases +0x654 toward it and moves +0x4e0 by the change)
   NavMarker *sub_4690b8();                   // 0x4690b8 (veh10 GUESS 0.2: the marker +0x620 names)
   void   sub_4690c8();                              // 0x4690c8 (veh10 GUESS 0.2: next marker)
   void   sub_4690fc();                              // 0x4690fc (veh10 GUESS 0.2: next marker, other list)
   void   sub_469130(int id);                        // 0x469130 (veh10 GUESS 0.2: selects a marker by id)
   Vector<NavInfo> *sub_469174(bool refresh); // 0x469174 (veh10 GUESS 0.2: the marker list at +0x624, rebuilt on request)
   void   sub_4692b0(float f, float g);// 0x4692b0 (veh10 GUESS 0.2: stores two floats to send and flags the update)
   void   sub_4693b8(bool announce, bool exact, Point2F where);   // 0x4693b8 (veh10 GUESS 0.2: makes the marker object +0xb1c, gives it its transform and label)
   void   orderChanged();                            // 0x469530 (vehicleOrders.h; veh10: deletes the order marker object +0xb1c)
   void   sub_4692dc();                              // 0x4692dc (veh10 GUESS 0.2: the server tells the marker +0xb1c its text and team)
};
#endif
