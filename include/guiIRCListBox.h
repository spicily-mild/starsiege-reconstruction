// Reconstruction (retail 1.000), Starsiege-only guess name: private header of recon/program/code/guiIRCListBox.cpp
// (SimGui::GuiIRCListBox and its two subclasses, the IRC chat window's people list and channel list). Nothing else includes it.
// Class names are the retail RTTI names (verified); member and helper names are GUESSES (0.3) unless a Tribes counterpart agrees
// (FearGuiIRCNicks.cpp FGIRCNicknames::onRightMouseUp, FearGuiIRCChanCtrl.cpp FGIRCChannelCtrl::onRightMouseUp, ArrayCtrl rendering).
//
// RTTI (verified): SimGui::GuiTextList 768 B (0x300), base SimpleText (0x2e0), vtable 0x6d7ae8, 68 slots;
//   SimGui::GuiIRCListBox 820 B (0x334), base GuiTextList, vtable 0x6cebe8 (69 slots), Responder vtable 0x6ced04 at +0x6c;
//   SimGui::GuiIRCPeopleListBox 820 B, vtable 0x6d58ac (70 slots), SimGui::GuiIRCChannelListBox 820 B, vtable 0x6d573c (70 slots);
//   both add NO members (820 = the base's size): each adds its own virtual at slot 69 (the right-mouse-up popup menu).
// GuiTextList layout (from its constructor 0x4e349c, the inlined destructor in GuiIRCListBox 0x4c4a80 and the users in this file):
//   +0x2e0 Vector<Entry> textList (16 B; chunk 5; the row count is textList.size() = +0x2e0, the array pointer +0x2ec; Entry = 12 B,
//          the text at +4)   +0x2f0 bool enumerate (0)   +0x2f1 bool noDuplicates (1)   +0x2f4 a Resource handle (unlocked by the
//          destructor: GUESS Resource<GFXFont>)   +0x2f8 Int32 selectedRow (-1)   +0x2fc Int32 cellHeight (0, the row height; set by
//          onAdd 0x4e2d94, not seen here)   ctor also sets +0x1b4 (ActiveCtrl::active) = 1 and +0x1b0 (onSelectedCursorTag) = 0x224d6.
//   Its destructor is not a function of its own: ~GuiIRCListBox 0x4c4a80 runs the member destructors of GuiTextList and SimpleText
//   inline (the three font resources at +0x1cc/+0x1d0/+0x1d4, the Vector at +0x2e0, the handle at +0x2f4) and then Control::~Control.
// GuiIRCListBox layout (ctor 0x4c4a30; the three Vectors use chunk 5):
//   +0x300 Int32 iconColumns   (GUESS: the text starts at x + 5 + 12 * iconColumns; icons are drawn at x + 5 and x + 17)
//   +0x304 Vector<Int32> iconTags1   (per row: the bitmap tag of the first icon column, 0 = none; array +0x310)
//   +0x314 Vector<Int32> iconTags2   (per row: the bitmap tag of the second icon column; array +0x320)
//   +0x324 Vector<UInt32> rowFlags   (per row: the person's IRC flags, PERSON_SPEAKER 1, OPERATOR 2, IGNORE 4, AWAY 8 for the people
//          list; array +0x330, read by the people popup menu; its Vector instance 0x4c5548/0x4c5578/0x4c5594 is in this file, the
//          other two Vectors are the Vector<Int32> instances of 0x4232ec/0x42331c)   = 0x334.
// Slot 68 (new in GuiIRCListBox, 0x4c4fd4) is the right-mouse-down handler (calls onMouseDown, slot 54): GUESS name onRightMouseDown,
// as in Tribes; slot 69 of each subclass is its onRightMouseUp (Tribes name).
#ifndef _GUIIRCLISTBOX_H_
#define _GUIIRCLISTBOX_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "simResource.h"
#include "simTagDictionary.h"
#include "simGuiSimpleText.h"
#include "simGuiCanvas.h"
#include "tVector.h"
#include "ircClient.h"

