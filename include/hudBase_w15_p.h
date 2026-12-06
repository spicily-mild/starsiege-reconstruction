//------------------------------------------------------------------------------
// Reconstruction (retail 1.000), Starsiege-only. Private header of simGuiHudBase*.cpp (nothing else includes it): SimGui::HudMapView and the
// HudManager pieces the parts need without hudManager_p.h (console.h). HudBaseCtrl (488 B, vtable 0x6dd4bc, 66 slots) and HudSimpleText (632 B,
// vtable 0x6dd61c, 67 slots) are declared in simGuiHud.h since 2026-11-26 (66th): the copies this header held (W-036) moved there with their names.
// Names are GUESSES (0.2-0.3); class names are retail RTTI. The layout notes below still describe both classes.
//
// Layout evidence (retail 1.000):
//  HudBaseCtrl (ctor 0x50c118): 0x1bc bool (1: the control is sized against the HUD manager 0x28b, 0: against the canvas content control),
//   0x1c0/0x1c4 hudScale (0.5, 0.5; position of the control as a fraction of the free room, slot 63 clamps to 0..1 and stores it in the layout
//   object 0x27b), 0x1c8 bool (draggable, written by slot 64), 0x1cc int mode (1), 0x1d0 bool (a drag is running), 0x1d4/0x1d8 mouse point where the
//   drag began (onMouseDown 0x50c528), 0x1dc/0x1e0 scale then (Point2F), 0x1e4 int meter index (read by inspectRead, 0..0x11).
//  HudSimpleText (ctor 0x50c968): two sets of 0x1c bytes at 0x1e8 (size 8, font tag 0x1f0, bitmap tag 0x1f4, an int 0x1f8, two Resources 0x1fc/0x200),
//   title tag 0x220, text 0x224 (0x54 B; the first byte is cleared by the constructor), total 0x278.
//------------------------------------------------------------------------------
#ifndef _HUDBASE_W15_P_H_
#define _HUDBASE_W15_P_H_


#include "simBase.h"
#include "persist.h"
#include "soundFX.h"
#include "inspect.h"
#include "simGuiActiveCtrl.h"
#include "simResource.h"
#include "simTagDictionary.h"
#include "tVector.h"
#include <g_bitmap.h>
#include <g_font.h>
#include <g_surfac.h>
#include "simGuiHud.h"

// Copies of the few declarations of hudManager_p.h this file needs (that header includes console.h, which makes every part emit the 35 Vector<const char*>
// communals and broke the relink of 2026-11-26: +8 B at simCameraOrbit_p1). Same layouts, no functions (hudManager_p.h has the evidence).
struct HudMeterInfo
{
   Int32 type;               // +0 (= the row index)
   Int32 tag;                // +4
   Int32 kind;               // +8
   float scale;              // +0xc
   Int32 count;              // +0x10
   Int32 resTag;             // +0x14
   const char *className;    // +0x18
};
extern HudMeterInfo hudMeterTable[18];               // retail 0x6dc274

namespace Hud
{
class HudLayout : public SimObject                    // 0x290 B (retail object id 0x27b)
{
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
   int layoutFlags;                // 0x28c
};
};

int hudCanvasLarge(SimManager *manager);             // 0x508aa0 (GUESS 0.3: the canvas is at least 600 x 380)

extern Point2F mapViewOffset;                      // 0x6b76c0 (-4096, 4096; PlayerManager.cpp defines it)

// hudbw15 stand-in (GUESS 0.2): what the map reads of the ESNavMarker that Vehicle::sub_4690b8 (0x4690b8) returns: the world position at +0xbc (Point3F).
struct HudNavMarkerView { char pad0[0xbc]; Point3F pos; };

