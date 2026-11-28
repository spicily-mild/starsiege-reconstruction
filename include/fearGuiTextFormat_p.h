// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTextWrap (a TextWrap with a focus frame) and SimGui::GuiTextFormat (the retail
// TextFormat subclass of the gui screens, with a coloured box). Private header of recon/program/code/fearGuiTextFormat*.cpp (nothing else
// includes it). Class names are from the retail RTTI (verified); member names are GUESSES (0.2-0.3), chosen from the code.
// Sources read first (scripts/sources.py GuiTextWrap, TextWrap, ignoreClick, GuiIRCActiveTextFormat): the Tribes file the brief points at
// (tribes/program/code/fearGuiTextFormat.cpp: FGTextFormat with onAdd/setScriptValue, write/read of a version int) has NO counterpart in
// retail 1.000 (no strings, other functions); the retail code is the sibling of GuiEncyEntry / GuiScanxEntry (guiEncyEntry_p.h).
//
// RTTI (verified): SimGui::GuiTextWrap 540 B (0x21c), base SimGui::TextWrap@0, vtable 0x6db0a4 (62 slots), Responder vtable 0x6db1a4 at +0x6c.
// Constructor 0x4ff88c (not in these parts): TextWrap::TextWrap, vtables, +0x210 = 0, onSelectedCursorTag +0x1b0 = 0x224d6, lineSpacing
// +0x1d8 = 0, inset +0x200 = (5, 4), active +0x1b4 = 1, +0x210 reloaded as Resource (unlock old, store 0), +0x214 = 0.
//   +0x20c TextWrap::textVPosDelta (the base's, persisted here after nine unused dwords; inspect tag IDITG_ALIGNMENT as the base's alignment)
//   +0x210 Resource<GFXBitmap> frame   loadByTag 0x2713a in onAdd, drawn by onRender while this is the first responder (as GuiEncyEntry::frame)
//   +0x214 bool ignoreMouse  GUESS 0.3: onMouseDown/onMouseUp take the sibling's click path when set (the constructor clears it)
//   +0x218 (4 B, never touched)
// SimGui::GuiTextFormat 764 B (0x2fc), base SimGui::TextFormat@0 (0x2fc): this file's functions are onRender 0x4fff3c (the Control box:
// mbOpaque +0x74 / fillColor +0x76, mbBoarder +0x75 / boarderColor +0x79, then TextFormat::onRender 0x5b8ec4), inspectRead 0x50001c and
// inspectWrite 0x500084 (ten (font tag, ...) pairs of the base's font table at +0x1c0, 8 B apart), write 0x5000e4 and read 0x50023c.
#ifndef _FEARGUITEXTFORMAT_P_H_
#define _FEARGUITEXTFORMAT_P_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "simGuiTextWrap.h"
#include "simGuiTextFormat.h"
#include "simGuiCanvas.h"
#include "simResource.h"

namespace SimGui
{

class GuiTextWrap : public TextWrap
{
private:
   typedef TextWrap Parent;
public:
   Resource<GFXBitmap> frame;           // +0x210
   bool ignoreMouse;                    // +0x214 (GUESS 0.3)
   Int32 value;                         // +0x218 (TextWrap is 0x210 = 528 B: waitRoomDelegate_p.h); never touched here; the briefing (guiMisBriefController_p.h) stores
                                        //   the row's index in it (objective number, drop point number): name from there, GUESS 0.3; was pad218
   GuiTextWrap();                                                              // 0x4ff88c (out of line: debriefDelegate, simGuiMisBriefController call it)

   virtual bool onAdd();                                                       // slot 13, 0x4ff900
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4ff944
   virtual void inspectRead(Inspect *insp);                                    // slot 11, 0x4ffbf4
   virtual void inspectWrite(Inspect *insp);                                   // slot 12, 0x4ffc30
   virtual void onMouseDown(const Event &event);                               // slot 54, 0x4ffe20
   virtual void onMouseUp(const Event &event);                                 // slot 55, 0x4ffe70
   Persistent::Base::Error write( StreamIO &sio, int, int );                   // slot 1, 0x4ffc70
   Persistent::Base::Error read( StreamIO &sio, int, int );                    // slot 0, 0x4ffd5c
};

class GuiTextFormat : public TextFormat
{
private:
   typedef TextFormat Parent;
public:
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4fff3c
   virtual void inspectRead(Inspect *insp);                                    // slot 11, 0x50001c
   virtual void inspectWrite(Inspect *insp);                                   // slot 12, 0x500084
   Persistent::Base::Error write( StreamIO &sio, int, int );                   // slot 1, 0x5000e4
   Persistent::Base::Error read( StreamIO &sio, int, int );                    // slot 0, 0x50023c
};

};

#endif //_FEARGUITEXTFORMAT_P_H_
