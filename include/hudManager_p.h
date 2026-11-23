//------------------------------------------------------------------------------
// Reconstruction (retail 1.000), Starsiege-only. Private header of hudManager_p*.cpp (nothing else includes it): Hud::HudLayout (0x290 B)
// and SimGui::HudManager (RTTI 648 B = 0x288, base SimGui::TSControl, vtable 0x6dc7d8, 59 slots). All member names are GUESSES (0.2-0.3).
//
// Layout evidence (retail 1.000, hudManager ctor 0x509214, HudLayout ctor 0x508b0c, read/write 0x508e54/0x508d80):
//  HudLayout: SimObject (0x4c) + 18 entries of 0x20 B at 0x4c (one per Hud::MeterType; the constructor makes them through the array helper
//   0x6b01ec with the empty element constructor 0x508fb8, then sets byte 1 / six dwords 0 in a loop) + an int at 0x28c (written last by
//   write()). Entry: +0 bool visible, +4/+8 two floats (the meter's position as fractions of the screen), +0xc int kind (2, 3 or 6 for three
//   meters), +0x10..0x1c two more float pairs (written to the stream as one 0x14 B block with the kind). Persistent tag 'ESh l' (0x6c685345).
//  HudManager: TSControl's size is 0x260 (the first member lies at 0x260). +0x260 Vector<Hud::MeterType> (ctor 0x50a234 with block size 5, copy
//   0x50a250, resize 0x50a294, dtor 0x50a204), +0x270 pointer to the object whose byte at +0x514 is the "computer on" state, +0x274 two
//   pointers to HudTitleWin-like controls (loop of 2 in the constructor and onWake), +0x27c int mode (0, 1), +0x280 bool, +0x284 float time.
//------------------------------------------------------------------------------
#ifndef _HUDMANAGER_P_H_
#define _HUDMANAGER_P_H_

#include "simBase.h"
#include "persist.h"
#include "tVector.h"
#include "console.h"

#ifdef HUDMGR_A_ONLY
#include <m_point.h>
namespace Hud { enum MeterType { MeterTypeUnknown = 0 }; };      // simGuiHud.h has the same declaration (retail: the type descriptor Vector<Hud::MeterType>)
#else
#include "simGuiTSCtrl.h"
#include "simGuiHud.h"
#endif

// retail 0x6dc274: the table of the 18 meters (28 B each). Class names are those the table's `create` passes to the persistent class lookup.
struct HudMeterInfo
{
   Int32 type;               // +0 (= the row index)
   Int32 tag;                // +4 (the control's tag, 0x223aa.. ; 0 for an unused row)
   Int32 kind;               // +8
   float scale;              // +0xc (0.25, 0.1)
   Int32 count;              // +0x10
   Int32 resTag;             // +0x14 (0x1fbfe..)
   const char *className;    // +0x18
};
extern HudMeterInfo hudMeterTable[18];

namespace Hud
{
class HudLayout : public SimObject
{
private:
   typedef SimObject Parent;
public:
   struct Entry
   {
      bool visible;
      Point2F pos;
      Int32 kind;
      Point2F boxA;
      Point2F boxB;
   };
   Entry entry[18];                // 0x4c
   int layoutFlags;              // 0x28c

   HudLayout();
   static HudLayout *get(SimManager *manager);        // 0x508b70 (GUESS 0.3)
   Persistent::AbstractTaggedClass *getClass();
   Persistent::Base::Error read(StreamIO &sio, int a, int b);
   Persistent::Base::Error write(StreamIO &sio, int a, int b);
   bool processEvent(const SimEvent *) { return false; }
   bool processQuery(SimQuery *) { return false; }
   static Persistent::TaggedClass<HudLayout> t;
   static HudLayout *instance;                       // 0x6dc660
};
};

int hudCanvasLarge(SimManager *manager);             // 0x508aa0 (GUESS 0.3: the canvas is at least 600 x 380)

