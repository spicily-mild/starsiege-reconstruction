// Reconstruction (retail 1.000), Starsiege-only: private header of recon/program/code/FearGuiIRCTextEdit.cpp (SimGui::GuiIRCTextEdit, the IRC
// window's input line; Tribes FearGui::FGIRCTextEdit, tribes/program/code/FearGuiIRCTextEdit.cpp, is a later and different form: it keeps one global
// history of 20 lines, retail 1.000 keeps a per-control Vector). RTTI 1136 B (0x470), base SimGui::GuiTextEdit (0x45c), vtable 0x6ce704 (69 slots:
// 0 read, 1 write, 7 dtor, 11 inspectRead, 12 inspectWrite, 59 onKeyDown), Responder vtable 0x6ce820 at +0x6c.
// Layout (constructor 0x4c3a18, onKeyDown, addHistory): +0x45c char historyLimit (the number of lines kept; inspect field 0x62269, read/write
// field, 0..25), +0x45d char (plain char = signed on Borland; a signed char made a movsx compare, 2026-11-26) historyPos (-1 = not browsing), +0x460 Vector<HistoryLine *> history (16 B).
// The GuiTextEdit declaration below is a copy of the one in guiTextEdit_p.h (which this file does not include: it lacks the constructor that retail
// 0x4e269c defines non-inline); a request for the lead is to add `GuiTextEdit();` there. All GuiIRCTextEdit member names are GUESSES (0.3-0.4).
#ifndef _IRCTEXTEDIT_P_H_
#define _IRCTEXTEDIT_P_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "simBase.h"
#include "simResource.h"
#include "simTagDictionary.h"
#include "simGuiCanvas.h"
#include "tVector.h"
#include <g_barray.h>
#include "simGuiTextEdit.h"
#include <string.h>

namespace SimGui
{

class GuiTextEdit : public TextEdit
{
private:
   typedef TextEdit Parent;

public:
   Resource<GFXFont> hFontEmpty;            // +0x43c
   Resource<GFXBitmapArray> frameBma;       // +0x440
   Int32 colour444, colour448, colour44c, colour450;   // +0x444..+0x450
   Int32 loseFocusMessage;                  // +0x454
   BYTE lastKey;                            // +0x458

   GuiTextEdit();                                       // 0x4e269c
   virtual bool onAdd();                                // slot 13, 0x4e2ae0
   virtual void onKeyDown(const Event &event);          // slot 59 (Responder slot 13), 0x4e2798
   virtual bool loseFirstResponder();                   // slot 60 (Responder slot 15), 0x4e270c
   virtual void onMouseEnter(const Event &event);       // slot 68 (Responder slot 4), 0x4e275c
   virtual void vfunc_58();                             // slot 58, 0x4e278c (GUESS name)
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4e2800
   void setColours(Int32 a, Int32 b, Int32 c, Int32 d); // 0x4e2734 (GUESS)
   void loadBitmaps(Int32 tag);                         // 0x4e2b44 (GUESS)
};

// One remembered line: a heap block holding the string pointer (addHistory 0x4c3c2c: new 4 B, strnew copy; trimming deletes the string then the block).
struct HistoryLine
{
   char *text;
   HistoryLine(const char *s) { if (s) { text = new char[strlen(s) + 1]; strcpy(text, s); } else text = NULL; }   // GUESS name HistoryLine
   ~HistoryLine() { delete [] text; }
};

class GuiIRCTextEdit : public GuiTextEdit
{
private:
   typedef GuiTextEdit Parent;

public:
   char historyLimit;                       // +0x45c
   char historyPos;                         // +0x45d
   Vector<HistoryLine *> history;           // +0x460

   GuiIRCTextEdit();                                                    // 0x4c3a18
   virtual ~GuiIRCTextEdit();                                           // 0x4c3a50 (slot 7)
   virtual void onKeyDown(const Event &event);                          // 0x4c3b28 (slot 59)
   virtual void inspectRead(Inspect *insp);                             // 0x4c3d24 (slot 11)
   virtual void inspectWrite(Inspect *insp);                            // 0x4c3d70 (slot 12)
   virtual Persistent::Base::Error read(StreamIO &sio, int version, int user);    // 0x4c3db0 (slot 0)
   virtual Persistent::Base::Error write(StreamIO &sio, int version, int user);   // 0x4c3e08 (slot 1)
   void addHistory(const char *line);                                   // 0x4c3c2c (GUESS name, see IRCTextEdit_dc in dlgIRCChat_p.h)
   DECLARE_PERSISTENT(GuiIRCTextEdit);
};

};
#endif
