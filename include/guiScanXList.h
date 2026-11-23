// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiScanXList, the scrolling list of "scan" entries of the campaign
// (read from a scanx file by the Delegate code at retail 0x52c550; console commands scanXLoad/scanXWrite/scanXFlush/scanXEcho,
// 0x554998). Private header of recon/program/code/guiScanXList*.cpp (nothing else includes it). The class name is from the retail RTTI
// (verified); every member and function name is a GUESS (confidence 0.3).
//
// RTTI (verified): SimGui::GuiScanXList 528 B (0x210), base SimGui::ActiveCtrl (0x1bc, Tribes layout), vtable 0x6dbfe0 (62 slots),
// Responder vtable 0x6dc0e0 at +0x6c. Layout evidence (constructor 0x50702c, loadResources 0x5070b0, onRender 0x50759c):
//   +0x1bc  Resource<GFXFont> font          (tag 0x251df; drawText_p / line height 0x507...)
//   +0x1c0  Resource<GFXBitmap> icon[17]    (element 0 unused; 1..16 loaded from the tag table at retail 0x6dbf84, flag bit 1 of the bitmap
//                                            attribute word (+0x30) set; the constructor builds the array by the vector-new helper)
//   +0x204  Resource<GFXBitmap> frame       (tag 0x2713a; its four corner bitmaps are drawn flipped around the selected row)
//   +0x208  Int32 numShown                  (index one past the last entry whose id is not above the campaign's upper limit: onWake)
//   +0x20c  Int32 selected                  (the highlighted entry; mouse and Up/Down keys change it)
// The entries are the global list at retail 0x72b7a8 (a Vector<ScanXEntry *>: count +0, array at 0x72b7b4), built by the Delegate code;
// ScanXEntry is laid out from that reader (0x52c550).
#ifndef _GUISCANXLIST_H_
#define _GUISCANXLIST_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "simGuiActiveCtrl.h"
#include "simGuiCanvas.h"
#include "simResource.h"
#include "tVector.h"

struct ScanXEntry                // 0x2c B (reader 0x52c550); names GUESSES (0.3)
{
   char  used;                   // +0x00 (set to 1 by the reader)
   char  pad1[0xb];              // +0x01 (not touched here)
   char *text1;                  // +0x0c (first text block)
   char *text2;                  // +0x10 (second text block: the detail lines are cut out of it)
   Int32 height;                 // +0x14 (row height in pixels)
   Int32 lineCount;              // +0x18 (number of detail lines)
   Int32 *lineStart;             // +0x1c (offset of each line in text2)
   Int32 *lineLen;               // +0x20 (length of each line)
   Int32 id;                     // +0x24 (compared with the campaign limits; also the argument of makeFileName)
   Int32 tag;                    // +0x28 (the entry kind: picks the icon and the description string)
};

extern Vector<ScanXEntry *> scanXEntries;     // retail 0x72b7a8 (GUESS 0.3)
extern void makeFileName(int id, char *out);  // 0x553650 (SaveGame_p1.cpp)

namespace SimGui
{

class GuiScanXList : public ActiveCtrl
{
private:
   typedef ActiveCtrl Parent;

public:
   Resource<GFXFont> font;             // +0x1bc
   Resource<GFXBitmap> icon[17];       // +0x1c0
   Resource<GFXBitmap> frame;          // +0x204
   Int32 numShown;                     // +0x208
   Int32 selected;                     // +0x20c

   GuiScanXList();                                                     // 0x50702c
   bool onAdd();                                                       // 0x50708c (slot 13)
   void loadResources();                                               // 0x5070b0
   GFXBitmap *iconFor(int tag);                                        // 0x507174
   int descriptionTag();                                               // 0x507390
   void onWake();                                                      // 0x5074a4 (slot 44, Control::onWake)
   void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // 0x50759c (slot 30)
   void drawSelection(GFXSurface *sfc, RectI r);                       // 0x507844
   void onMouseDown(const Event &event);                               // 0x507a5c (slot 54)
   void onMouseUp(const Event &event);                                 // 0x507b0c (slot 55)
   void onKeyDown(const Event &event);                                 // 0x507b40 (slot 59)
   void scrollToSelection();                                           // 0x507bd0

   DECLARE_PERSISTENT(GuiScanXList);
   Persistent::Base::Error write( StreamIO &sio, int, int );           // 0x507d14 (slot 1)
   Persistent::Base::Error read( StreamIO &sio, int, int );            // 0x507c64 (slot 0)
};

};

#endif //_GUISCANXLIST_H_
