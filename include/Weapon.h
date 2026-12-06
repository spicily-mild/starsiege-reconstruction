// Reconstruction (private header of Weapon_p*.cpp; nothing else includes it). Not a 1999 header: where the 1999 source declared
// WeaponMount, WeaponArray and Weapon is unknown. All class and member names are GUESSES (confidence 0.3-0.5); layouts come from the
// offsets the retail 1.000 functions use (decompilation data/ghidra_export_retail, 0x4943d0-0x49a000), RTTI sizes (WeaponArray 268 B,
// WeaponCollisionImage 104 B, Weapon 608 B) and the vtables (0x6c77c8, 0x6c7838, 0x6c793c).
#ifndef _WEAPON_H_
#define _WEAPON_H_
#include "simBase.h"
#include <ts.h>
#include "simCollision.h"
#include "simCollisionImages.h"
#include "tVector.h"
#include "bitstream.h"
#include "fxRenderImage.h"
#include "simGame.h"
#include "simTagDictionary.h"
#include "simEv.h"
#include "inspect.h"
#include "esShapeInstance.h"

class Weapon;
class WeaponData;

// retail RTTI: ESShapeInstance 444 B (esShapeInstance.h, the one definition), ESPluginInstance 496 B (vtable 0x6c79ac,
// created by Weapon::vfunc_23). Only the TMat3F that ESPluginInstance adds at +0x1bc is known (0x494408 writes it, the
// constructor 0x4bbf94 / the code in 0x497d98 initialise it to the identity). Names from RTTI, members GUESSES.
class ESPluginInstance : public ESShapeInstance
{
public:
   TMat3F offset;                        // +0x1bc
   // Run H ha, request 4 (quirk C30; wg_weapon_a, survey_vcust_weap 0x497d98/0x498188): the inline constructor Weapon::loadShape 0x497d98
   // runs after the ESShapeInstance one (0x4bbf94, declared in esShapeInstance.h): vtable 0x6c79ac, then the 3x3 at +0x1c0 set to the
   // identity (flags at +0x1bc cleared of the rotation/scale bits, then of the translation bit) and the translation +0x1e4..+0x1ec to 0 =
   // TMat3F::identity() of Tribes m_mat3.h (RMat3F flags, the 3x3, then p). sources.py ESPluginInstance: recon only (no Tribes/fork/
   // debug-build match). Weapon::Weapon(int) 0x498188 and ~Weapon 0x4982f4 need it declared; their bodies are not written here.
   ESPluginInstance(Resource<TSShape> const &shape, ResourceManager &rm) : ESShapeInstance(shape, rm) { offset.identity(); }
};
typedef char ESPluginInstance_size_check[sizeof(ESPluginInstance) == 496 ? 1 : -1];   // RTTI 496 B
class WeaponMount;

class Vehicle;
struct Obj604;                           // vehicle_p.h (the object at Vehicle +0x604)
class WeaponEffectList;

// The hard point definition a WeaponMount points to (+0x24 of the mount). Offsets from WeaponMount::aim, getBaseRotation,
// getLocalTransform and setWeapon: +4 level (compared with WeaponData::size), +8 type (0 and 4 = free turret, 1..3 = fixed
// facing, see getBaseRotation), +0xc int, +0x10 float, +0x14 name (copied to the mount, 32 bytes), +0x34 position, +0x40..+0x54
// the two angle ranges (GUESS: a min/max pair per axis, the middle pair unused).
class MountInfo
{
public:
   int   index;                          // +0x00 (the mount index in WeaponArray::configure)
   int   level;                          // +0x04
   int   type;                           // +0x08
   int   id;                             // +0x0c
   float value;                          // +0x10
   char  name[0x20];                     // +0x14
   Point3F position;                     // +0x34
   float minAngleA;                      // +0x40
   float unk44;                          // +0x44
   float minAngleB;                      // +0x48
   float maxAngleA;                      // +0x4c
   float unk50;                          // +0x50
   float maxAngleB;                      // +0x54
   int   unk58;                          // +0x58 (the entries are 0x5c bytes apart)
   // inline in a 1999 header (retail materialises the compare as a bool before the test, 0x496000 and 0x495794); name GUESS (0.3)
   bool  isShapeless() { return type == 4; }
};

// One weaponShot line of a definition (16 B; datWeapon.cs columns "FireOffset (X) (Y) (Z) FireTime"; names GUESSES 0.4)
struct WeaponShot
{
   Point3F fireOffset;                   // +0x0 (the muzzle offset, rotated by the mount transform)
   float   fireTime;                     // +0xc (seconds after the trigger; 0: at once, 0x498a70)
};

