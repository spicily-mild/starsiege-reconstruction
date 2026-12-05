// Reconstruction (retail 1.000), Starsiege-only: private header of simGuiTextEdit*.cpp (SimGui::GuiTextList and, later, the GuiTextEdit family).
// Nothing else includes it. It re-declares SimGui::GuiTextList (RTTI 768 B = 0x300, base SimpleText 0x2e0, vtable 0x6d7ae8, 68 slots) with the
// members guiIRCListBox.h gave it (that header is shared and declares only what the IRC list boxes use) plus every function of retail
// 0x4e2cac-0x4e3b94 (sources.py GuiTextList: recon/include/guiIRCListBox.h, waitRoomDelegate_p.h, optionsDelegate_t.h, dlgIRCChat_p.h all
// declare parts of it; the member names of those headers are kept where they exist, the rest are GUESSES 0.3).
// Layout (ctor 0x4e349c, onAdd 0x4e2d94): +0x2e0 Vector<Entry> textList (size at +0x2e0, array +0x2ec, Entry = 12 B: stdTag, text, data),
//  +0x2f0 bool enumerate, +0x2f1 bool noDuplicates (ctor sets 1), +0x2f4 Resource<GFXFont> hBmpSelected (the marker bitmap resource
//  loaded by tag 0x27110 in onAdd, GUESS), +0x2f8 selectedRow (-1), +0x2fc cellHeight (set by onWake from the font: height * ... + 8).
#ifndef _GUITEXTEDIT_P_H_
#define _GUITEXTEDIT_P_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "simResource.h"
#include "simTagDictionary.h"
#include "simGuiSimpleText.h"
#include "simGuiCanvas.h"
#include "tVector.h"
#include <g_barray.h>
#include "resManager.h"
#include "simGuiTextEdit.h"       // the Tribes TextEdit (retail size 1084 B = 0x43c, RTTI SimGui::TextEdit)

#include "soundFX.h"              // Sfx::Manager::play(DWORD) 0x5af408 (was a stand-in declaration here until 2026-11-28: it clashed with soundFX.h, W-050)

namespace SimGui
{

class GuiTextList : public SimpleText
{
private:
   typedef SimpleText Parent;

public:
   struct Entry
   {
      Int32 stdTag;
      char *text;
      void *data;
   };

   Vector<Entry> textList;       // +0x2e0
   bool enumerate;               // +0x2f0
   bool noDuplicates;            // +0x2f1
   Resource<GFXBitmap> hBmpSelected;   // +0x2f4 (GUESS; was hFontSelected in guiIRCListBox.h: loaded by tag 0x27110 and drawn with drawBitmap2d, BMA_TRANSPARENT set by onAdd)
   Int32 selectedRow;            // +0x2f8
   Int32 cellHeight;             // +0x2fc

   GuiTextList();                // 0x4e349c

   virtual bool onAdd();                          // slot 13, 0x4e2d94
   virtual void onRemove();                       // slot 14, 0x4e3488
   virtual void onWake();                         // slot 44, 0x4e321c
   virtual Int32 scroll_Line_V();                 // slot 48, 0x4e32ec
   virtual void onMouseDown(const Event &event);  // slot 54, 0x4e2de8
   virtual void onKeyDown(const Event &event);    // slot 59, 0x4e2fb0
   virtual bool becomeFirstResponder();           // slot 61, 0x4e3984
   virtual void vfunc_68(Entry &entry);           // slot 66, 0x4e2d84 (GUESS name freeEntry: deletes entry.text; guiIRCListBox.h has it without the argument)
   virtual void onKeyRepeat(const Event &event);  // slot 67, 0x4e2f90 (169th: was vfunc_69; the Responder thunk 0x4d5670 of GuiIRCChannelListBox sits in the onKeyRepeat slot, before onKeyUp; it calls onKeyDown when first responder: name a GUESS 0.7)
   void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4e3044
   void inspectRead(Inspect *insp);               // slot 11, 0x4e3440
   void inspectWrite(Inspect *insp);              // slot 12, 0x4e33e8
   DECLARE_PERSISTENT(GuiTextList);
   Persistent::Base::Error write( StreamIO &sio, int, int );   // slot 1, 0x4e32f4
   Persistent::Base::Error read( StreamIO &sio, int, int );    // slot 0, 0x4e3350