namespace SimGui
{

// Popup menu (RTTI SimGui::GuiPopUpMenu 484 B (0x1e4), base Control; another file: constructor 0x4d5770, setPos 0x4d5ab4,
// appendMenu 0x4d5918). Declared only as far as the IRC lists use it; names from Tribes FGPopUpMenu. MENU_* values from the
// flags retail passes (MENU_STRING 1 | CHECKED 2 | DISABLED 4; 8 = a separator).
enum { MENU_STRING = 1, MENU_CHECKED = 2, MENU_DISABLED = 4, MENU_SEPARATOR = 8 };

class GuiPopUpMenu : public Control
{
public:
   char padPopUp[0x1e4 - 0x1ac];
   GuiPopUpMenu();                                                // 0x4d5770
   void setPos(const Point2I &pos);                               // 0x4d5ab4
   void appendMenu(int flags, int id = 0, const char *text = NULL);   // 0x4d5918
};

// RTTI SimGui::GuiTextList (see the layout above): only what the IRC list boxes use is declared; the virtual slots are the
// retail ones (class_vtable.py: 13 onAdd, 14 onRemove, 44 onWake, 48 scroll_Line_V, 54 onMouseDown, 59 onKeyDown, 61
// becomeFirstResponder, 66/67 two virtuals of 16 and 32 bytes at 0x4e2d84 / 0x4e2f90, names GUESSES).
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
   Resource<GFXFont> hFontSelected;   // +0x2f4 (GUESS)
   Int32 selectedRow;            // +0x2f8
   Int32 cellHeight;             // +0x2fc

   GuiTextList();                // 0x4e349c

   virtual bool onAdd();                          // slot 13, 0x4e2d94
   virtual void onRemove();                       // slot 14, 0x4e3488
   virtual void onWake();                         // slot 44, 0x4e321c
   virtual Int32 scroll_Line_V();   // slot 48, 0x4e32ec
   virtual void onMouseDown(const Event &event);  // slot 54, 0x4e2de8
   virtual void onKeyDown(const Event &event);    // slot 59, 0x4e2fb0
   virtual bool becomeFirstResponder();           // slot 61, 0x4e3984
   virtual void vfunc_68(Entry &entry);           // slot 66, 0x4e2d84 (GUESS name: the 1.004 slot number; was vfunc_68() without the argument, retail frees entry.text: textedit run 2026-11-26)
   virtual void vfunc_69();                       // slot 67, 0x4e2f90 (GUESS name)
   void inspectRead(Inspect *insp);               // slot 11, 0x4e3440
   void inspectWrite(Inspect *insp);              // slot 12, 0x4e33e8
   DECLARE_PERSISTENT(GuiTextList);
   Persistent::Base::Error write( StreamIO &sio, int, int );   // slot 1, 0x4e32f4
   Persistent::Base::Error read( StreamIO &sio, int, int );    // slot 0, 0x4e3350

   // non-virtual members, defined by simGuiTextEdit_p0a..p7 (same names as guiTextEdit_p.h; added 2026-11-26 for the callers that used stand-in classes)
   int findEntry(const char *text);                   // 0x4e3280 (swapped twin)
   void clear();                                      // 0x4e3260
   int getNumEntries();                               // 0x4e3504
   void addEntry(const char *text);                   // 0x4e36b0
   void setSelected(int index);                       // 0x4e3838
   int getSelectedIndex();                            // 0x4e3884
   const char *getSelectedText();                     // 0x4e388c
};

class GuiIRCListBox : public GuiTextList
{
private:
   typedef GuiTextList Parent;

public:
   Int32 iconColumns;               // +0x300
   Vector<Int32> iconTags1;         // +0x304
   Vector<Int32> iconTags2;         // +0x314
   Vector<UInt32> rowFlags;         // +0x324

   GuiIRCListBox();                 // 0x4c4a30
   ~GuiIRCListBox();                // 0x4c4a80 (slot 7)

   void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // 0x4c4b74 (slot 30)
   virtual void onRightMouseDown(const Event &event);                         // 0x4c4fd4 (slot 68)

   DECLARE_PERSISTENT(GuiIRCListBox);
};

// slot 69: 0x4c4fe0
class GuiIRCPeopleListBox : public GuiIRCListBox
{
private:
   typedef GuiIRCListBox Parent;

public:
   virtual void onRightMouseUp(const Event &event);
   DECLARE_PERSISTENT(GuiIRCPeopleListBox);
};

// slot 69: 0x4c53c8
class GuiIRCChannelListBox : public GuiIRCListBox
{
private:
   typedef GuiIRCListBox Parent;

public:
   virtual void onRightMouseUp(const Event &event);
   DECLARE_PERSISTENT(GuiIRCChannelListBox);
};

};

#endif