// The weapon type definition a Weapon points to (+0x54 of the weapon); 0x49839c finds it by id in a global list, 0x498360 by tag.
// Only the offsets that the code in these files reads are named (GUESSES 0.3); the rest is padding at its real offsets.
class WeaponData
{
public:
   int   id;                             // +0x00 (the list lookup compares it with the id)
   // +0x04..+0x0c: weaponInfo2(Techlevel, CombatValue, Mass), DatPlugin::consoleCallback case 0x39 (0x41092c); names from the datWeapon.cs
   // column comments (data labels, GUESSES 0.5 as member names). Were size/mass/cost: mass and cost were swapped (2026-11-26).
   int   techLevel;                      // +0x04 (0x495d88 takes the maximum over the mounted weapons; was size)
   float combatValue;                    // +0x08 (0x495cf0 sums it into Vehicle +0x418; was mass)
   float mass;                           // +0x0c (0x495c58 sums it into the vehicle mass +0x414 in Vehicle::recalcMass 0x467ef8; was cost)
   // +0x10..+0x8f: weaponInfo1(SmallBmp, SmDisabledBmp, LargeBmp, LgDisabledBmp, ...) bitmap names (H-005, 2026-12-01; names from the
   //  datWeapon.cs column comments, GUESS 0.5; read by GuiCompList 0x4e8c84 / 0x4e83ac; was name10..name70 of guiCompList_p.h WeaponRecView)
   char  smallBmp[0x20];                 // +0x10
   char  smDisabledBmp[0x20];            // +0x30
   char  largeBmp[0x20];                 // +0x50
   char  lgDisabledBmp[0x20];            // +0x70
   int   descriptionTag;                 // +0x90 (GUESS 0.4; was f90 of WeaponRecView)
   unsigned techBase;                    // +0x94 (mask: 7 default/A, 1 C, 2 H, 4 X; 0x4139b2..0x413a20; GUESS 0.4; was flags94 of WeaponRecView)
   int   soundTag;                       // +0x98 (-1: none; newWeapon column "Sound_Tag", 0x413988; was effectId: passed to
                                         //  Sfx::Manager::PlayAt; name from the datWeapon.cs column, 0.6)
   int   shortNameTag;                   // +0x9c (weaponInfo1 column "ShortName_tag", argv[1], 0x413ab9; was tag; 0.6)
   int   longNameTag;                    // +0xa0 (weaponInfo1 column "Longname_tag", argv[2], 0x413ad8; was typeId; 0.6)
   int   size;                           // +0xa4 (newWeapon column "Size": S/M/L -> 1/2/3, a digit as given, 0x413900..0x413962;
                                         //  compared with the hard point's MountInfo::level; was minLevel; 0.6)
   int   projectileId;                   // +0xa8 (was effectId in vehicle_p.h's copy, veh4 GUESS 0.3: Vehicle::onPreLoad passes it to 0x4487dc;
                                         //  the weaponAmmo script column names it, DatPlugin cases 0x3d/0x3e; W-060 merge 2026-11-30)
   char  loadName[0x20];                 // +0xac (veh6: the shape name of the weapon, used for its debris)
   float damage;                         // +0xcc (newWeapon column "Damage", argv[5] as a float, 0x41399e; was pad_cc; 0.6)
   float reloadTime;                     // +0xd0 (GUESS)
   char  useAmmo;                        // +0xd4 (ammo count in the weapon at +0x1a0); was bool: retail 0x498420/0x498464/0x498768 read it with movsx, signed char (weaparr report 2026-11-26)
   bool  hasCooldown;                    // +0xd5 (H-045 REFUSED, run H ha: retail 0x413d92 stores `cooldownTime != 0` with the int pattern (xor edx,edx / inc edx),
                                         //  but a `char` member here changed the objects of the relinked Weapon_p1a, Weapon_p4 and vehicle_p2a (header_change.py:
                                         //  bytes, fixups, names), so the byte stays bool; an int member would move the layout)
   bool  converge;                      // +0xd6 (weaponGeneral third column "Converge", T/F; was flagD6, GUESS 0.6 from the 1999 data file comments, H-015)
   bool  flagD7;                         // +0xd7 (weaponGeneral optional fourth argument: false only for 'F')
   bool  hasFlash;                       // +0xd8 (set by weaponMuzzle, case 0x3a)
   // weaponMuzzle(MuzzleShape, Trans MuzzleShape, FaceCamera, FlashColor R, G, B, FlashRange) (case 0x3a; column names, GUESSES 0.4)
   char  muzzleShape[0x20];              // +0xd9 (was shapeName1 in vehicle_p.h: Vehicle::onPreLoad preloads it, veh4; W-060 merge)
   char  transMuzzleShape[0x20];         // +0xf9 (was shapeName2 in vehicle_p.h, the same)
   bool  faceCamera;                     // +0x119 (H-045 REFUSED likewise: 0x413c0f uses the int pattern (al=1 ... dec eax) but char changes the same swapped objects)
   char  pad11a[2];
   Point3F flashColor;                   // +0x11c (each column scaled by the constant at 0x4188a4)
   float flashRange;                     // +0x128
   float cooldownTime;                   // +0x12c (weaponGeneral second column "Lock_time"; hasCooldown = it is not 0)
   // weaponAmmo(projectileId, maxAmmo, startAmmo, roundsPerVolley) (case 0x3d) stores the columns at +0xa8, +0x134, +0x130, +0x138
   int   startAmmo;                      // +0x130 (was ammoPerShot, unused)
   int   maxAmmo;                        // +0x134 (was ammoStart: the weapon's +0x1a4 is it times the multiplier)
   int   roundsPerVolley;                // +0x138 (was ammoCost: the ammunition one shot takes)
   float chargeTime;                     // +0x13c (GUESS 0.3)
   float chargeRate;                     // +0x140 (GUESS 0.3; was mass140 in vehicle_p.h, veh4 GUESS 0.3: Vehicle::weaponMass sums it;
                                         //  weaponEnergy writes its Charge_rate column here, DatPlugin case 0x3e; W-060 merge)
   int   shotCount;                      // +0x144 (the number of weaponShot lines, at most 3)
   WeaponShot shots[3];                  // +0x148 (weaponShot(FireOffset X, Y, Z [, FireTime]), case 0x3c: only while shotCount < 3, FireTime
                                         //  only for the second and third shot)
   bool  allowed;                        // +0x178 (newWeapon 0x4137d8 sets it to 1 after the memset, 0x41382d; allowWeapon 0x41838a/0x418448;
                                         //  GUESS 0.5, H-005; +0xac, which WeaponRecView called allowedAc, is loadName[0])
   bool  cooldownDone(float elapsed) { if (!hasCooldown) return false; return cooldownTime <= elapsed; }
};
// retail: newWeapon 0x4137d8 allocates and clears 0x17c bytes (H-005)
typedef char WeaponData_size_check[sizeof(WeaponData) == 0x17c ? 1 : -1];

