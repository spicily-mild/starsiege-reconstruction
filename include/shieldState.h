// Reconstruction (retail 1.000), Starsiege-only: ShieldState, the shield block embedded in Vehicle at +0xa04 (private header of
// shieldState.cpp; nothing else includes it). Every class, member and function name is a GUESS (confidence 0.3-0.5; the two names
// ShieldState::onAction and ShieldState::predictAction come from the scripting project's table code_analysis_names_retail.csv
// (0.55-0.65), the member names from the shield actions IDACTION_SHIELD..SHIELD_ROTATION_SET 0x7a148-0x7a14d that onAction
// dispatches). No RTTI row exists for ShieldState (no virtuals): it is a plain 0x60-byte object, the constructor 0x465474
// zero-fills / sets exactly the fields listed here and the last member written is +0x5c.
//
// Layout (retail evidence: the constructor 0x465474, the users 0x465500-0x466f1c and the caller offsets in vehicle_p.h, whose
// Sub0a04 is this object seen from Vehicle: +0x60 and up there belong to the SENSOR block that follows it in Vehicle, not here):
//   +0x00 ShieldDefinition *def    the definition found by id in the list 0x71f434 (initialise 0x466b74); +0xb4 capacity
//   +0x04 ShieldModulatorState mod  {def, part, 1/part max}  (inline constructor in 0x465474: two zero stores)  size 0xc
//   +0x10 ShieldAmplifierState amp  same shape                                                                  size 0xc
//   +0x1c float rotation           heading of the shield focus, radians 0..2pi (setRotation wraps it)
//   +0x20 float level              charge left (0 .. capacity)
//   +0x24 float focusB  +0x28 float focusA   +0x2c float focusScale = 4 / ((1 + focusB) * (1 - focusA)) (setFocusParams 0x465738)
//   +0x30 bool active   +0x31 bool tracking   +0x32 bool full (level > 0.9 * capacity)   +0x33 bool justSwitched
//   +0x34 IntRef *target  (tracked object, pointer to a reference)   +0x38 void *effect (the looping effect started by setActive)
//   +0x3c bool dirtyLevel  +0x3d bool dirtyFocus  +0x3e bool dirtyRotation  +0x3f bool wantActive  +0x40 bool wantTracking
//   +0x41 bool pendingFocus  +0x42 bool pendingRotation  (the client-predicted action state, predictAction)
//   +0x44 float predFocusSet  +0x48 float predFocusAdj  +0x4c float predRotSet  +0x50 float predRotAdj
//   +0x54 ShieldPart *part  (the shield generator part: +0x18 maximum, +0x1c current, +0x20 byte = disabled)
//   +0x58 float partScale = 1 / part->maximum (0 when the maximum is <= 0.0)  +0x5c float lastPartValue
// Total 0x60.
#ifndef _SHIELDSTATE_H_
#define _SHIELDSTATE_H_

#include <simbase.h>
#include <simAction.h>
#include <m_base.h>
#include <m_point.h>
#include <m_quat.h>
#include <m_euler.h>
#include <m_dot.h>
#include <m_mul.h>
#include <m_mat3.h>
#include <bitstream.h>

struct IntRef { int *p; };               // as vehicle_p.h (a reference cell: pointer to the object pointer)

// the shield actions (retail action ids; names from the scripting project, GUESS 0.6)
enum ShieldAction
{
   IDACTION_SHIELD = 0x7a148, IDACTION_SHIELD_TRACK = 0x7a149, IDACTION_SHIELD_FOCUS_ADJ = 0x7a14a,
   IDACTION_SHIELD_FOCUS_SET = 0x7a14b, IDACTION_SHIELD_ROTATION_ADJ = 0x7a14c, IDACTION_SHIELD_ROTATION_SET = 0x7a14d
};
struct DamageHit;                        // esDamage.h (the hit record); the fields used here are in ShieldHit below

