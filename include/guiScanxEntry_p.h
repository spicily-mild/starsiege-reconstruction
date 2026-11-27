// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiScanxEntry, ONE scan entry of the campaign's scan list shown as a box (kind icon,
// the entry's file name as title, the wrapped description text, a frame while pressed). Private header of recon/program/code/simGuiScanxEntry*.cpp
// (nothing else includes it). The class name is from the retail RTTI (verified; the queue and the xref table also call the constructor's class
// GuiEncyEntry: a label clash of the tables, the RTTI of vtable 0x6db348 names GuiScanxEntry); every member and function name is a GUESS (0.3).
//
// RTTI (verified): SimGui::GuiScanxEntry 536 B (0x218), base SimGui::ActiveCtrl@0 (0x1bc), vtable 0x6db348 (63 slots; slot 62 onMessage is new),
// Responder vtable 0x6db44c at +0x6c. Layout evidence (constructor 0x5011fc, setEntry 0x5012e4, layoutText 0x501404, measure 0x5014f0, draw 0x5015cc-0x501814):
//   +0x1bc Int32 fontTag        ctor 0x251df (the scan list's font tag too); persisted; inspector IDITG_FONTNAME_TAG (0x10c8f2)
//   +0x1c0 Int32 scanId         setEntry arg 3; argument of makeFileName (0x553650) for the title
//   +0x1c4 const char *text     setEntry stack arg; wrapText input
//   +0x1c8 bool pressed         onAction sets, message 0x1fbdd clears
//   +0x1cc Resource<GFXFont> font          loaded from fontTag (setFont 0x501474)
//   +0x1d0 Resource<GFXBitmap> icon        loaded by kind in setEntry (tag table = the scan list's icon tags)
//   +0x1d4 Resource<GFXBitmap> frame       tag 0x2713a, onAdd
//   +0x1d8 (4 B, never touched)
//   +0x1dc Int32 lineSpacing    ctor 0; persisted; IDITG_LINE_SPACING (0x10ca3e)
//   +0x1e0 Vector<Int32> lineStart         16 B; count at +0 (the loops read it), array at +0xc (offset of each wrapped line in text)
//   +0x1f0 Vector<Int32> lineLen           16 B; array at +0x1fc (length of each line: third strncpy argument in drawLines 0x5016f0)
//   +0x200 Point2I inset        ctor (4, 6)
//   +0x208 Point2I frameInset   ctor (0, 1)
//   +0x210 Int32 textDelta      ctor 4 (baseline correction of the title)
//   +0x214 (4 B, never touched)
// The text is wrapped by SimGui::wrapText (0x5cc1a4, simGuiTextWrap.cpp) exactly as in Tribes TextWrap::setUpdate.
#ifndef _GUISCANXENTRY_P_H_
#define _GUISCANXENTRY_P_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "simGuiActiveCtrl.h"
#include "simGuiCanvas.h"
#include "simResource.h"
#include "tVector.h"

namespace SimGui
{

void wrapText(GFXFont *font, const char *txt, Int32 lineWidth, Vector<Int32> &startLineOffset, Vector<Int32> &lineLen);

class GuiScanxEntry : public ActiveCtrl
{
private:
   typedef ActiveCtrl Parent;

public:
   Int32 fontTag;                       // +0x1bc
   Int32 scanId;                        // +0x1c0
   const char *text;                    // +0x1c4
   bool pressed;                        // +0x1c8
   Resource<GFXFont> font;              // +0x1cc
   Resource<GFXBitmap> icon;            // +0x1d0
   Resource<GFXBitmap> frame;           // +0x1d4
   Int32 pad1d8;                        // +0x1d8
   Int32 lineSpacing;                   // +0x1dc
   Vector<Int32> lineStart;             // +0x1e0
   Vector<Int32> lineLen;               // +0x1f0
   Point2I inset;                       // +0x200
   Point2I frameInset;                  // +0x208
   Int32 textDelta;                     // +0x210
   Int32 pad214;                        // +0x214

   GuiScanxEntry();                                                    // 0x5011fc (not in this part)
   void setEntry(Int32 kind, Int32 id, const char *txt);               // 0x5012e4 (GUESS 0.3)
   void layoutText();                                                  // 0x501404 (GUESS 0.3)
   void editResized();                                                 // 0x501460 (slot 31)
   void setFont(Int32 tag);                                            // 0x501474
   void resize(const Point2I &newPosition, const Point2I &newExtent);  // 0x5014b4 (slot 32)
   virtual DWORD onMessage(SimObject *sender, DWORD msg);              // 0x5014c8 (slot 62)
   Int32 measureHeight();                                              // 0x5014f0 (GUESS 0.3)
   void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // 0x50158c (slot 30)
   void drawIcon(GFXSurface *sfc, Point2I &offset);                    // 0x5015cc (GUESS 0.3)
   void drawTitle(GFXSurface *sfc, Point2I &offset);                   // 0x501638 (GUESS 0.3)
   void drawLines(GFXSurface *sfc, Point2I &offset);                   // 0x5016f0 (GUESS 0.3)
   void drawFrame(GFXSurface *sfc, Point2I &offset);                   // 0x501814 (GUESS 0.3)
   bool onAdd();                                                       // 0x501aec (slot 13)
   void onAction();                                                    // 0x501b3c (slot 52)
   void inspectRead(Inspect *insp);                                    // 0x501b5c (slot 11)
   void inspectWrite(Inspect *insp);                                   // 0x501bcc (slot 12)
   DECLARE_PERSISTENT(GuiScanxEntry);
   Persistent::Base::Error write( StreamIO &sio, int, int );           // 0x501c44 (slot 1)
   Persistent::Base::Error read( StreamIO &sio, int, int );            // 0x501ca0 (slot 0; swapped twin)
};

};

#endif //_GUISCANXENTRY_P_H_