// The projectile definition a Weapon points to (+0x194 of the weapon). Offsets read by the weapon code only (GUESSES 0.3).
class ProjectileData
{
public:
   char  pad00[0x60];
   float speedA;                         // +0x60
   float speedB;                         // +0x64
   char  pad68[4];
   float range;                          // +0x6c (WeaponArray::getMaxRange)
   float minRange;                       // +0x70 (vehai1 GUESS 0.3: aiSetMountInputs 0x47d2c8 compares the target distance with it; HEADER REQUEST, layout unchanged)
   char  pad74[0x79 - 0x74];
   bool  flag79;                         // +0x79
   bool  burnFuelWhileUnarmed;        // +0x7a (newMissile argv[30] "Burn Fuel While Unarmed", letter switch; was flag7a, GUESS 0.6, H-015)
   char  pad7b[0x90 - 0x7b];
   bool  flag90;                         // +0x90 (set: the projectile is created through 0x498c40, else through 0x498f78)
   char  pad91[0x137 - 0x91];
   bool  flag137;                        // +0x137
};

// The mount's collision image (retail RTTI: WeaponCollisionImage 104 B, base SimCollisionTS3Image@0, vtable 0x6c7838 with 9 slots;
// slot 1 is collide: returns false without a shape instance, else the base's collide). The destructor is the implicit one.
class WeaponCollisionImage : public SimCollisionTS3Image
{
public:
   bool collide(SimCollisionImage *image, CollisionSurfaceList *list);
};

