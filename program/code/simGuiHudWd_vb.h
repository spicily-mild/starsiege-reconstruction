//------------------------------------------------------------------------------
// Reconstruction (retail 1.000), Starsiege-only. Private header of simGuiHud*.cpp (nothing else includes it): the layout of
// SimGui::HudBaseCtrl, SimGui::HudMtrCtrl and the HUD meter classes SimGui::HudMtrWeapDisplay, HudMtrDamage, HudMtrTarget
// and HudMtrIntDamage. Header and member names are GUESSES (confidence 0.3 unless noted); class names are retail RTTI (verified).
//
// Layout evidence (retail 1.000, RTTI rows of tables/rtti_classes_retail.csv, decompilation of the constructors):
//  Control (428 B, 0x1ac) -> ActiveCtrl (444 B, 0x1bc; Tribes layout) -> HudBaseCtrl (488 B, vtable 0x6dd4bc, 66 slots)
//   -> HudMtrCtrl (664 B, vtable 0x6ddf94, 82 slots, ctor 0x5137a4) -> the meters (vtables of 82 or 83 slots).
//  HudBaseCtrl (ctor 0x50c118): 0x1bc bool (1), 0x1c0/0x1c4 float 0.5, 0x1c8 bool, 0x1cc int (1; WeapDisplay indexes its two
//   DispConsts with it), 0x1d0 bool, 0x1e4 int (0); 0x1d4-0x1e0 not written by the constructor (padding here).
//  HudMtrCtrl (ctor 0x5137a4): 0x1e8 bool, 0x1e9 bool, 0x1ea bool (1), 0x1ec pointer (an object whose +0x204 holds a
//   structure with a count at +0x118 and +0x318 a pointer: the vehicle/player; WeapDisplay::onAdd walks it), 0x1fc int (0),
//   0x200 int (100), 0x204 int (0), 0x214 (0), 0x218 (1), 0x21c (0), 0x220 (1), 0x224 state int (0; 2 = pressed state of
//   WeapDisplay), 0x238 Vector<int> (the set ids the constructors push: 1, 0), 0x248 ResourceSet[2] (40 B each: four (tag,
//   Resource) pairs and a width/height pair preset to 100; RTTI SimGui::HudMtrCtrl::ResourceSet 40 B).
//  The vtable is HudBaseCtrl's 66 slots plus slots 66-81 (guessed names `hudSlotNN`), the second vtable (+0x6c) is
//  Responder's, with the compiler's this-adjusting thunks.
//------------------------------------------------------------------------------
#ifndef _SIMGUIHUD_H_
#define _SIMGUIHUD_H_

#include "simBase.h"
#include "persist.h"
#include "soundFX.h"
#include "inspect.h"
#include "simGuiActiveCtrl.h"
#include "simResource.h"
#include "simGuiTextWrap.h"
#include "tVector.h"
#include <g_bitmap.h>
#include "ts_RenderContext.h"   // HudMtrDamage::region (dmg1 run 2026-11-25)
#include "ts_camera.h"
#include <g_barray.h>
#include <g_font.h>

// The element type of the Vector setItems takes by value: retail has the type descriptor `Vector<Hud::MeterType>` (0x430a7c, referenced
// from the Tank file) and destroys setItems' copy with its own Vector dtor 0x50a204, apart from Vector<Int32>'s. Enumerators unknown (GUESS).
namespace Hud { enum MeterType { MeterTypeUnknown = 0 }; };

