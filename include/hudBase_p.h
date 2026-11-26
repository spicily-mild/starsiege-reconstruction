//------------------------------------------------------------------------------
// Reconstruction (retail 1.000), Starsiege-only. Private header of simGuiHudBase*.cpp (nothing else includes it): SimGui::HudBaseCtrl (488 B,
// vtable 0x6dd4bc, 66 slots) and SimGui::HudSimpleText (632 B, vtable 0x6dd61c, 67 slots) with their members NAMED, and SimGui::HudMapView.
// Names are GUESSES (0.2-0.3); class names are retail RTTI. It re-declares HudBaseCtrl / HudSimpleText because the shared simGuiHud.h hides
// 0x1d4-0x1e0 in a pad and simGuiHud2.h hides the title sets in pads (sources.py HudBaseCtrl / HudSimpleText, 2026-11-26): this header copies those
// declarations (same virtual order, so every slot keeps its number) and fills the pads. A request to move the names into the shared headers is in the report.
//
// Layout evidence (retail 1.000):
//  HudBaseCtrl (ctor 0x50c118): 0x1bc bool (1: the control is sized against the HUD manager 0x28b, 0: against the canvas content control),
//   0x1c0/0x1c4 hudScale (0.5, 0.5; position of the control as a fraction of the free room, slot 63 clamps to 0..1 and stores it in the layout
//   object 0x27b), 0x1c8 bool (draggable, written by slot 64), 0x1cc int mode (1), 0x1d0 bool (a drag is running), 0x1d4/0x1d8 mouse point where the
//   drag began (onMouseDown 0x50c528), 0x1dc/0x1e0 scale then (Point2F), 0x1e4 int meter index (read by inspectRead, 0..0x11).
//  HudSimpleText (ctor 0x50c968): two sets of 0x1c bytes at 0x1e8 (size 8, font tag 0x1f0, bitmap tag 0x1f4, an int 0x1f8, two Resources 0x1fc/0x200),
//   title tag 0x220, text 0x224 (0x54 B; the first byte is cleared by the constructor), total 0x278.
//------------------------------------------------------------------------------
#ifndef _HUDBASE_P_H_
#define _HUDBASE_P_H_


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

namespace SimGui
{

class HudBaseCtrl : public ActiveCtrl
{
private:
   typedef ActiveCtrl Parent;
public:
   DECLARE_PERSISTENT(HudBaseCtrl);   // getClass 0x4c5cac
   bool hudFlag1bc;            // 0x1bc (1)
   Point2F hudScale;           // 0x1c0 (0.5, 0.5)
   bool hudFlag1c8;            // 0x1c8
   Int32 hudMode;              // 0x1cc (1)
   bool hudFlag1d0;            // 0x1d0
   Point2I dragStart;          // 0x1d4 (GUESS 0.3)
   Point2F dragScale;          // 0x1dc (GUESS 0.3)
   Int32 hudInt1e4;            // 0x1e4