// One of the 12 mount slots of a weapon group (0x1c bytes, four per array at WeaponArray+0x70). Member names are GUESSES (0.3).
class WeaponGroup
{
public:
   bool  mask[12];                       // +0x00 which mounts belong to the group
   int   current;                        // +0x0c current mount in the group (-1: none)
   int   mode;                           // +0x10 (0: one at a time, 1: all together, 2: the current one; GUESS 0.3)
   float nextTime;                       // +0x14
   int   count;                          // +0x18 number of valid mounts
   WeaponGroup();                        // 0x496d64
   void  setMember(int i, bool v);       // 0x496d88
   void  toggle(int i);                  // 0x496d98
   bool  isMember(int i);                // 0x496db0
   void  setCount(int n);                // 0x496dc0
   int   countMembers();                 // 0x496dc4
   void  clear();                        // 0x496dec
   void  setCurrent(int i);              // 0x496dfc
   int   getCurrent();                   // 0x496e14
   int   next();                         // 0x496e58
   int   prev();                         // 0x496ea4
};

// (W-060, 2026-11-30: the Vehicle stub that stood here (unk598, flags5d4, flags5d8, isFlag20, isFlagged, recalcMass) is merged into
// vehicle_p.h's Vehicle at the same offsets (+0x598 image, +0x5d4/+0x5d8 BitSet32; isFlag20 = flags5d4.test(0x20) from retail applyList
// 0x495984); Vehicle is forward-declared above, and Weapon_p1.cpp, its one user, includes vehicle_p.h.)

// (was the stand-in class EffectManager, the simulation object 0x15: it is Sfx::Manager of soundFX.h; 2026-11-26, 74th session the
// drafts use soundFX.h: isPlaying -> selectHandle 0x5aedac, create -> playAt 0x5aefe8, sub_5af408/start -> play 0x5af408/0x5af5d0)