namespace SimGui
{

// Element type of HudMtrCtrl::setIds (placeholder name, GUESS 0.1, 61st session): a 4-byte type that is none of int, long,
// unsigned int, unsigned long (their Vector::resize instances lie earlier: 0x423338, 0x40d28c, 0x44617c, 0x4c5594) and not
// Hud::MeterType (the HUD dtors destroy setIds with 0x5146a4, not Vector<Hud::MeterType>'s 0x50a204). Its Vector dtor 0x5146a4
// and resize 0x5146f0 are first laid out in the HudMtr file (pinned in tools/communal_pins.txt). Every HUD ctor push_backs ids 2..9.
enum HudSetId { HudSetIdUnknown = 0 };

// What HudMtrCtrl::target points to (the player's vehicle; offsets from the retail code of the meters, names GUESSES 0.2).
// retail 0x419354 is called on a 8-byte element of the vector at +0x718 (a mount slot; the test it makes is not decoded).
struct HudMountSlot
{
   int a;
   int b;
   int isUsed();                 // 0x419354 (GUESS 0.2)
};
struct HudWeaponInfo { char pad118[0x118]; int mountCount; };               // +0x118 count of mounts
struct HudSystemInfo { char pad60[0x60]; int weaponCount; };                // +0x60
struct HudStatusList { int a, b, c, d; };   // opaque (0x234 of the vehicle, 16 bytes assumed)
void copyStatusIds(HudStatusList *src, Vector<Int32> *dst);   // 0x4622f8 (GUESS 0.2)
// was HudSystemEntry / findSystemEntry (GUESS 0.2 stand-ins, H-020): 0x462398 is Damage::getPart(int) and the row is Damage::Component (esDamage.h; +8 field8, +0x14 tag, +0x18 maxHealth, +0x1c health).
struct HudVehicle
{
   virtual void vslot0();
   virtual void vslot1();
   virtual void vslot2();
   virtual void vslot3();
   virtual void vslot4();
   virtual void vslot5();
   virtual void vslot6();
   virtual void vslot7();
   virtual void vslot8();
   // announce(int,int) 0x474d98 was a stand-in here: it is Vehicle::announce(int, const char *) of vehicle_p.h (vehicle_m1b/m5c); callers cast to Vehicle (H-020)
   virtual bool hasProperty(int *id);                                       // slot 9 (+0x24): the query the meters ask (ids 0x495, 0x496)
   char pad0[0x204 - 4];
   HudWeaponInfo *weapons;                                                    // +0x204
   char pad208[0x234 - 0x208];
   HudStatusList statusList;                                                  // +0x234 (IntDamage::updateLines reads it)
   char pad244[0x318 - 0x244];
   HudSystemInfo *systems;                                                    // +0x318
   char pad31c[0x514 - 0x31c];
   bool computerOn;                                                           // +0x514 (HudManager's computer-on state; HudMtrCtrl::hudSlot64/meterShow read it)
   char pad515[0x5d8 - 0x515];
   unsigned int statusFlags;                                                  // +0x5d8 (bit 10: the "system damaged" message was announced)
   bool wasAnnounced() { bool r = (statusFlags & 0x400) != 0; return r; }       // inline (GUESS 0.2; retail materialises the bool)
   char pad5dc[0x604 - 0x5dc];
   HudVehicle *targetShape;                                                    // +0x604 (HudMtrTarget::onPreRender)
   char pad608[0x610 - 0x608];
   const char *targetInt;                                                     // +0x610 (the name pointer)
   char pad614[0x63c - 0x614];
   bool damageChanged;                                                        // +0x63c
   char pad63d[0x718 - 0x63d];
   Vector<HudMountSlot> mounts;                                               // +0x718
   HudMountSlot *getMount(int i) { if (i < 0 || i >= mounts.size()) return 0; return &mounts[i]; }
};

class HudBaseCtrl : public ActiveCtrl
{
private:
   typedef ActiveCtrl Parent;
public:
   DECLARE_PERSISTENT(HudBaseCtrl);   // getClass 0x4c5cac (retail vtable slot 5: a TaggedClass stub in the block 0x4c5c04-0x4c5d44; 61st session)
   bool hudFlag1bc;            // 0x1bc (1)
   Point2F hudScale;           // 0x1c0 (0.5, 0.5; passed by value to slot 63 by WeapDisplay::onPreRender)
   bool hudFlag1c8;            // 0x1c8
   Int32 hudMode;              // 0x1cc (1)
   bool hudFlag1d0;            // 0x1d0
   Point2I dragStart;          // 0x1d4 (GUESS 0.3: mouse point where a drag began, onMouseDown 0x50c528; was padBase1d4, 66th)
   Point2F dragScale;          // 0x1dc (GUESS 0.3: hudScale when the drag began)
   Int32 hudInt1e4;            // 0x1e4