#ifndef HUDMGR_A_ONLY
// What +0x270 of the manager points to (the local player's vehicle; the byte at +0x514 is the computer-on state; GUESS 0.2) and the object the
// manager creates for its two status windows (HudSimpleText-like, 0x278 B, constructor 0x50c968; tags 0x24a46 / 0x24a47 at 0x1f0 / 0x20c).
struct Vehicle : public SimObject      // a stub under the real name (callers' mangled names: Vehicle::sub_46f0ac, HudManager::setVehicle(Vehicle *))
{
   char pad4c[0x514 - 0x4c];
   bool computerOn;                  // +0x514
   void sub_46f0ac();                // 0x46f0ac (veh8 GUESS 0.2 in vehicle_p.h)
};
namespace SimGui
{
class HudStatusWin : public HudBaseCtrl
{
public:
   char padS[0x1f0 - 0x1e8];
   Int32 fontTagA;                   // 0x1f0
   char padS2[0x20c - 0x1f4];
   Int32 fontTagB;                   // 0x20c
   char padS3[0x278 - 0x210];
   HudStatusWin();                   // 0x50c968
   void setText(Int32 tag);          // 0x50cb48
   void update();                    // 0x50cbe4
};
void hudMeterShow(HudMtrCtrl *m, bool state);      // 0x513afc (GUESS 0.2)
void hudPlaySound(SimObject *snd, int id);         // 0x5af408 (GUESS 0.2)
// 0x50b31c: a HUD text window (0x1fc B; the one the manager gives id 0x276; byte +0x1f8 cleared by onAdd; addEntry 0x50b38c). GUESS 0.2
class HudHintWin : public HudBaseCtrl
{
public:
   char padH[0x1f8 - 0x1e8];
   bool flag1f8;                     // 0x1f8
   void setLagging(bool on) { flag1f8 = on; }   // GUESS 0.3 (lead, 2026-11-23): an inline setter; ActionCoordinator::processEvent 0x459a5c computes the bool in al (a direct member store gives cl)
   char padH2[0x1fc - 0x1f9];
   HudHintWin();                     // 0x50b31c
   void addEntry(Int32 tag, Int32 arg);   // 0x50b38c
};

class HudManager : public TSControl
{
private:
   typedef TSControl Parent;
public:
   Vector<Hud::MeterType> meters;     // 0x260 (the meters on screen)
   Vehicle *player;           // 0x270
   HudStatusWin *status[2];           // 0x274
   Int32 mode;                        // 0x27c (0 = playing, 1 = cursor on)
   bool computerOn;                   // 0x280
   float computerTime;                // 0x284

   HudManager();
   bool processEvent(const SimEvent *event);                                  // slot 8
   bool onAdd();                                                               // slot 13
   void onRemove();                                                            // slot 14
   void onDeleteNotify(SimObject *obj);                                        // slot 18
   void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30
   void resize(const Point2I &newPosition, const Point2I &newExtent);         // slot 32
   Control *findHitControl(const Point2I &pt);                                 // slot 36
   void onPreRender();                                                         // slot 43
   void onWake();                                                              // slot 44
   void onRightMouseDown(const Event &evt);                                    // slot 56

   void setVehicle(Vehicle *obj);                           // 0x509640 (name as tank_p.h)
   void setMode(int newMode);                               // 0x509690 (GUESS 0.3)
   void show(int panel);                                    // 0x5098ac (name as tank_p.h: puts a meter on screen)
   void removeMeter(Hud::MeterType type);                   // 0x509a48 (GUESS 0.3)
   void removeTemporary();                                  // 0x509b18 (GUESS 0.3)
   void showMeter(Hud::MeterType type);                     // 0x509ba4 (GUESS 0.3)
   void hideMeter(Hud::MeterType type);                     // 0x509bf4 (GUESS 0.3)
   void sub_509c44(Hud::MeterType type);                    // 0x509c44 (GUESS 0.2)
   void sub_509ca4(int type);                               // 0x509ca4 (name as vehicle_p.h)
   bool onActionEvent(const SimActionEvent *event);         // 0x509da8 (GUESS 0.3)
   void setStatusText(int index, Int32 tag);                // 0x50a190 (GUESS 0.3)
   void sub_50a1b8(int index, Point2F scale);                              // 0x50a1b8 (GUESS 0.2)
   void setStatusVisible(int index, bool visible);          // 0x50a1e8 (GUESS 0.3)
};
void hudSetMode(bool a, bool b);                            // 0x509350 (GUESS 0.3)
void hudSub5093b8();                                        // 0x5093b8 (GUESS 0.2)
extern bool hudChatShowAlways;                              // 0x6dc6f4 (name as simGuiHudChat.cpp)
extern bool hudChatShowOverride;                            // 0x6dc6f5
};
#endif

#endif