// One weapon (retail RTTI: Weapon 608 B, base SimObject@0, vtable 0x6c793c, 25 slots; the fxRenderImage member at +0x1d0 has the
// RTTI size 144 and runs to the end). Layout from the constructor 0x498188 and every function that reads a field. Names GUESSES (0.3).
class Weapon : public SimObject
{
public:
   int   typeId;                         // +0x4c (the constructor argument; WeaponData::id)
   bool  loaded;                         // +0x50 (set by vfunc_23 once the shape is loaded, cleared by vfunc_24)
   bool  attached;                       // +0x51 (attached to the reactor)
   WeaponData *data;                     // +0x54
   bool  ready;                          // +0x58 (GUESS: the weapon can fire; cleared by setMount)
   WeaponMount *mount;                   // +0x5c
   int   ownerId;                        // +0x60
   bool  noShape;                        // +0x64 (no shape name: server or shapeless weapon)
   bool  flag65;                         // +0x65 (= not WeaponData::flagD7)
   int   effectHandle;                   // +0x68
   Resource<TS::Shape> shapeRes;         // +0x6c (loaded resource; H-035: was TSShape *; 0x497d98 passes its address to the 0x4bbf94 ctor,
                                         //  0x498080 unlocks it through ResourceManager::unlock on obj+0x40; the swapped sources cast it to Resource already)
   ESPluginInstance *shapeInst;          // +0x70
   TSShapeInstance::Thread *thread;      // +0x74
   bool  firing;                         // +0x78
   float lastTime;                       // +0x7c
   float nextFireTime;                   // +0x80
   float cooldownTime;                   // +0x84
   Resource<TS::Shape> flashRes;         // +0x88 (resource; H-035: was TSShape *; 0x497a78 stores the rm->load result here, the swapped Weapon_z2.cpp casts it)
   bool  flashActive;                    // +0x8c
   bool  flashInSet;                     // +0x8d
   float flashDuration;                  // +0x90
   float flashEndTime;                   // +0x94
   bool  flashFlag98;                    // +0x98
   bool  flashFlag99;                    // +0x99
   int   unk9c;                          // +0x9c
   char  light[0x18c - 0xa0];            // +0xa0 a light object (constructor 0x60984c; fields +0xa4, +0xe4..+0xf0, +0x124 set by vfunc_23)
   float projSpeed;                      // +0x18c
   bool  flag190;                        // +0x190
   char  pad191[3];
   ProjectileData *projData;             // +0x194 (projectile definition)
   const char *tagString;                // +0x198
   bool  flag19c;                        // +0x19c
   char  pad19d[3];
   int   ammo;                           // +0x1a0
   int   maxAmmo;                        // +0x1a4 (WeaponData::maxAmmo times the multiplier; was ammoPerShot; was ammoMax in vehicle_p.h, veh9:
                                         //  the trigger event adds a fraction of it)
   float charge;                         // +0x1a8 (was int ammo1a8 in vehicle_p.h, veh4 GUESS 0.2: cleared together with the ammunition)
   float chargeFraction;                 // +0x1ac
   int   pending1b0;                     // +0x1b0
   Point3F pendingTarget;                // +0x1b4
   Point3F *pendingTargetPtr;            // +0x1c0
   int   pendingSpeed;                   // +0x1c4 (int: retail copies the int argument of fire() bitwise; was float; name a GUESS)
   int   pending1c8;                     // +0x1c8
   WeaponEffectList *effects;            // +0x1cc (WeaponEffectList, owned by the array)
   fxRenderImage image;                  // +0x1d0 (the muzzle flash)
   Weapon(int id);                       // 0x498188
   virtual ~Weapon();                    // 0x4982f4
   virtual bool processEvent(const SimEvent *);          // 0x497964
   virtual bool processQuery(SimQuery *);                // 0x49797c
   virtual bool onAdd();                                 // 0x49813c
   virtual void onRemove();                              // 0x49815c
   virtual void loadShape();                             // 0x497d98 (vtable slot 23)
   virtual void unloadShape();                           // 0x498080 (vtable slot 24)
   bool  handleMessage(const SimEvent *);                // 0x497958
   void  loadFlashShape(const char *name, TSShapeInstance **shape, TSShapeInstance::Thread **thread);   // 0x497a78 (H-035; GUESS 0.2; was declared only in code/Weapon_z.h; DropPod::loadShape is the sibling)
   void  setFlag65();                                    // 0x497d78
   bool  noProjectileFlag();                             // 0x497d80
   float getChargeFraction();                            // 0x4983d0
   // inline in the headers (the retail code of 0x4952d4 and 0x495354 shows the tests inlined, with the redundant inner test)
   // 2026-12-04 (recon/program/tools_canfire/grid.py): the && form gives retail's join (xor edx,edx / jmp / mov edx,1 / test dl,dl) in
   // canFire 0x4952d4 (SAME-SHAPE); was `bool r; if (!ready || time < nextFireTime) r = false; else r = true; return r;` (78.7%)
   bool  isReady() { return ready && manager->getCurrentTime() >= nextFireTime; }
   bool  usesCooldown() { return data->hasCooldown; }
   bool  usesReactor() { return data->useAmmo == 0; }
   // the form of vehicle_p.h's copy (W-060 merge): retail 0x47c6f4 (vehicle_p2a, swapped) shows the test first, the elapsed time after it;
   // was data->cooldownDone(manager->getCurrentTime() - cooldownTime) here, with no swapped user
   bool  cooldownReady()
   {
      return data->hasCooldown ? (data->cooldownTime <= manager->getCurrentTime() - cooldownTime) : false;
   }
   void  setNextFireTime(float t) { nextFireTime = t; }   // GUESS name (an inline in retail: the value goes through a stack temporary; vehicle_p2a)
   void  stampCooldown() { cooldownTime = manager->getCurrentTime(); }
   void  setMount(WeaponMount *m);       // 0x497d4c
   void  setNoShape();                   // 0x497d70
   void  setEffectList(WeaponEffectList *l);   // 0x49a1b4
   void  update();                       // 0x498494
   bool  canTrigger();                   // 0x498540
   bool  trigger();                      // 0x498618
   bool  forceTrigger();                 // 0x498768
   bool  fire(int target, Point3F *pos, int arg4, int arg5);   // 0x498914 (GUESS signature)
   void  setOwner(int id);               // 0x49841c
   void  attachToReactor(void *reactor); // 0x498420
   void  detachFromReactor(void *reactor);   // 0x498464
   void  fireDelayed();                  // 0x498a70 (weaponArray_p12; was the free function weaponFireDelayed(Weapon *); GUESS name 0.3)
   void  fireProjectile(int index);      // 0x498b54
   bool  renderQuery(SimQuery *q);       // 0x497b2c (GUESS name 0.3)
   float getReloadTime();                // 0x499ff4
   TMat3F *getMountTransform();          // 0x49a000
   bool  sub_499204(Vehicle *v, Obj604 *target, Point3F *out, float time, int part);   // 0x499204 (veh3 GUESS 0.2: finds an aim point on the target
                                         //  for the mount; H-059 (vehw9, 2026-12-05): `int zero` is the float `time` (0x470894 pushes the ping time in seconds, 0x47bd10 a literal 0; GUESS 0.3).
                                         //  TWO-NAMES: simGuiHudAimRet's own stand-in aimPoint(Vehicle *, Obj604 *, int, float, Point3F *) and vehicle_w9_p.h's AimWeapon9::aimPoint are this function)
};