   HudBaseCtrl();
   virtual bool onAdd();
   virtual void onRemove();
   virtual void inspectRead(Inspect *insp);      // retail 0x50c850 (declared so a call names HudBaseCtrl::; W-019, 2026-11-25)
   virtual void inspectWrite(Inspect *insp);     // retail 0x50c8bc
   virtual Persistent::Base::Error read(StreamIO &sio, int a, int b);    // 0x50c7dc
   virtual Persistent::Base::Error write(StreamIO &sio, int a, int b);   // 0x50c780
   // Five overrides retail's HUD meter vtables hold (tgt1 blocker, 61st session; slots from vtable_check.py on HudMtrTarget 0x6dea2c,
   // names = the Control/ActiveCtrl virtuals of those slots in our headers; bodies not written yet, the parts call retail's):
   virtual void resize(const Point2I &newPosition, const Point2I &newExtent);  // slot 32, 0x50c4a8 (Control::resize, then hudCanvasLarge 0x508aa0)
   virtual Int32 getMouseCursorTag();            // slot 40, 0x50c708
   virtual void onMouseDown(const Event &event); // slot 54, 0x50c528 (globalToLocalCoord)
   virtual void onMouseUp(const Event &event);   // slot 55, 0x50c5a8 (ActiveCtrl::onMouseUp, Canvas::mouseUnlock)
   virtual void onMouseDragged(const Event &event);  // slot 56, 0x50c5dc
   virtual bool hudSlot62(Point2I);
   virtual void hudSlot63(Point2F);
   virtual void hudSlot64(bool);     // retail passes a bool in dl (0x50c4e8 stores it in hudFlag1c8; 66th, was ())
   virtual void hudSlot65(int);
};

// SimGui::HudSimpleText (RTTI 632 B, vtable 0x6dd61c, 67 slots; ctor 0x50c968; its file 0x50c118-0x50d31c with HudBaseCtrl). Moved here from
// simGuiHud2.h and hudBase_p.h on 2026-11-26 (66th) so the HUD manager and the dialogs name one class: hudManager_p.h's HudStatusWin (same ctor
// 0x50c968, font tags at 0x1f0/0x20c = sets[0..1].fontTag) was this class. ResourceSet: the RTTI name (SimGui::HudSimpleText::ResourceSet, 28 B);
// its member names are GUESSES (was HudTitleSet in simGuiHud2.h, HudTextSet in hudBase_p.h).
class HudSimpleText : public HudBaseCtrl
{
public:
   DECLARE_PERSISTENT(HudSimpleText);   // getClass 0x4c5cb4 (retail vtable slot 5: a TaggedClass stub in the block 0x4c5c04-0x4c5d44; 61st session)
   struct ResourceSet
   {
      Point2I size;                 // +0 (0x1e8; the dialog ctors set it with Point2I::set, scoreboard 0x528640)
      Int32 fontTag;                // +8 (0x1f0)
      Int32 bitmapTag;              // +0xc (0x1f4)
      Int32 setInt;                 // +0x10 (0x1f8)
      Resource<GFXFont> font;       // +0x14 (0x1fc)
      Resource<GFXFont>   bitmap;   // +0x18 (0x200; HudTitleWin::titleHeight 0x50b230 reads it) // retail xt 0x45b920 = Resource<GFXFont> (pertag8_xt, 169th): a font; name a stand-in
   };
   ResourceSet sets[2];              // 0x1e8
   Int32 titleTag;                   // 0x220
   char text[0x54];                  // 0x224 (setText 0x50cb48 strncpy's into it)
   HudSimpleText();                  // 0x50c968
   virtual Persistent::Base::Error read(StreamIO &sio, int a, int b);    // slot 0, 0x50cd70
   virtual Persistent::Base::Error write(StreamIO &sio, int a, int b);   // slot 1, 0x50ccac
   virtual void inspectRead(Inspect *insp);      // slot 11, 0x50ce3c
   virtual void inspectWrite(Inspect *insp);     // slot 12, 0x50cf88
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x50d0dc
   virtual Int32 getMouseCursorTag();            // slot 40, 0x50b9c8
   virtual void hudSlot65(int);                  // slot 65, 0x50c9f8 (HudTitleWin's 0x50ae00 calls it first)
   virtual bool onAdd();                         // slot 13, 0x50ca4c (was declared as HudTitleWin::onAdd in simGuiHud2.h)
   // Responder override: retail 0x50cbac = the last slot (66) of the dialogs' main tables: plays sound 0x708c8 when byte 0x1b4 is set, then
   // Responder::onMouseEnter on the +0x6c base. Borland appends an override of a second base's virtual to the main table (Tribes simGuiBase.h).
   void onMouseEnter(const Event &event);        // 0x50cbac
   void loadSets();                              // 0x50ca78 (GUESS 0.3)
   void setTitle(Int32 tag);                     // 0x50cb70 (GUESS 0.3)
   void setText(const char *s);                  // 0x50cb48 (GUESS 0.3; was HudStatusWin::setText(Int32))
   void update();                                // 0x50cbe4 (GUESS 0.3; was HudStatusWin::update)
};

class HudMtrCtrl : public HudBaseCtrl
{
private:
   typedef HudBaseCtrl Parent;
public:
   DECLARE_PERSISTENT(HudMtrCtrl);   // getClass 0x4c5ccc (retail vtable slot 5: a TaggedClass stub in the block 0x4c5c04-0x4c5d44; 61st session)
   struct ResourceSet
   {
      Int32 tag0;
      Resource<GFXFont> res0;        // a font (Damage::onRender draws text with it; tags 0x24a46/0x24a47 are fonts)
      Int32 tag1;
      Resource<GFXBitmap> res1;      // a bitmap (Damage::onRender draws it)
      Int32 tag2;
      Resource<GFXBitmap> res2;
      Int32 tag3;
      Resource<GFXBitmap> res3;
      Point2I size;
   };