   Entry createEntry(int stdTag, const char *text);   // 0x4e2cac (swapped twin GuiTextList_4e2c90.cpp, there as TextList2_g; GUESS name)
   void moveSelection(int dir);                       // 0x4e2e20 (GUESS: 1 = down, else up; scrolls the selection into view)
   void updateSize();                                 // 0x4e3004 (GUESS)
   void clear();                                      // 0x4e3260 (name from dlgIRCChat_p.h)
   int findEntry(const char *text);                   // 0x4e3280 (swapped twin, there under the name TextList_g)
   void sort();                                       // 0x4e32c0 (GUESS)
   int getNumEntries();                               // 0x4e3504
   void insertEntry(int stdTag);                      // 0x4e350c (GUESS: at the front)
   void insertEntry(const char *text);                // 0x4e359c (GUESS: at the front)
   void addEntry(int stdTag);                         // 0x4e3630 (GUESS)
   void addEntry(const char *text);                   // 0x4e36b0
   void removeFirst();                                // 0x4e3730 (GUESS)
   void removeLast();                                 // 0x4e37bc (GUESS)
   void setSelected(int index);                       // 0x4e3838
   int getSelectedIndex();                            // 0x4e3884
   const char *getSelectedText();                     // 0x4e388c
   int getSelectedTag();                              // 0x4e38c4 (GUESS)
   void removeSelected();                             // 0x4e38e0 (GUESS)
   const char *getEntryText(int index);               // 0x4e39a8 (GUESS)
   void removeEntry(int index);                       // 0x4e39c8 (GUESS)
};


// SimGui::GuiTextEdit (RTTI 1116 B = 0x45c, base TextEdit 0x43c, vtable 0x6d797c, 69 slots): the Starsiege text field with a bitmap frame.
// Layout from 0x4e2734 / 0x4e2ae0 / 0x4e2b44 / 0x4e2800 (all member names GUESSES 0.3):
//  +0x43c Resource<GFXFont> hFontEmpty (loaded by tag 0x251e2 in onAdd; hFont is swapped for it while the hint text of an empty field is drawn)   +0x440 Resource<GFXBitmapArray> frameBma (3 bitmaps, state 0 normal,
//  1 active, 2 has focus; loaded by 0x4e2b44 from the tag 0x2981b)   +0x444/+0x448/+0x44c/+0x450 four ints stored by 0x4e2734 (colours of the frame
//  states, GUESS)   +0x454 Int32 loseFocusMessage (sent to the responder chain by loseFirstResponder)   +0x458 BYTE lastKey (the DirectInput code
//  of the last key down).
// The subclasses GuiActiveTextEdit (1148 B), GuiEnterTextEdit (1116 B) and GuiIRCTextEdit (1136 B) are not declared here yet.
class GuiTextEdit : public TextEdit
{
private:
   typedef TextEdit Parent;

public:
   Resource<GFXFont> hFontEmpty;            // +0x43c (was cursorBmp: it is a font, swapped in for hFont while the empty-field hint is drawn)
   Resource<GFXBitmapArray> frameBma;       // +0x440
   Int32 colour444, colour448, colour44c, colour450;   // +0x444..+0x450
   Int32 loseFocusMessage;                  // +0x454
   BYTE lastKey;                            // +0x458

   GuiTextEdit();                                       // 0x4e269c (out of line; as ircTextEdit_p.h)
   virtual bool onAdd();                                // slot 13, 0x4e2ae0
   virtual void onKeyDown(const Event &event);          // slot 59 (Responder slot 13), 0x4e2798
   virtual bool loseFirstResponder();                   // slot 60 (Responder slot 15), 0x4e270c
   virtual void onMouseEnter(const Event &event);       // slot 68 (Responder slot 4), 0x4e275c
   virtual void onKeyUp(const Event &event);            // slot 58, 0x4e278c: overrides TextEdit::onKeyUp (Tribes simGuiTextEdit.h); was vfunc_58(),
                                                        // a NEW virtual that gave every vtable built on this header a 70th slot (2026-12-01, vtable_check)
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4e2800
   void setColours(Int32 a, Int32 b, Int32 c, Int32 d); // 0x4e2734 (GUESS)
   void loadBitmaps(Int32 tag);                         // 0x4e2b44 (GUESS)
};

};

#endif