// One weapon hard point of a vehicle (0x138 bytes, stride of WeaponArray::mounts). Name is a GUESS (0.4: retail names the
// functions 0x4983d0-0x498494 WeaponMount::..., but those are Weapon members; the mount struct is not in RTTI, it has no virtual).
class WeaponMount
{
public:
   char  name[0x20];                     // +0x00 node name copied from MountInfo (or "head0")
   int   node;                           // +0x20 node index in the vehicle shape (-1: none; was nodeIdx in vehicle_p.h, veh7)
   MountInfo *info;                      // +0x24
   bool  dirty;                          // +0x28 the transform must be recomputed
   TMat3F fixed;                         // +0x2c (identity, never read in this file)
   TMat3F aimMat;                        // +0x60 rotation set by aim
   TMat3F world;                         // +0x94 transform used by getTransform
   Weapon *weapon;                       // +0xc8
   TSShapeInstance *shapeInst;           // +0xcc the vehicle's shape instance
   WeaponCollisionImage image;           // +0xd0 (the transform of the image is +0xe0)
   WeaponMount();                        // 0x495058
   void  setShape(TSShapeInstance *s);   // 0x4943d0
   void  update();                       // 0x4943ec
   void  aim(float *angles, TMat3F *base, char force);   // 0x494408
   EulerF getBaseRotation();             // 0x494dd0
   TMat3F getLocalTransform();           // 0x494e34
   TMat3F *getTransform();               // 0x494ee0
   bool  setWeapon(Weapon *w, Weapon **old);   // 0x495174
   unsigned char getWeaponId();          // 0x49526c
   void  setInfo(MountInfo *i);          // 0x495280
};

// The list of weapons a client shows effects for (+0xf4 of the array, 0x44 bytes; its destructor 0x49a670 and the functions
// 0x49a1b4, 0x49a1e4, 0x49a5f0, 0x49a618 are in the file after this one). Inline constructor as in 0x497230. GUESS (0.3).
class WeaponEffectList
{
public:
   SimManager *manager;                  // +0x00 (set by init 0x49a1e4)
   Vector<Weapon *> weapons;             // +0x04
   float calm;                           // +0x14 (init's argument; GUESS 0.3)
   float jitter[4];                      // +0x18 (four random offsets; GUESS 0.3)
   float drift[4];                       // +0x28 (four velocities; GUESS 0.3)
   float nextTime;                       // +0x38 (-1.0 in init; GUESS 0.3)
   float lastTime;                       // +0x3c (-1.0 in init; GUESS 0.3)
   bool  destroying;                     // +0x40
   WeaponEffectList() { destroying = false; }
   ~WeaponEffectList();                  // 0x49a670
   void  init(SimManager *m, float arg);   // 0x49a1e4
   void  update();                       // 0x49a310 (GUESS name)
   void  remove(Weapon *w);              // 0x49a618 (GUESS name)
};

// The 0x50-byte entry the array adds to the HUD list at +0xec (0x495684). GUESS (0.2): fields at their offsets.
class WeaponHudItem
{
public:
   int   type;                           // +0x00 (0x36: weapon with a shape, 0x44: without)
   int   slot;                           // +0x04 (mount index + 0x38)
   int   unk08;                          // +0x08
   int   id;                             // +0x0c (MountInfo::id)
   int   unk10;                          // +0x10
   int   weaponType;                     // +0x14 (WeaponData::longNameTag)
   float valueA;                         // +0x18
   float valueB;                         // +0x1c
   bool  flag20;                         // +0x20
   bool  flag21;                         // +0x21
   int   unk24;                          // +0x24
   int   unk28;                          // +0x28
   int   unk2c;                          // +0x2c
   int   unk30;                          // +0x30
   int   unk34;                          // +0x34
   int   unk38;                          // +0x38
   int   unk3c;                          // +0x3c
   VectorPtr<void *> list;               // +0x40 (its template code is Vector<void*>'s, 0x402558)
   WeaponHudItem()
   {
      unk28 = -1; flag20 = false; valueB = 0; unk34 = 0; unk38 = 0; unk3c = 0; unk2c = -1; unk30 = -1; unk08 = 0; flag21 = false;
   }
};