   bool mtrFlag1e8;            // 0x1e8
   bool mtrFlag1e9;            // 0x1e9
   bool mtrFlag1ea;            // 0x1ea (1)
   HudVehicle *target;         // 0x1ec
   Int32 mtrMode;              // 0x1f0 (slot 74's first argument; 0 = always, 1 = never, 3 = every 0.25 s / 2 frames)
   float mtrInterval;          // 0x1f4 (slot 74: minimum seconds between two slot-75 hits)
   Int32 mtrCount;             // 0x1f8 (slot 74: minimum number of calls between two hits)
   float mtrLastTime;          // 0x1fc (time of the last slot-75 hit)
   Int32 mtrInt200;            // 0x200 (100)
   Int32 mtrInt204;            // 0x204
   Int32 mtrInt208;            // 0x208 (animation phase of the damage symbol, Damage 0x522eac / 0x523010)
   float mtrTime20c;           // 0x20c (time the flash step 0x208 last advanced, slot 77)
   Int32 mtrInt210;            // 0x210 (call counter of slot 77)
   Int32 mtrInt214;            // 0x214
   Int32 mtrInt218;            // 0x218
   Int32 mtrInt21c;            // 0x21c
   Int32 mtrInt220;            // 0x220
   Int32 mtrState;             // 0x224 (bit set; memset together with the next four words by slot 70)
   Int32 mtrInt228;            // 0x228 (ChatRecieve slots 69/70 copy its size state to/from it; second half, matcher4)
   Int32 mtrInt22c;            // 0x22c
   float mtrAngle230;          // 0x230 (was mtrInt230; only copied to/from HudMtrDamage +0x2d4, a float angle there: dmg2 run, GUESS 0.3)
   char padMtr234[0x238 - 0x234];
   Vector<HudSetId> setIds;    // 0x238 (element type: see HudSetId; was Vector<int>)
   ResourceSet resourceSets[2];// 0x248