   HudBaseCtrl();
   virtual bool onAdd();
   virtual void onRemove();
   virtual void inspectRead(Inspect *insp);
   virtual void inspectWrite(Inspect *insp);
   virtual Persistent::Base::Error read(StreamIO &sio, int a, int b);    // 0x50c7dc
   virtual Persistent::Base::Error write(StreamIO &sio, int a, int b);   // 0x50c780
   virtual void resize(const Point2I &newPosition, const Point2I &newExtent);  // slot 32, 0x50c4a8
   virtual Int32 getMouseCursorTag();            // slot 40, 0x50c708
   virtual void onMouseDown(const Event &event); // slot 54, 0x50c528
   virtual void onMouseUp(const Event &event);   // slot 55, 0x50c5a8
   virtual void onMouseDragged(const Event &event);  // slot 56, 0x50c5dc
   virtual bool hudSlot62(Point2I);
   virtual void hudSlot63(Point2F);
   virtual void hudSlot64(bool);
   virtual void hudSlot65(int);
};

// One of the two sets of a HudSimpleText (and HudTitleWin): the font and bitmap tags and the loaded resources.
struct HudTextSet
{
   Point2I size;                 // +0 (0x1e8)
   Int32 fontTag;                // +8 (0x1f0)
   Int32 bitmapTag;              // +0xc (0x1f4)
   Int32 setInt;                 // +0x10 (0x1f8)
   Resource<GFXFont> font;       // +0x14 (0x1fc)
   Resource<GFXBitmap> bitmap;   // +0x18 (0x200)
};

class HudSimpleText : public HudBaseCtrl
{
public:
   DECLARE_PERSISTENT(HudSimpleText);   // getClass 0x4c5cb4
   HudTextSet sets[2];               // 0x1e8
   Int32 titleTag;                   // 0x220
   char text[0x54];                  // 0x224
   HudSimpleText();                  // 0x50c968
   virtual Persistent::Base::Error read(StreamIO &sio, int a, int b);    // slot 0, 0x50cd70
   virtual Persistent::Base::Error write(StreamIO &sio, int a, int b);   // slot 1, 0x50ccac
   virtual void inspectRead(Inspect *insp);      // slot 11, 0x50ce3c
   virtual void inspectWrite(Inspect *insp);     // slot 12, 0x50cf88
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x50d0dc
   virtual Int32 getMouseCursorTag();            // slot 40, 0x50b9c8
   virtual void hudSlot65(int);                  // slot 65, 0x50c9f8
   virtual bool onAdd();                         // slot 13, 0x50ca4c
   void onMouseEnter(const Event &event);        // 0x50cbac (Responder override, slot 66)
   void loadSets();                              // 0x50ca78 (GUESS 0.3)
   void setTitle(Int32 tag);                     // 0x50cb70 (GUESS 0.3)
   void setText(const char *s);                  // 0x50cb48 (GUESS 0.3)
   void update();                                // 0x50cbe4 (GUESS 0.3)
};

// ---- SimGui::HudMapView (RTTI 592 B = 0x250, base SimGui::Control, vtable 0x6ddba4, 56 slots; ctor 0x50d31c; second vtable (+0x6c) 0x6ddc8c) ----
// Layout evidence (retail ctor 0x50d31c and the functions of 0x50d31c-0x5134c0; every name is a GUESS 0.2): Vector<Icon> at 0x1ac (element 0x60 B, block size 5: the ctor
// calls the Vector ctor 0x5132fc), Vector<Icon *> at 0x1bc (ctor 0x5133e4), 0x1cc bool, 0x1d0-0x200 Resource handles (onAdd 0x51157c loads mapIconNav.pba ... by name),
// 0x204 bool, 0x210 int zoom (0..7, table 0x6dd7c0), 0x214/0x218 float (1.0; 0x218 = table[zoom], the pixels per map unit), 0x220/0x224 float map centre (512.0),
// 0x228 bool a right-button drag is running, 0x22c/0x230 the mouse point where it began, 0x234 bool dirty, 0x238/0x23c font Resources (chosen by hudCanvasLarge),
// 0x248 Icon * (under the mouse), 0x24c Icon * (selected).
// Icon (0x60 B): +0 id, +4 flags, +8/+0xc float position, +0x18/+0x1c screen position, +0x20 visible, +0x24/+0x28 ints, +0x2c/+0x30 label position, +0x34/+0x38 label size,
// +0x44 kind byte, +0x48 bool, +0x4c int, +0x50 int, +0x54/+0x58 two bitmap pointers.
int mapKindIndex(unsigned char kind);               // 0x4194c4 (GUESS 0.2)
extern unsigned char mapKindMask[];                // 0x71e074 (GUESS 0.2)

struct HudMapIcon
{
   Int32 id;                // +0
   unsigned flags;          // +4
   float x, y;              // +8, +0xc
   Int32 pad10, pad14;      // +0x10, +0x14
   Int32 screenX, screenY;  // +0x18, +0x1c
   Int32 visible;           // +0x20
   Int32 int24, int28;      // +0x24, +0x28
   Int32 labelX, labelY;    // +0x2c, +0x30
   Int32 labelW, labelH;    // +0x34, +0x38
   Int32 pad3c, pad40;      // +0x3c, +0x40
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
   Vector<HudMapIcon> icons;         // 0x1ac
   Vector<HudMapIcon *> iconPtrs;    // 0x1bc
   bool flag1cc;                     // 0x1cc
   Resource<GFXBitmap> res1d0;       // 0x1d0
   char pad1d4[0x204 - 0x1d4];
   bool flag204;                     // 0x204
   char pad205[0x210 - 0x205];
   Int32 zoom;                       // 0x210
   float float214;                   // 0x214
   float pixelsPerUnit;              // 0x218
   char pad21c[0x220 - 0x21c];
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
   bool maskAt(HudMapMask *mask, int rot, int x, int y);   // 0x50e0c8 (GUESS 0.2)
   void centerMap();                              // 0x50e2a4 (GUESS 0.2)
   void clearSelection();                         // 0x50e410 (GUESS 0.2)
   bool fits(Point2I size, Point2I pos);          // 0x50fb7c (GUESS 0.2; the first Point2I is the one tested for < 0)
   bool isBigger();                               // 0x512190 (GUESS 0.2: larger than the parent)
   void selectById(int unusedA, int unusedB, Int32 id);   // 0x512348 (GUESS 0.3; retail takes the id on the stack, edx and ecx unused)
   Int32 hitKind();                               // 0x512390 (GUESS 0.2)
   void resetView();                              // 0x512078 (GUESS 0.2)
};

};

#endif