namespace SimGui
{

// HudBaseCtrl and HudSimpleText: simGuiHud.h (the copies that stood here, workaround W-036, were removed 2026-11-26, 66th, after
// simGuiHud.h took dragStart/dragScale, hudSlot64(bool) and the whole HudSimpleText).

// ---- SimGui::HudMapView (RTTI 592 B = 0x250, base SimGui::Control, vtable 0x6ddba4, 56 slots; ctor 0x50d31c; second vtable (+0x6c) 0x6ddc8c) ----
// Layout evidence (retail ctor 0x50d31c and the functions of 0x50d31c-0x5134c0; every name is a GUESS 0.2): Vector<Icon> at 0x1ac (element 0x60 B, block size 5: the ctor
// calls the Vector ctor 0x5132fc), Vector<Icon *> at 0x1bc (ctor 0x5133e4), 0x1cc bool, 0x1d0-0x200 Resource handles (onAdd 0x51157c loads mapIconNav.pba ... by name),
// 0x204 bool, 0x210 int zoom (0..7, table 0x6dd7c0), 0x214/0x218 float (1.0; 0x218 = table[zoom], the pixels per map unit), 0x220/0x224 float map centre (512.0),
// 0x228 bool a right-button drag is running, 0x22c/0x230 the mouse point where it began, 0x234 bool dirty, 0x238/0x23c font Resources (chosen by hudCanvasLarge),
// 0x248 Icon * (under the mouse), 0x24c Icon * (selected).
// Icon (0x60 B): +0 id, +4 flags, +8/+0xc float position, +0x18/+0x1c screen position, +0x20 visible, +0x24/+0x28 ints, +0x2c/+0x30 label position, +0x34/+0x38 label size,
// +0x44 kind byte, +0x48 bool, +0x4c int, +0x50 int, +0x54/+0x58 two bitmap pointers.
int sub_4194c4(char team);                         // 0x4194c4 (the name teamHost_p1.cpp defines, swapped; as PlayerManager_p.h; was mapKindIndex(unsigned char) (stand-in), 2026-12-04)
extern unsigned char hostileMask[];                // 0x71e074 (per team the hostile mask, PROGRESS_LOG 136th; was mapKindMask, GUESS 0.5)

struct HudMapIcon
{
   Int32 id;                // +0
   unsigned flags;          // +4
   Point2F pos;             // +8, +0xc
   Int32 pad10, pad14;      // +0x10, +0x14
   Point2I screen;          // +0x18, +0x1c
   Int32 visible;           // +0x20
   Int32 int24, int28;      // +0x24, +0x28
   Int32 labelX, labelY;    // +0x2c, +0x30
   Int32 labelW, labelH;    // +0x34, +0x38
   float range3c;           // +0x3c (hudbw15: radius in map units read by 0x510840, GUESS 0.2)
   Int32 pad40;             // +0x40 (byte flag read by 0x510840)
   Int32 kind;              // +0x44
   bool flag48;             // +0x48
   Int32 int4c;             // +0x4c
   Int32 int50;             // +0x50
   void *bmp54, *bmp58;     // +0x54, +0x58
   Int32 pad5c;             // +0x5c
};

// A bit mask of the map (0x50e0c8 reads width/height/stride at +0x10/+0x14/+0x18 and the bytes through the pointer at +0x28); GUESS 0.2
struct HudMapMask
{
   char pad0[0x10];
   Int32 width, height, stride;   // +0x10, +0x14, +0x18
   char pad1c[0x28 - 0x1c];
   unsigned char *bits;           // +0x28
};

class HudMapView : public Control
{
private:
   typedef Control Parent;
public:
   DECLARE_PERSISTENT(HudMapView);   // getClass 0x4c5cbc
   // 154th R22: the ints at 0x19c/0x1a0 that onRemove 0x51201c saves to $Gui::MapViewPosX/Y (and 0x1a4/0x1a8) are not HudMapView's: they
   // are Control::position and Control::extent (class_layout.py simGuiCtrl.h Control: position 0x19c, extent 0x1a4, size 0x1ac = retail
   // RTTI SimGui::Control 428 B), so the class starts with icons at 0x1ac and needs no new member.
   Vector<HudMapIcon> icons;         // 0x1ac
   Vector<HudMapIcon *> iconPtrs;    // 0x1bc
   bool flag1cc;                     // 0x1cc
   Resource<GFXBitmap> res1d0;       // 0x1d0
   char pad1d4[0x204 - 0x1d4];
   bool flag204;                     // 0x204
   char pad205[0x208 - 0x205];
   float time208;                    // 0x208 (hudbw15: copy of the manager time (manager+0x80) made by onPreRender 0x50ff94 when the zoom animation steps; GUESS 0.2)
   float time20c;                    // 0x20c (onPreRender: copy of the manager time at each icon rebuild; hudBase_w14_p.h has SimTime there; GUESS 0.2)
   Int32 zoom;                       // 0x210
   float float214;                   // 0x214
   float pixelsPerUnit;              // 0x218
   float zoomStep;                   // 0x21c (hudbw15: added to pixelsPerUnit by onPreRender until it reaches float214; GUESS 0.2)
   Point2F mapCenter;                // 0x220
   bool dragging;                    // 0x228
   Point2I dragStart;                // 0x22c
   bool dirty;                       // 0x234
   Resource<GFXFont> fontLarge;      // 0x238
   Resource<GFXFont> fontSmall;      // 0x23c
   char pad240[0x248 - 0x240];
   HudMapIcon *hoverIcon;            // 0x248
   HudMapIcon *selIcon;              // 0x24c

   HudMapView();                     // 0x50d31c
   virtual Persistent::Base::Error read(StreamIO &sio, int a, int b);    // slot 0, 0x5129b8
   virtual Persistent::Base::Error write(StreamIO &sio, int a, int b);   // slot 1, 0x5128d4
   virtual void inspectRead(Inspect *insp);       // slot 11, 0x512a78
   virtual void inspectWrite(Inspect *insp);      // slot 12, 0x512a80
   virtual bool onAdd();                          // slot 13, 0x51157c
   virtual void onRemove();                       // slot 14, 0x51201c
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x5101bc
   virtual void parentResized(const Point2I &oldParentExtent, const Point2I &newParentExtent);   // slot 34, 0x50e29c
   virtual Int32 getMouseCursorTag();             // slot 40, 0x5120e0
   virtual Int32 getHelpTag(float);               // slot 41, 0x5125d8 (GUESS 0.3)
   virtual void onPreRender();                    // slot 43, 0x50ff94
   virtual void onWake();                         // slot 44, 0x511f34
   virtual void onMouseDown(const Event &event);          // slot 51, 0x5121bc
   virtual void onRightMouseDown(const Event &event);     // slot 52, 0x512714
   virtual void onRightMouseUp(const Event &event);       // slot 53, 0x51276c
   virtual void onRightMouseDragged(const Event &event);  // slot 54, 0x51279c
   virtual void onMouseMove(const Event &event);          // slot 55, 0x5128a8