// the registry at +0x38 (0x54ce24 adds {&level, &flag, resource, value}, 0x54cea4 removes by key; GUESS 0.2)
class ShieldEffectList
{
public:
   void add(float *key, bool *flag, float value, float resource);   // 0x54ce24
   void remove(float *key);                                         // 0x54cea4
};

// the generator part of the shield (retail: what +0x54 points at; GUESS names)
struct ShieldPart
{
   char pad00[0x18];
   float maximum;                        // +0x18
   float current;                        // +0x1c
   bool disabled;                        // +0x20
};

// The definitions (retail 1.000 allocates them in the three find-or-create functions 0x466bf8 / 0x466cf8 / 0x466e3c: new(0xc4) and
// new(0xb8) twice, an inline constructor that stores only the bytes +0x24 = 0 and +0xb0 = 1, no vtable store). The names are the
// 1.004 RTTI names (ShieldDefinition 204 B, ShieldModulatorDefinition 192 B, ShieldAmplifierDefinition 192 B, base
// MountableDefinition: 1.004 gained a vtable, +8 B each); the retail sizes 0xc4 / 0xb8 / 0xb8 are the 1.004 sizes minus 8.
struct MountableDefinition
{
   int id;                               // +0 (what the lists are searched by)
   char pad04[0x24 - 4];
   char f24;                             // +0x24 (the constructor stores 0)
   char pad25[0xb0 - 0x25];
   char fb0;                             // +0xb0 (the constructor stores 1)
   char padb1[0xb4 - 0xb1];
   MountableDefinition() { f24 = 0; fb0 = 1; }
};
struct ShieldDefinition : MountableDefinition      // 0xc4
{
   float f0b4;                           // +0xb4 capacity
   float f0b8;                           // +0xb8 (handed to the effect list add, 0x54ce24, as its last argument)
   float f0bc;                           // +0xbc recharge divisor
   float f0c0;                           // +0xc0 strength
};
struct ShieldModulatorDefinition : MountableDefinition { float f0b4; };   // 0xb8
struct ShieldAmplifierDefinition : MountableDefinition { float f0b4; };   // 0xb8
ShieldDefinition *findShieldDefinition(int id);                     // 0x466bf8 (finds by id or creates and appends)
ShieldModulatorDefinition *findShieldModulatorDefinition(int id);   // 0x466cf8
ShieldAmplifierDefinition *findShieldAmplifierDefinition(int id);   // 0x466e3c
struct ShieldComponentPart { char pad00[0x18]; float maximum; float current; };   // the part the modulator/amplifier reads (+0x18, +0x1c)

struct ShieldModulatorState                // vehicle +0xa08 (C04 in vehicle_p.h)
{
   ShieldModulatorDefinition *def;
   ShieldComponentPart *part;
   float scale;
   ShieldModulatorState(ShieldModulatorDefinition *d = 0, ShieldComponentPart *p = 0) { def = d; part = p; }
   float power() { if (part) return part->current * scale; return 0.0f; }   // inline in retail (GUESS name 0.2)
   void initialise(int id, ShieldComponentPart *p);   // 0x466c84
};

struct ShieldAmplifierState                // vehicle +0xa14 (C10 in vehicle_p.h)
{
   ShieldAmplifierDefinition *def;
   ShieldComponentPart *part;
   float scale;
   ShieldAmplifierState(ShieldAmplifierDefinition *d = 0, ShieldComponentPart *p = 0) { def = d; part = p; }
   float factor();                         // 0x466d84
   void initialise(int id, ShieldComponentPart *p);   // 0x466dc8
};

// the 16-byte record exchanged between packRecord, writeRecord, readRecord and applyRecord (GUESS names; PackBuf in vehicle_p.h)
struct ShieldUpdate
{
   bool wantActive;                        // +0
   bool wantTracking;                      // +1
   bool hasFocus;                          // +2
   bool hasRotation;                       // +3
   bool focusSigned;                       // +4
   bool rotationSigned;                    // +5
   int focus;                              // +8
   int rotation;                           // +0xc
   void write(BitStream *stream, int focusBits, int levelBits, int rotationBits);   // 0x466950
   void read(BitStream *stream, int focusBits, int levelBits, int rotationBits);    // 0x4669cc
};