   HudMtrCtrl();
   virtual bool onAdd();
   virtual void onRemove();
   void inspectRead(Inspect *insp);
   void inspectWrite(Inspect *insp);
   void playSound(int id);                                       // 0x513db0 (GUESS 0.2: plays sound `id` through the Sfx manager, object 0x15)
   Persistent::Base::Error read(StreamIO &sio, int a, int b);     // 0x514610 (slot 0)
   Persistent::Base::Error write(StreamIO &sio, int a, int b);    // 0x5145a4 (slot 1)
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);
   virtual void hudSlot64(bool);     // retail passes a bool in dl (0x50c4e8 stores it in hudFlag1c8; 66th, was ())
   virtual void hudSlot65(int);
   virtual void hudSlot66();
   virtual void hudSlot67();
   virtual bool hudSlot68();        // called by slot 73: false -> state 1
   virtual void hudSlot69();        // state -> flag bytes (Damage 0x523178)
   virtual void hudSlot70();        // flag bytes -> state words (Damage 0x5231c4)
   virtual void hudSlot71(int);
   virtual Vector<HudSetId> *hudSlot72();   // returns &setIds (0x513c44)
   virtual int hudSlot73();
   virtual void hudSlot74(int mode, int count, float interval);
   virtual bool hudSlot75();
   virtual void hudSlot76();
   virtual bool hudSlot77();
   virtual void hudSlot78(int set, int fontTag);     // loads resourceSets[set].res0 (font)
   virtual void hudSlot79(int set);                  // unloads it
   virtual void hudSlot80(int set);                  // loads res1..res3 (bitmaps named by the tags)
   virtual void hudSlot81(int set);                  // unloads them
};

class HudMtrWeapDisplay : public HudMtrCtrl
{
private:
   typedef HudMtrCtrl Parent;
public:
   DECLARE_PERSISTENT(HudMtrWeapDisplay);   // getClass 0x4c5cec (retail vtable slot 5: a TaggedClass stub in the block 0x4c5c04-0x4c5d44; 61st session)
   struct DispConsts
   {
      Resource<GFXFont>   bmpA;     // +0x00 // retail xt 0x45b920 = Resource<GFXFont> (pertag8_xt, 169th): a font; name a stand-in
      Resource<GFXFont>   bmpB;     // +0x04 // retail xt 0x45b920 = Resource<GFXFont> (pertag8_xt, 169th): a font; name a stand-in
      Int32 v[8];                   // +0x08
   };
   DispConsts disp[2];              // 0x298
   Int32 freeCount;                 // 0x2e8
   Int32 firstFree;                 // 0x2ec
   Int32 hudInt2f0;                 // 0x2f0

   HudMtrWeapDisplay();
   bool onAdd();
   virtual void hudSlot71(int);
   virtual int hudSlot73();
   virtual void onPreRender();
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x51fea8
};

// retail 0x60f414 (the constructor of the 0x14-byte object at HudMtrDamage+0x2bc: four ints and two bytes, zeroed; name GUESS 0.2)
struct HudRegion
{
   int a, b, c, d;
   bool e;
   bool f;
   HudRegion();          // retail 0x60f414: f = 0 (+0x11), a..d = 0, e = 0 (+0x10); defined in another file
};