   void removeIcon(Int32 id);                     // 0x50dc80 (GUESS 0.3)
   void updateHover(bool flag, Point2I local);    // 0x50dce8 (992 B; GUESS 0.2, 154th R23 from 152nd we_hudbase: this in eax, the bool in dl,
                                                  // the point on the stack; calls maskAt 0x50e0c8; called from onMouseDown 0x5121bc, onPreRender
                                                  // 0x50ff94 and onMouseMove 0x5128a8. sources.py updateHover: only the free stand-in of
                                                  // simGuiHudBase_m6q.cpp; no Tribes/fork/debug-build name)
   bool maskAt(HudMapMask *mask, int rot, int x, int y);   // 0x50e0c8 (GUESS 0.2)
   void centerInParent();                         // 0x50e35c (GUESS 0.2; 155th R14, from code/hudMapOrd_p.h / hudMapZoom_p.h; sources.py: recon only)
   void issueOrder(float x, float y);             // 0x512460 (GUESS 0.2: the click acts on the selection; defined in simGuiHudBase_ri3.cpp; 155th R14)
   void centerMap();                              // 0x50e2a4 (GUESS 0.2)
   void clearSelection();                         // 0x50e410 (GUESS 0.2)
   bool fits(Point2I size, Point2I pos);          // 0x50fb7c (GUESS 0.2; the first Point2I is the one tested for < 0)
   bool isBigger();                               // 0x512190 (GUESS 0.2: larger than the parent)
   void selectById(int unusedA, int unusedB, Int32 id);   // 0x512348 (GUESS 0.3; retail takes the id on the stack, edx and ecx unused)
   Int32 hitKind();                               // 0x512390 (GUESS 0.2)
   void resetView();                              // 0x512078 (GUESS 0.2)
   // Run H ha, request 3 (open since the 152nd): the functions the drafts spell as free functions with the map first, as members. Evidence:
   // survey_hudb_2026-12-05.md units 1 and 4; onRender 0x5101bc calls 0x5102fc, 0x510840, 0x510fb8, 0x510df4 and 0x5112b4 with this in
   // eax, the surface in edx and the Point2I offset on the stack (ecx carries leftovers, so it is no argument); the drafts' free forms
   // (simGuiHudBase_uh2/ui1/w1/w3/w4/vd3/z2/w2q_drawall.cpp) take the map as the first argument, which a member gets in eax. sources.py
   // for each name: recon drafts only, no Tribes/fork/debug-build match. All names GUESS 0.2 (the four unnamed ones 0.1). Declarations only.
   void renderLayer1(GFXSurface *sfc, Point2I offset);    // 0x5102fc (1348 B, GUESS 0.1; first call of onRender)
   void renderLayer2(GFXSurface *sfc, Point2I offset);    // 0x510840 (1460 B, GUESS 0.1)
   void renderLayer3(GFXSurface *sfc, Point2I offset);    // 0x510fb8 (764 B, GUESS 0.1; called third)
   void renderLayer4(GFXSurface *sfc, Point2I offset);    // 0x510df4 (452 B, GUESS 0.1; called fourth)
   void drawAllIcons(GFXSurface *sfc, Point2I offset);    // 0x5112b4 (GUESS 0.2)
   void drawIcon(GFXSurface *sfc, HudMapIcon *icon, GFXFont *font, int ox, int oy);   // 0x51137c (GUESS 0.2)
   void drawIcon(HudMapIcon *icon);                       // 0x50d6a4 (GUESS 0.2; simGuiHudBase_z2.cpp)
   float labelOverlapOf(HudMapIcon *icon);                // 0x50f894 (GUESS 0.2)
   void placeAllLabels();                                 // 0x50fc7c (GUESS 0.2)
   void labelPlace(HudMapIcon *icon, int dir, Point2I *out);   // 0x50fcdc (GUESS 0.2)
   void measureLabel(HudMapIcon *icon);                   // 0x50fe6c (GUESS 0.2)
   // hudbw15 (GUESS 0.1): the by-value Point2F -> Point2I scaling that retail 0x5102fc/0x510df4/0x510fb8 expand inline (copies of the point, two (int) conversions of x/y * pixelsPerUnit)
   Point2I toScreen(Point2F p) { return Point2I((int)(p.x * pixelsPerUnit), (int)(p.y * pixelsPerUnit)); }
   void projectAndPlace();                                // 0x50e41c (GUESS 0.2)
   void rebuildIcons();                                   // 0x50e8ec (stand-in name, GUESS 0.2; hudBase_w14_p.h)
};

};

#endif
