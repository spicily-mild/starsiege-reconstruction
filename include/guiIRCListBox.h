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
//          destructor: Resource<GFXBitmap>, IDBMP_LIST_ARROW; was GUESS Resource<GFXFont>)   +0x2f8 Int32 selectedRow (-1)   +0x2fc Int32 cellHeight (0, the row height; set by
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
#include "guiTextEdit_p.h"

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

// SimGui::GuiTextList: guiTextEdit_p.h (included above). Until 2026-11-28 a partial copy stood here, with +0x2f4 as Resource<GFXFont>
// hFontSelected; retail loads it by tag 0x27110 IDBMP_LIST_ARROW and draws it with drawBitmap2d, so guiTextEdit_p.h's Resource<GFXBitmap>
// hBmpSelected is kept (W-041: one declaration, so ircTextEdit_p.h and this header can be included together).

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