// The event that puts a weapon on a mount (type 0x44a; retail RTTI: WeaponArrayMountEvent 40 B, base SimEvent, read/write/unpack in
// the next file part). Only the fields; weaponType 0 takes the weapon off.
// retail 1.000 (vtable 0x6b90e8, 2026-11-22): the class overrides getClass, read, write, pack and unpack (the functions are in the
// Weapon file, 0x49a00c-0x49a1b4), so the 1999 declaration had DECLARE_PERSISTENT and the four out of line, as ESDestroyEvent.
class WeaponArrayMountEvent : public SimEvent
{
public:
   int   mount;                          // +0x20
   int   weaponType;                     // +0x24
   // inline default ctor (155th R24): retail Flyer::processEvent 0x437b6c and Tank's expand it (type 0x44a, flags bits 1 and 8);
   // the same as tank_p.h:364 and herc_qa.cpp:19 (sources.py WeaponArrayMountEvent: recon only, no Tribes/fork/msvc hit).
   WeaponArrayMountEvent() { type = 0x44a; flags.set(1); flags.set(8); }
   DECLARE_PERSISTENT(WeaponArrayMountEvent);                             // slot 5 getClass, retail 0x49a00c
   Persistent::Base::Error read(StreamIO &sio, int version, int user);    // slot 0, retail 0x49a014
   Persistent::Base::Error write(StreamIO &sio, int version, int user);   // slot 1, retail 0x49a070
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream);     // slot 6, retail 0x49a170
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream);   // slot 7, retail 0x49a0d8
};

// The query that sets a weapon on a mount (type 0x492); the old weapon comes back in `old`.
struct WeaponSetQuery : public SimQuery
{
   int      mount;                       // +4
   Weapon  *weapon;                      // +8
   Weapon  *old;                         // +0xc
};

typedef char Weapon_size_check[sizeof(Weapon) == 0x260 ? 1 : -1];                             // RTTI 608 B
typedef char WeaponMount_size_check[sizeof(WeaponMount) == 0x138 ? 1 : -1];                    // the mounts stride
typedef char WeaponCollisionImage_size_check[sizeof(WeaponCollisionImage) == 104 ? 1 : -1];    // RTTI 104 B

extern bool         weaponFlashesInSet;  // 0x6c785c (GUESS 0.2: the muzzle flash joins set 0xe)
extern int          weaponDataCount;     // 0x7208c0 (the number of weapon definitions)
extern WeaponData **weaponDataList;      // 0x7208cc
extern int          inspectCounts[];     // 0x720494 (the list sizes inspectWrite stored, read back by inspectRead; GUESS 0.3)

// A count and up to 12 weapon ids, one per mount (13 bytes; copied as a struct in retail: rep movsd + movsb). GUESS name (0.4).
struct WeaponList
{
   unsigned char count;                  // +0
   unsigned char ids[12];                // +1
};

