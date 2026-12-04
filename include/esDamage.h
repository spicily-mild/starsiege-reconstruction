// Reconstruction (retail 1.000), Starsiege-only: Damage and ESDamage (a vehicle's damage model: parts with armor and health).
// File names esDamage.h / esDamage.cpp and every member and function name are GUESSES (confidence 0.3); the class names come from retail
// RTTI (verified): Damage (180 B, vtable 0x6c5aec, 6 slots, no base), ESDamage (192 B, Damage base, vtable 0x6b9aa8, 9 slots),
// Damage::Component (80 B), Damage::CollisionImageProfile (Vector element, 8 B), VectorPtr<Damage::Component *>.
// Layout of Damage from the retail constructor 0x462f60 / destructor 0x462fd0 and the functions that use it:
//   +0x00 vtable   +0x04 bool   +0x05 bool   +0x06 bool needsLink   +0x07 bool changed
//   +0x08 Vector<CollisionImageProfile> profiles (16 B)   +0x18 VectorPtr<Component*> mainParts   +0x28 VectorPtr<Component*> parts
//   +0x38 VectorPtr<Component*> destroyed   +0x48 VectorPtr<Component*> repaired   +0x58 int changedCount
//   +0x5c bool lookupDirty   +0x5d signed char lookup[0x52]   +0xb0 DamageSink *sink   (total 0xb4)
// ESDamage adds +0xb4 int linkedParts, +0xb8 unsigned states, +0xbc int sendCount (total 0xc0).
// Component (80 B) from the constructor inline at 0x463538 and the users: see the struct.
#ifndef _ESDAMAGE_H_
#define _ESDAMAGE_H_

#include <simbase.h>
#include <ts_shape.h>
#include <bitstream.h>
#include <ts_material.h>

class SimManager;
class CMDConsole;

#include "randomGen_p.h"            // RandomGen (one declaration since 2026-11-28, W-042)
struct DamageSource;
// was DamageSource *sub_4487dc(int id) (stand-in, 2026-12-04)   // 0x4487dc (a lookup in a global table of profiles by id; GUESS). 154th R40b: this is Projectile::findDef (projectile_q1.cpp, swapped); the swapped callers call that name, this stand-in is left for the esDamage_p2 draft

// the owner object a profile points at: +0x70 is its shape (retail reads it at 0x462b94, 0x462d84)
struct DamageShapeOwner
{
   char pad[0x70];
   TS::Shape *shape;                  // +0x70
   char pad74[0x170 - 0x74];
   int materialBase;                  // +0x170
   char pad174[0x184 - 0x174];
   TS::Material *materials;           // +0x184
   char pad188[0x194 - 0x188];
   bool materialsDirty;               // +0x194
};

// the object that takes the absorbed damage: the armor object at Vehicle +0xaa8, declared once as ArmorState in mountable_p.h (vehicle_p.h C44
// is the same class; run vehsys40d5, 2026-11-29). Was class DamageSink { int ready; void sub_40d7ec(...); } here: `ready` is ArmorState::rec,
// sub_40d7ec returns a float.
#include "mountable_p.h"
typedef ArmorState DamageSink;   // placeholder name

// the weapon / source profile of a hit: id at +0, armor factors at +0x144.., +0x158, +0x160 (read at 0x4625e8)
struct DamageSource
{
   int id;
   char pad4[0x144 - 4];
   float f144, f148, f14c, f150;
   char pad154[0x158 - 0x154];
   float f158;
   char pad15c[0x160 - 0x15c];
   float f160;
};

// the hit report the collision code passes (0x462b94 / 0x462d84): +0x20 the target, +0x28 a kind, +0x2c a count
struct DamageHitTarget
{
   char pad[0xc];
   int key;                     // +0x0c
   char pad10[4];
   int itemCount;               // +0x14
   char pad18[4];
   struct Item { char pad[0x28]; int node; } *items;   // +0x1c, stride 0x2c (the item is 0x2c bytes in retail; only the node is read)
};
struct DamageHit
{
   char pad[0x20];
   DamageHitTarget *target;
   char pad24[4];
   int kind;                    // +0x28
   int count;                   // +0x2c
};

class Damage
{
public:
   struct Component;

   // a link from a part to the part it protects / is armored by (12 B; GUESS)
   struct Link
   {
      Component *target;
      float amount;
      float limit;
      Link() { amount = 0; }     // retail 0x463538 zeroes +4 only
   };

   struct Component
   {
      int kind;                  // +0x00 (the part's class, < 0x37 for a main part, 0x40 for armor)
      int id;                    // +0x04
      int field8;                // +0x08
      int linkedId;              // +0x0c (id of the part it is linked to, -1)
      int linkedIndex;           // +0x10 (index into parts, -1)
      int tag;                   // +0x14 (a tag id; 0x49d80 compared at 0x462954)
      float maxHealth;           // +0x18
      float health;              // +0x1c
      bool destroyed;            // +0x20
      bool changed;              // +0x21
      int key;                   // +0x24
      int profileIndex;          // +0x28
      int node;                  // +0x2c
      int material;              // +0x30
      int counter;               // +0x34
      float factor;              // +0x38
      Link *primary;             // +0x3c
      VectorPtr<Link *> links;   // +0x40
      Component()
      {
         profileIndex = -1; destroyed = false; health = 0; counter = 0; factor = 0; primary = 0;  // links, factor...
         node = -1; material = -1; field8 = 0; changed = false;
      }
   };