// 5 ints per HUD size mode (0x14 B); the empty constructor makes the compiler build the array with __vector_new (ctor 0x5232f8, a `ret`)
struct HudDamageConsts
{
   Point2I a;       // +0 (offset of the second symbol; Damage onRender 0x522b68 adds it to the origin)
   Point2I b;       // +8 (offset of the main symbol)
   int c;           // +0x10
   HudDamageConsts() {}
};

// retail: HudMtrDamage 780 B (0x30c), 83 slots (slot 82, 0x522b48, is new: it consumes the vehicle's damage-changed flag).
class HudMtrDamage : public HudMtrCtrl
{
private:
   typedef HudMtrCtrl Parent;
public:
   DECLARE_PERSISTENT(HudMtrDamage);   // getClass 0x4c5cf4 (retail vtable slot 5: a TaggedClass stub in the block 0x4c5c04-0x4c5d44; 61st session)
   GFXBitmap *damageSfc;            // 0x298 (0; a bitmap used as render target and texture)
   GFXSurface *damageSfcMem;        // 0x29c (was damageInt29c; GFXDeviceManager vfunc +0x14 result in 0x520ffc, freed by vfunc +0x18 in onRemove, drawBitmap2d source in onRender; dmg1 run)
   TS::PerspectiveCamera *damageCam; // 0x2a0 (was damageInt2a0; 0x1b8 B object, vtable 0x6d8ac8, new'd in 0x520ffc, deleted in onRemove 0x521678; dmg1 run)
   float dmgFloat2a4;               // 0x2a4 (1.0, onAdd 0x521063)
   float dmgFloat2a8;               // 0x2a8 (1e7, onAdd 0x52106d)
   float dmgFloat2ac;               // 0x2ac (0.3, onAdd 0x521059)
   char padDmg2b0[0x2bc - 0x2b0];
   TS::RenderContext region;        // 0x2bc (was HudRegion; the ctor calls 0x60f414 = TS::RenderContext::RenderContext, swapped; 20 B; dmg1 run)
   bool dmgFlag2d0;                 // 0x2d0 (1)
   float dmgAngle;                  // 0x2d4 (was dmgInt2d4; renderShape 0x521794: fadd, compared with 2*pi, sin/cos: rotation of the damage figure, radians, GUESS 0.3)
   bool dmgFlag2d8;                 // 0x2d8 (1)
   bool dmgDirty;                   // 0x2d9 (1)
   bool dmgFlag2da;                 // 0x2da
   bool dmgPending;                 // 0x2db
   int dmgTag;                      // 0x2dc (0x1fc06)
   const char *dmgName;             // 0x2e0 (the shown name: the vehicle's, 0x610 of it)
   HudDamageConsts dc[2];           // 0x2e4  (set 0 at 0x2e4, set 1 at 0x2f8; ends 0x30c)

   HudMtrDamage();
   virtual bool onAdd();
   virtual void onRemove();         // slot 14, 0x521678 (dmg1 run)
   virtual void inspectRead(Inspect *insp);
   virtual void inspectWrite(Inspect *insp);
   virtual void onPreRender();
   virtual void hudSlot69();
   virtual void hudSlot70();
   virtual void hudSlot71(int);
   virtual int hudSlot73();
   virtual void hudSlot76();
   virtual void hudSlot82();
   void drawFlashIn(GFXSurface *sfc, Point2I p);        // 0x522eac (GUESS 0.2)
   void drawFlashOut(GFXSurface *sfc, Point2I p);       // 0x523010 (GUESS 0.2)
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);
   void renderShape(HudVehicle *veh, bool force);     // 0x521794 (GUESS 0.2)
};

// retail: HudMtrTarget 792 B (0x318), base HudMtrDamage, 83 slots.
class HudMtrTarget : public HudMtrDamage
{
private:
   typedef HudMtrDamage Parent;
public:
   DECLARE_PERSISTENT(HudMtrTarget);   // getClass 0x4c5cfc (retail vtable slot 5: a TaggedClass stub in the block 0x4c5c04-0x4c5d44; 61st session)
   const char *tgtName30c;          // 0x30c (default name)
   bool tgtFlag310;                 // 0x310
   HudVehicle *tgtObject;           // 0x314 (the vehicle's current target object, 0x604 of the vehicle)