// The weapon array of a vehicle (retail RTTI: WeaponArray 268 B, base SimSet@0, vtable 0x6c77c8 with 25 slots). Layout from the
// constructor 0x496204 and the functions that read fields. Names GUESSES (0.3-0.5).
class WeaponArray : public SimSet
{
public:
   Vector<WeaponMount> mounts;           // +0x60
   WeaponGroup groups[4];                // +0x70 (three user groups and a fourth, "all", set to mode 2 by configure)
   int   curGroup;                       // +0xe0
   unsigned char firedMask;              // +0xe4 mounts fired since the last send (12 bits)
   bool  flagE5;                         // +0xe5
   bool  isClient;                       // +0xe6
   bool  flagE7;                         // +0xe7 (the first selection was made)
   int   ownerId;                        // +0xe8
   void *hud;                            // +0xec (HUD list object; null on a server)
   void *reactor;                        // +0xf0
   WeaponEffectList *effects;            // +0xf4
   int   multiplier;                     // +0xf8
   bool  hasSel;                         // +0xfc (was char hasList in vehicle_p.h, veh4: a weapon id list is set)
   WeaponList sel;                       // +0xfd the selection (count and up to 12 weapon ids; was list in vehicle_p.h)
   WeaponArray();                        // 0x496204
   ~WeaponArray();                       // 0x4962a0
   virtual bool processEvent(const SimEvent *);          // 0x496368
   virtual bool processQuery(SimQuery *);                // 0x496434
   virtual void inspectRead(Inspect *);                  // 0x4969d4
   virtual void inspectWrite(Inspect *);                 // 0x496ad0
   virtual void onRemove();                              // 0x496330
   virtual void removeObject(SimObject *);               // 0x4962f0
   WeaponGroup *getGroup(int i);                         // 0x4965e8
   Weapon *getWeapon(int i) { if (i < mounts.size()) return mounts[i].weapon; return 0; }   // inline (0x496c94 and others)
   bool  canFire(int i);                                 // 0x4952d4
   bool  groupReady();                                   // 0x495328
   // 0x495354; argument order from retail (2026-11-24): stack arguments go left to right (the exact vehicle_p2a call
   //  fire(i, this, &target, unk604, 2) and Turret::fireStep 0x4464ce push target, object, 2); a vehicle, p the aim point,
   //  c the object (cleared on cooldown), b the mode. Same order as vehicle_p.h (types are guesses).
   bool  fire(int i, int a, Point3F *p, int c, int b);
   bool  trigger(int i, char force);                     // 0x49545c
   bool  forceTrigger(int i);                            // 0x495520
   void  fireGroup(char force);                          // 0x49557c
   void  addToHud(int i, Weapon *w);                     // 0x495684
   void  applyList(WeaponList *list);                  // 0x495794
   void  getList(WeaponList *out);                    // 0x495af0
   int   getCount();                                     // 0x495b28
   void  writeAmmo(BitStream *s);                        // 0x495b2c
   void  readAmmo(BitStream *s);                         // 0x495bac
   float getTotalMass();                                 // 0x495c58
   float getTotalCombatValue();                                 // 0x495cf0
   int   getMaxTechLevel();                                   // 0x495d88
   void  readSelection(StreamIO *s);                     // 0x495e48
   void  writeSelection(StreamIO *s);                    // 0x495e94
   void  writeIds(BitStream *s);                         // 0x495f30
   void  readIds(BitStream *s);                          // 0x495f6c
   void  clearAll();              // 0x495fc8
   bool  setWeaponAt(int i, Weapon *w, Weapon **old);    // 0x496000
   void  aimAll(float *angles, TMat3F *base, char force);   // 0x496128
   void  updateAll();                                    // 0x496168
   void  setupClient(TSShapeInstance *shape, void *hud, int owner, void *reactor);   // 0x496190
   void  setSelection(WeaponList *src);               // 0x496284
   void  configure(void *list);                          // 0x4964f4 (was sub_4964f4(void *) in vehicle_p.h, tank3: the definition's list at +0x128,
         // a Vector<MountInfo>). void * on purpose (W-060, 131st): BC5 instantiates Vector<MountInfo>'s ctor/dtor in EVERY includer
         // of a declaration with a Vector<MountInfo>& parameter; vehsys40da9c then placed them at 0x40dcf0 (retail ~Vector<ComponentDefinition>,
         // DatPlugin_p2 unresolved). Retail shows no such copy in the vehicle files (the nearest, Vector<HardPoint> RTTI, is first at 0x497760).
   Weapon *getCurrentWeapon();                           // 0x4965f8
   void  updateGroupTime();                              // 0x49662c
   void  setCurrentMode(int m);                          // 0x4966fc
   int   getCurrentMode();                               // 0x496714
   void  prevInGroup();                                  // 0x496724
   void  nextInGroup();                                  // 0x496774
   void  selectInitial();                                // 0x4967e0
   int   selectBest(char allowCooldown);                 // 0x496870
   void  resetCooldowns();                               // 0x496c94
   bool  anyCooldownReady();                             // 0x496ce4
   void  writeFiredMask(BitStream *s);                   // 0x496ef8
   void  readFiredMask(BitStream *s);                    // 0x496f2c
   void  command(int id, float arg);     // 0x496f88 (was (int, int unused, float) here: the retail callers (vehicle_m3)
                                         //  load no ecx, as vehicle_p.h's copy declared it; W-060 merge 2026-11-30)
   void  removeAt(int i);                   // 0x49720c
   void  updateEffects(float arg);       // 0x497230 (was (int, int, float) here: the retail callers (vehicle_p2h) load no edx/ecx, as
                                         //  vehicle_p.h's copy declared it; W-060 merge)
   float getMaxRange();                                  // 0x497310
   void  applyMultiplier(int m, Weapon *w);              // 0x49736c
   void  removeMultiplier(Weapon *w);                    // 0x4973b0
   bool  setMultiplier(int m);                           // 0x4973fc (was char sub_4973fc(int mult) in vehicle_p.h, veh4: true when it changed)
};

typedef char WeaponArray_size_check[sizeof(WeaponArray) == 268 ? 1 : -1];                    // RTTI 268 B

#endif