   struct CollisionImageProfile
   {
      int key;
      DamageShapeOwner *owner;
      CollisionImageProfile(int k, DamageShapeOwner *o) { key = k; owner = o; }
      CollisionImageProfile() {}
   };

protected:
   bool flag4, flag5;
   bool needsLink;
   bool changed;
   Vector<CollisionImageProfile> profiles;
   VectorPtr<Component *> mainParts;
   VectorPtr<Component *> parts;
   VectorPtr<Component *> destroyedParts;
   VectorPtr<Component *> repairedParts;
   int changedCount;
   bool lookupDirty;
   signed char lookup[0x52];
   DamageSink *sink;

public:
   Damage();
   ~Damage();
   virtual void resolve();                                                   // slot 0, 0x462478
   virtual void onAdd(Component *) = 0;                                      // slot 1 (retail: pure, 0x46516c)
   // slot 2, 0x4625e8. Parameter order (filec40eec8, 2026-11-29): __fastcall puts this/c/src in eax/edx/ecx and pushes the rest left to
   // right; the callee reads the float at [ebp+0x10] (0x462604) and 0x40eedc pushes (amount, 0, 1): amount is the first stack argument
   virtual void damage(Component *, DamageSource *, float amount, int kind, int count);
   virtual void repair(Component *, float *amount, bool);                    // slot 3, 0x462954
   // slot 4, 0x462b4c: two arguments (vehsys40d5: the caller 0x40d570 loads only edx and pushes the float; ecx holds the vtable); was
   // (Component *, DamageSource *, float): the callee is the same code, it never read ecx
   virtual void transfer(Component *, float amount);
   virtual void destroy(Component *);                                        // slot 5, 0x4624e0

   VectorPtr<Component *> &mainList() { return mainParts; }   // inline accessor (request vehsys40d5: 0x40d570 reads the main parts; no retail out-of-line copy known)
   Component *getPart(int id);                       // 0x462398
   bool hasPart(int id);                             // 0x462348
   void collectMainIds(Vector<int> *out);            // 0x4622f8
   void collectIds(int lo, int hi, Vector<int> *out);   // 0x4623f8
   float getHealthFraction(int id);                  // 0x4622dc
   void addProfile(int key, DamageShapeOwner *owner);   // 0x462f20
   bool applyHit(DamageHit *hit, int key, float amount);          // 0x462b94
   int findPart(DamageHit *hit, int key);            // 0x462d84
   // 0x462e44 (R35, 154th): retail reads edx = flag (saved to [ebp-1]) and the float at [ebp+8]; ecx is never read, so there is no
   // middle argument (was `int unused`; the callee bytes are the same, ecx is simply not loaded by the callers)
   bool adjustAll(bool flag, float amount);
   // the Vehicle code clears the destroyed list itself (retail `mov dword ptr [edi+0x26c],0` = Vehicle +0x234 damage, +0x38
   // destroyedParts, Vector count at +0): an inline accessor, name a GUESS (0.2; sources.py adjustAll/destroyedParts: recon only)
   void clearDestroyed() { destroyedParts.clear(); }
   void removePart(int id);                          // 0x463164
   void addPart(Component *);                        // 0x463460
   // 0x463538. Parameter order (155th R18, from esDamage_rk.h/rk1, wf_damage 153rd): Borland __fastcall pushes the stack arguments
   // left to right, so retail [ebp+8] is the last declared one; was (id, kind, field8, armorOf, health, tag). Names GUESS 0.3.
   Component *addPart(int id, int kind, int tag, float health, int armorOf, int field8);
   void dump(CMDConsole *, SimManager *);            // 0x463648
   void dumpContains(CMDConsole *, SimManager *);    // 0x46375c
};

// a byte buffer of part health values (GUESS 0.2; ctor 0x463904, destructor 0x4638dc)
struct DamageBytes
{
   // R26 (154th): retail ctor 0x463904 stores bl to [esi] and passes `xor eax,eax; mov al,bl` to new: the count is unsigned char and
   // new takes the stored count; the caller packBytes 0x4645c8 passes a whole int in edx. The ctor is out of line in retail
   // (called, not expanded): it is defined `inline` in esDamage.cpp (the guessed 1999 file; in recon: esDamage_p2.cpp) after its first use (packBytes), so Borland cannot expand it
   // (sources.py DamageBytes: recon only, no Tribes/fork/debug-build name)
   unsigned char count;
   char *bytes;
   DamageBytes(int n);
   ~DamageBytes() { delete[] bytes; }
};
// the part table a vehicle type gives ESDamage::build (stride 0x14) and its armor link table (stride 0xc); GUESS names
struct PartDef { int kind; int id; int linkedId; int tag; float health; };
struct LinkDef { int part; int armor; float factor; };

class ESDamage : public Damage
{
public:
   int linkedParts;
   unsigned states;
   int sendCount;

   void resolve();                                        // slot 0, 0x463aac
   void onAdd(Component *);                               // slot 1, 0x463920
   void destroy(Component *);                             // slot 5, 0x46397c
   // R25 (154th): fraction is a byte: retail 0x463d02 `test cl,cl` and the callers load cl (`mov cl, 0x3f`); taken from esDamage_q.h
   virtual void setHealth(Component *, unsigned char fraction);              // slot 6, 0x463cfc
   virtual void setHealthColor(Component *, unsigned char fraction, unsigned char other);   // slot 7, 0x463d68
   virtual void setStates(unsigned);                      // slot 8, 0x464710

   void build(bool a, bool b, Vector<LinkDef> *links, Vector<PartDef> *defs);   // 0x463b08
   void packUpdate(BitStream *);                          // 0x46409c
   DamageBytes packBytes();                               // 0x4645b0
   void unpackBytes(DamageBytes *);                       // 0x464630
   void unpackUpdate(BitStream *);                        // 0x4642ac
   void writeStates(BitStream *);                         // 0x4646d0
   void readStates(BitStream *);                          // 0x4646f0
   unsigned computeStates();                              // 0x4647e4
};

#endif