// the fields of the hit record used by absorb / hit (esDamage.h's DamageHit: +0x24 is its pad24)
struct ShieldHitTarget { char pad00[0x14]; int itemCount; };
struct ShieldHit
{
   char pad00[0x20];
   ShieldHitTarget *target;               // +0x20
   float amount;                          // +0x24
   int kind;                              // +0x28
   int count;                             // +0x2c
   Point3F position;                      // +0x30
};

class ShieldState
{
public:
   ShieldDefinition *def;                 // +0
   ShieldModulatorState mod;              // +4
   ShieldAmplifierState amp;              // +0x10
   float rotation;                        // +0x1c
   float level;                           // +0x20
   float focusB;                          // +0x24
   float focusA;                          // +0x28
   float focusScale;                      // +0x2c
   bool active;                           // +0x30
   bool tracking;                         // +0x31
   bool full;                             // +0x32
   bool justSwitched;                     // +0x33
   IntRef *target;                        // +0x34
   ShieldEffectList *effect;              // +0x38
   bool dirtyLevel;                       // +0x3c
   bool dirtyFocus;                       // +0x3d
   bool dirtyRotation;                    // +0x3e
   bool wantActive;                       // +0x3f
   bool wantTracking;                     // +0x40
   bool pendingFocus;                     // +0x41
   bool pendingRotation;                  // +0x42
   float predFocusSet;                    // +0x44
   float predFocusAdj;                    // +0x48
   float predRotSet;                      // +0x4c
   float predRotAdj;                      // +0x50
   ShieldPart *part;                      // +0x54
   float partScale;                       // +0x58
   float lastPartValue;                   // +0x5c

   ShieldDefinition *getDefinition() { return def; }
   ShieldState();                                              // 0x465474
   void setRotation(float angle);                              // 0x465500
   void adjustRotation(float delta);                           // 0x465548
   float getRotation();                                        // 0x465560
   void aimAt(Point2F *dir);                                   // 0x465564
   void getAimVector(Point2F *out);                            // 0x465630
   float getLevelFraction();                                   // 0x46565c
   float getCapacity();                                        // 0x4656d4
   void setLevel(float v);                                     // 0x465704
   void setFocusParams(float b, float a);                      // 0x465738
   void getFocusParams(float *b, float *a);                    // 0x465774 (a function start the function list misses)
   void setFocusStep(int step, int steps);                     // 0x465784
   int focusStep(int steps);                                   // 0x4657bc
   void adjustFocusStep(int delta, int steps);                 // 0x4657f4
   void setFocus(float t);                                     // 0x465818
   float getFocus();                                           // 0x465840
   void adjustFocus(float delta);                              // 0x465850
   float hit(ShieldHit *h, TMat3F *xf);                         // 0x4658a4
   float absorb(ShieldHit *h, float factor);                   // 0x465bf0
   void attach(ShieldEffectList *effectList, IntRef *targetRef);           // 0x465dd0
   void setActive(bool on);                                    // 0x465dd8
   void tick(TMat3F *xf, float dt);                            // 0x465e34
   void onAction(const SimActionEvent *ev, bool server);                 // 0x466168
   void predictAction(const SimActionEvent *ev);                         // 0x466178
   void applyAction(const SimActionEvent *ev);                           // 0x466238
   void pack(BitStream *s, int focusBits, int levelBits, int rotationBits);     // 0x4662f8
   void unpack(BitStream *s, int focusBits, int levelBits, int rotationBits);   // 0x466438
   void packRecord(ShieldUpdate *out, int focusBits, int levelBits, int rotationBits);   // 0x466680
   void applyRecord(ShieldUpdate *rec, int focusBits, int levelBits, int rotationBits);   // 0x466800
   void initialise(int id, ShieldPart *p);                     // 0x466b74
};

#endif