   HudMtrTarget();
   virtual bool onAdd();
   virtual void onPreRender();
   virtual void hudSlot69();
   virtual void hudSlot70();
   virtual void hudSlot71(int);
   virtual int hudSlot73();
   virtual void hudSlot76();
   virtual void hudSlot82();
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x523758 (retail vtable 0x6dea2c slot 30; tgt1 request, lead checked)
   float heading(const TMat3F &m);   // 0x523884 (GUESS 0.2), non-virtual: this in eax, &m in edx; atan2 of the first matrix row
};

// retail: HudMtrIntDamage 728 B (0x2d8), base HudMtrCtrl.
class HudMtrIntDamage : public HudMtrCtrl
{
private:
   typedef HudMtrCtrl Parent;
public:
   DECLARE_PERSISTENT(HudMtrIntDamage);   // getClass 0x4c5d14 (retail vtable slot 5: a TaggedClass stub in the block 0x4c5c04-0x4c5d44; 61st session)
   struct IntConsts { Int32 fontTag; Point2I size; Int32 extra; Int32 unk; IntConsts() {} };
   IntConsts ic[2];                 // 0x298 (0x14 B each)
   Control *listCtrl;               // 0x2c0 (created in onAdd; its children are TextWrap lines)
   Vector<Int32> sysIds;            // 0x2c4
   bool idsDirty;                   // 0x2d4

   HudMtrIntDamage();
   virtual bool onAdd();
   virtual void onRemove();
   virtual void hudSlot65(int);
   virtual void hudSlot69();
   virtual void hudSlot70();
   virtual void hudSlot71(int);
   virtual int hudSlot73();
   virtual void hudSlot76();
   virtual void onPreRender();
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);
   void layoutLines();                                   // 0x523df0 (GUESS 0.2)
   TextWrap *nextLine(Control::iterator *cursor, int y);  // 0x5241a8 (GUESS 0.2)
   void updateLines(HudStatusList *list);                         // 0x524284 (GUESS 0.2)
};


// ---- second half (0x5244d4-0x52962c) ----
// Three Starsiege-only widgets that HudMtrSelectPopUp creates (constructors at 0x50b8a0, 0x50bdd0, 0x50ba2c, in files not reconstructed here;
// sizes from the `push` before operator new, offsets from the code of HudMtrSelectPopUp; names GUESSES 0.2). Only the members used are named.
class HudPopWidget : public ActiveCtrl
{
public:
   char padW[0x1e8 - 0x1bc];
   Point2I sizeA;                   // 0x1e8
   char padW2[0x204 - 0x1f0];
   Point2I sizeB;                   // 0x204
};
class HudPopTitle : public HudPopWidget      // 0x27c B (constructor 0x50b8a0)
{
public:
   char padT[0x278 - 0x20c];
   Int32 textTag;                   // 0x278 (setter 0x50b8d4)
   HudPopTitle();
   void setTextTag(Int32 tag);
};
// SimGui::HudMeterCheckBox and SimGui::HudPalModCtrl (class names verified by retail RTTI; H-014, 143rd session, 2026-12-01). They were the
// stand-ins HudPopItem (0x284 B, ctor 0x50ba2c, setItemTag 0x50ba94) and HudPopList (0x27c B, ctor 0x50bdd0), both GUESSES 0.2, now
// placeholder_names.csv rows. sources.py HudMeterCheckBox HudPalModCtrl: no Tribes, fork or June 1999 debug build name; retail RTTI
// SimGui::HudMeterCheckBox 644 B (vtable 0x6dd02c, 67 slots), SimGui::HudPalModCtrl 636 B (vtable 0x6dd358, 67 slots), both based on
// HudSimpleText (632 B); the stand-ins' sizeA/sizeB (0x1e8/0x204) are HudSimpleText::sets[0..1].size. Moved here from hudMeterCheckBox_p.h
// (which keeps the layout evidence and includes this header through hudManager_p.h) so HudMtrSelectPopUp names the real classes.
// Member and function names are GUESSES (0.2-0.3).
class HudMeterCheckBox : public HudSimpleText
{
private:
   typedef HudSimpleText Parent;
public:
   DECLARE_PERSISTENT(HudMeterCheckBox);   // getClass: a TaggedClass stub (retail slot 5 0x4c5c9c)
   Int32 boxW;                          // 0x278 (40)
   Int32 boxH;                          // 0x27c (60)
   Int32 meterType;                     // 0x280 (a row of hudMeterTable)
   HudMeterCheckBox();                  // 0x50ba2c
   void setMeterType(Int32 type);       // 0x50ba94 (GUESS 0.3; was HudPopItem::setItemTag)
   virtual void onAction();             // slot 52, 0x50bab4 (GUESS 0.4: steps the meter's set id to the next one of its list)
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x50bb84
   virtual bool becomeFirstResponder() { return false; }   // slot 61, 0x50bd74
   virtual void hudSlot63(Point2F) {}                       // slot 63, 0x50bd78
};

