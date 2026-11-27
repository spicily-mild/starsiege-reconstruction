// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiEncyEntry, ONE encyclopedia entry box (the entry's file name as title, the wrapped
// text under it, a frame while pressed). Private header of recon/program/code/simGuiEncyEntry*.cpp (nothing else includes it). Sibling of
// GuiScanxEntry (guiScanxEntry_p.h; the same code with the icon bitmap left out). Class name from the retail RTTI (verified); every member and
// function name is a GUESS (0.3), copied from the sibling.
//
// RTTI (verified): SimGui::GuiEncyEntry 532 B (0x214), base SimGui::ActiveCtrl@0 (0x1bc), vtable 0x6db1f4 (63 slots; slot 62 onMessage new),
// Responder vtable 0x6db2f8 at +0x6c. Layout evidence (constructor 0x500664, layoutText 0x500758, drawTitle 0x500a08, drawLines 0x500ab4,
// drawFrame 0x500bdc, inspectRead 0x500f24, write 0x50100c):
//   +0x1bc Int32 fontTag        ctor 0x251df; persisted; IDITG_FONTNAME_TAG (0x10c8f2)
//   +0x1c0 Int32 entryId        argument of makeFileName (0x553650) for the title
//   +0x1c4 const char *text     wrapText input
//   +0x1c8 bool pressed         onAction sets, message 0x1fbdd clears
//   +0x1cc Resource<GFXFont> font          loaded from fontTag
//   +0x1d0 Resource<GFXBitmap> frame       tag 0x2713a, onAdd
//   +0x1d4 (4 B, never touched)
//   +0x1d8 Int32 lineSpacing    ctor 0; persisted; IDITG_LINE_SPACING (0x10ca3e)
//   +0x1dc Vector<Int32> lineStart   16 B, count at +0, array at +0xc (wrapText's 5th argument)
//   +0x1ec Vector<Int32> lineLen     16 B, array at +0x1f8 (wrapText's 4th argument; drawLines uses its array as the line lengths)
//   +0x1fc Point2I inset        ctor (8, 4)
//   +0x204 Point2I frameInset   ctor (2, 3)
//   +0x20c Int32 textDelta      ctor 1
//   +0x210 (4 B, never touched)
#ifndef _GUIENCYENTRY_P_H_
#define _GUIENCYENTRY_P_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "simGuiActiveCtrl.h"
#include "simGuiCanvas.h"
#include "simResource.h"
#include "tVector.h"

extern void makeFileName(int id, char *out);  // 0x553650 (SaveGame_p1.cpp)

namespace SimGui
{

void wrapText(GFXFont *font, const char *txt, Int32 lineWidth, Vector<Int32> &startLineOffset, Vector<Int32> &lineLen);

class GuiEncyEntry : public ActiveCtrl
{
private:
   typedef ActiveCtrl Parent;

public:
   Int32 fontTag;                       // +0x1bc
   Int32 entryId;                       // +0x1c0
   const char *text;                    // +0x1c4
   bool pressed;                        // +0x1c8
   Resource<GFXFont> font;              // +0x1cc
   Resource<GFXBitmap> frame;           // +0x1d0
   Int32 pad1d4;                        // +0x1d4
   Int32 lineSpacing;                   // +0x1d8
   Vector<Int32> lineStart;             // +0x1dc
   Vector<Int32> lineLen;               // +0x1ec
   Point2I inset;                       // +0x1fc
   Point2I frameInset;                  // +0x204
   Int32 textDelta;                     // +0x20c
   Int32 pad210;                        // +0x210

   GuiEncyEntry();                                                     // 0x500664 (not in a part)
   void setEntry(Int32 id, const char *txt);                           // 0x500744 (GUESS 0.3)
   Int32 measureHeight();                                              // inline (GUESS 0.3)
   Int32 fw();                                                         // inline helpers of drawFrame (GUESS 0.2)
   Int32 fh();
   void layoutText();                                                  // 0x500758 (GUESS 0.3)
   void editResized();                                                 // 0x500820 (slot 31)
   void setFont(Int32 tag);                                            // 0x500834
   void resize(const Point2I &newPosition, const Point2I &newExtent);  // 0x500874 (slot 32)
   virtual DWORD onMessage(SimObject *sender, DWORD msg);              // 0x500888 (slot 62)
   void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // 0x5008b0 (slot 30)
   void drawBox(GFXSurface *sfc, Point2I &offset);                     // 0x5008f0 (GUESS 0.3)
   void drawTitle(GFXSurface *sfc, Point2I &offset);                   // 0x500a08 (GUESS 0.3)
   void drawLines(GFXSurface *sfc, Point2I &offset);                   // 0x500ab4 (GUESS 0.3)
   void drawFrame(GFXSurface *sfc, Point2I &offset);                   // 0x500bdc (GUESS 0.3)
   bool onAdd();                                                       // 0x500eb4 (slot 13)
   void onAction();                                                    // 0x500f04 (slot 52)
   void inspectRead(Inspect *insp);                                    // 0x500f24 (slot 11)
   void inspectWrite(Inspect *insp);                                   // 0x500f94 (slot 12)
   DECLARE_PERSISTENT(GuiEncyEntry);
   Persistent::Base::Error write( StreamIO &sio, int, int );           // 0x50100c (slot 1)
   Persistent::Base::Error read( StreamIO &sio, int, int );            // 0x501068 (slot 0; swapped twin)
};

};

#endif //_GUIENCYENTRY_P_H_
