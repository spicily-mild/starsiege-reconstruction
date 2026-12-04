// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTickerControl (RTTI 544 B = 0x220, base ActiveCtrl) and SimGui::GuiTitleWin
// (RTTI 764 B = 0x2fc, base SimpleText). Private header of recon/program/code/simGuiTicker*.cpp (nothing else includes it).
// Class names are verified (RTTI); every member name and the helper functions' names are GUESSES (confidence 0.2-0.4, from the code shapes;
// no string names them). Written by the parallel run "ticker", 2026-11-26.
//
// GuiTickerControl layout (ctor 0x4dee88, onAdd 0x4def94, loadBitmaps 0x4df7f4, onPreRender 0x4df2a0, onWake 0x4df01c):
//   +0x1bc DWORD lastTick       GetTickCount at the last scroll step (onPreRender: 70 ms per pixel step)
//   +0x1c0 Int32 scrollY        <= 0, the pixel offset of the first entry
//   +0x1c4 Resource<GFXFont> font          tag 0x251e9
//   +0x1c8 Resource<GFXBitmap> icons[17]   [0] unused, [1..16] loaded from the 16 tags at 0x6d7068 (attribute |= 1)
//   +0x20c Resource<GFXBitmap> frame       tag 0x2713a, the border pieces drawn by renderFrame
//   +0x210 Vector<TickerEntry*> entries    (block size 5) the queued messages; element array at +0x21c
// TickerEntry (0x30 B, new'd by onWake): +0 id, +4 icon index, +8 text, +0xc Vector<Int32> starts(5),
// +0x1c Vector<Int32> lens(5), +0x2c Int32 height (wrapped text height + 8).
//
// GuiTitleWin layout (ctor 0x4dfb6c, setStyle 0x4e01d8, loadBitmaps 0x4e0248, read/write 0x4e059c/0x4e04e4):
//   +0x2e0 Resource<GFXBitmapArray> frameBma   tag 0x2981a (bmaTag) -> the title window frame bitmaps (attribute |= 1)
//   +0x2e4 Int32 barColor       0xf7 or 0xf9, set by setStyle
//   +0x2e8 Int32 capGap         ctor 0x1e (persisted, inspect field 0x62251)
//   +0x2ec bool showCaps        styles 2 and 3: caps drawn
//   +0x2f0 Int32 bmaTag         ctor 0x2981a
//   +0x2f4 Int32 topDelta       ctor 0 (persisted)
//   +0x2f8 Int32 style          ctor 2 (0..7, persisted; setStyle)
#ifndef _TICKERCTRL_P_H_
#define _TICKERCTRL_P_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include <g_barray.h>
#include "simGuiSimpleText.h"
#include "simGuiCanvas.h"
#include "simGuiTextWrap.h"
#include "console.h"
#include "simTagDictionary.h"
#include "simResource.h"
#include "resManager.h"
#include "tVector.h"
#include <string.h>

namespace SimGui
{

class GuiTickerControl : public ActiveCtrl
{
private:
   typedef ActiveCtrl Parent;

public:
   // retail 1.000: nested (RTTI 0x4cc3d8 Vector<SimGui::GuiTickerControl::TickerEntry *>; was SimGui::TickerEntry)
   struct TickerEntry
   {
      Int32 id;                     // +0 (renderEntries passes it to makeFileName: the date/time label; onWake: the event's +0x24)
      Int32 icon;                   // +4 index 0..16 into icons[]
      const char *text;             // +8 the event's message (+0xc of the event)
      Vector<Int32> starts;         // +0xc line start offsets (the wrapText output vector that the Tribes name calls lineLen)
      Vector<Int32> lens;           // +0x1c line lengths
      Int32 height;                 // +0x2c
      TickerEntry() : starts(5), lens(5) {}
   };
   Int32 lastTick;                       // +0x1bc (signed: the elapsed-time quotient is an idiv)
   Int32 scrollY;                        // +0x1c0
   Resource<GFXFont> font;               // +0x1c4
   Resource<GFXBitmap> icons[17];        // +0x1c8
   Resource<GFXBitmap> frame;            // +0x20c
   Vector<TickerEntry *> entries;        // +0x210

   GuiTickerControl();                   // 0x4dee88
   virtual ~GuiTickerControl();          // slot 7, 0x4deef8
   virtual bool onAdd();                 // slot 13, 0x4def94
   virtual void onRemove();              // slot 14, 0x4defc4
   virtual void onWake();                // slot 44, 0x4df01c
   virtual void onPreRender();           // slot 43, 0x4df2a0
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4df370
   void renderEntries(GFXSurface *sfc, Point2I offset);      // 0x4df3b4 (GUESS 0.3)
   void renderFrame(GFXSurface *sfc, Point2I offset);        // 0x4df568 (GUESS 0.3)
   void loadBitmaps();                   // 0x4df7f4 (GUESS 0.4)
   DECLARE_PERSISTENT(GuiTickerControl);
   Persistent::Base::Error write( StreamIO &sio, int, int );   // slot 1, 0x4df968
   Persistent::Base::Error read( StreamIO &sio, int, int );    // slot 0, 0x4df8b8
};

class GuiTitleWin : public SimpleText
{
private:
   typedef SimpleText Parent;

public:
   Resource<GFXBitmapArray> frameBma;    // +0x2e0
   Int32 barColor;                       // +0x2e4
   Int32 capGap;                         // +0x2e8
   bool showCaps;                        // +0x2ec
   char pad2ed[3];
   Int32 bmaTag;                         // +0x2f0
   Int32 topDelta;                       // +0x2f4
   Int32 style;                          // +0x2f8

   GuiTitleWin();                        // 0x4dfb6c
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4dfbc8
   void renderSmall(GFXSurface *sfc, Point2I offset);        // 0x4dfc38 (GUESS 0.3), styles 4..7
   void renderLarge(GFXSurface *sfc, Point2I offset);        // 0x4dfd7c (GUESS 0.3), styles 0..3
   void setStyle(Int32 s);               // 0x4e01d8 (GUESS 0.4)
   void loadBitmaps(Int32 tag);          // 0x4e0248 (GUESS 0.4)
   virtual bool onAdd();                 // slot 13, 0x4e0308
   virtual void onWake();                // slot 44, 0x4e0338
   void layout();                        // 0x4e0340 (GUESS 0.3)
   virtual bool pointInControl(Point2I &pt);   // slot 35, 0x4e04b8
   DECLARE_PERSISTENT(GuiTitleWin);
   Persistent::Base::Error write( StreamIO &sio, int, int );   // slot 1, 0x4e04e4
   Persistent::Base::Error read( StreamIO &sio, int, int );    // slot 0, 0x4e059c
   void inspectRead(Inspect *insp);      // slot 11, 0x4e0634
   void inspectWrite(Inspect *insp);     // slot 12, 0x4e071c
};

};

#endif //_TICKERCTRL_P_H_