class HudPalModCtrl : public HudSimpleText
{
private:
   typedef HudSimpleText Parent;
public:
   DECLARE_PERSISTENT(HudPalModCtrl);   // getClass: a TaggedClass stub (retail slot 5 0x4c5ca4)
   Int32 palMode;                       // 0x278 (0..7)
   HudPalModCtrl();                     // 0x50bdd0
   virtual bool onAdd();                // slot 13, 0x50be2c
   void setPalMode(int mode);           // 0x50be7c (name as mapViewDelegate_p.h had it, GUESS 0.2)
   void sub_50bf9c();                   // 0x50bf9c (GUESS 0.2: a grey ramp into palette entries 0xec-0xfb; no caller found)
   virtual void onAction();             // slot 52, 0x50c040
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x50c050
   virtual bool becomeFirstResponder() { return false; }   // slot 61, 0x50c0bc
   virtual void hudSlot63(Point2F) {}                       // slot 63, 0x50c0c0
};
typedef char HudMeterCheckBox_size_check[sizeof(HudMeterCheckBox) == 0x284 ? 1 : -1];
typedef char HudPalModCtrl_size_check[sizeof(HudPalModCtrl) == 0x27c ? 1 : -1];

// retail: HudMtrSelectPopUp 704 B (0x2c0), base HudMtrCtrl, 82 slots; ctor 0x525354.
class HudMtrSelectPopUp : public HudMtrCtrl
{
private:
   typedef HudMtrCtrl Parent;
public:
   DECLARE_PERSISTENT(HudMtrSelectPopUp);   // getClass 0x4c5d0c (retail vtable slot 5: a TaggedClass stub in the block 0x4c5c04-0x4c5d44; 61st session)
   Int32 padX[2];                   // 0x298 (2, 4)
   Int32 padY[2];                   // 0x2a0 (1, 2)
   Point2I dims[2];                 // 0x2a8 (0x78,0xb) (0xa5,0xe)
   HudPopTitle *titleCtrl;          // 0x2b8
   HudPalModCtrl *listCtrl;         // 0x2bc (was HudPopList *, H-014)

   HudMtrSelectPopUp();
   virtual bool onAdd();
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);
   virtual bool hudSlot62(Point2I p);
   virtual void hudSlot64(bool);     // retail passes a bool in dl (0x50c4e8 stores it in hudFlag1c8; 66th, was ())
   virtual void hudSlot65(int);
   virtual void hudSlot66();
   virtual void hudSlot67();
   void setItems(Vector<Hud::MeterType> items);          // 0x52554c (GUESS 0.2)
};

};

#endif