// Reconstruction (retail 1.000, Starsiege-only; class run `phonelist1` 2026-11-30). Private header of simGuiPhoneList*.cpp: SimGui::GuiPhoneList
// (a two-column GuiFancyList of name / address pairs, GUESS 0.3: the address book of the join screen) and the scroll container GuiPhoneScrollList.
// Layout evidence (retail RTTI 888 B = 0x378, base GuiFancyList 0x360; ctor 0x4e6734; vtable 0x6d836c, 73 slots, Responder vtable 0x6d8498 at +0x6c):
//   0x360 Resource<GFXBitmap> icon (zeroed by the ctor, loaded by onAdd with tag 0x27110, the same tag as GuiServerList's first icon; drawn at the selected row)
//   0x364 char *selected (strnew copy of the selected row's address: setSelectedRow 0x4e6984, setSelected 0x4e6a88, searched by 0x4e6a08)
//   0x368 Vector<Entry> entries (count 0x368, size 0x36c, block size short 0x370 (5 from the ctor), flags 0x372, array 0x374); Entry = two char*
//   (8 B: +0 name, +4 address; RTTI names a template instance Vector<SimGui::GuiPhoneList::Entry>, so Entry is a nested type).
// The constructor sets numColumns 2, fixedSize (1, 0), fontNameTagHL 0x251de, fontNameTagDisabled 0x251df, tag 0x230f5, numRows 0, sortIncreasing
// false and varPrefix "$client::GFLPhoneList" (onAdd reads GFLPhoneList0/1, Sort, SortInc). Sibling: guiServerInfo / simGuiServerList.h.
// Every member and non-override function name is a GUESS (confidence 0.3); sources.py showed no Tribes / fork / June 1999 name for them.
#ifndef _GUIPHONELIST_P_H_
#define _GUIPHONELIST_P_H_

#include "simGuiFancyList.h"
#include "tVector.h"
#include "simResource.h"
#include <g_bitmap.h>
#include <g_font.h>

namespace SimGui
{

class GuiPhoneList : public GuiFancyList
{
private:
   typedef GuiFancyList Parent;

public:
   struct Entry
   {
      char *name;
      char *address;
   };

   Resource<GFXBitmap> icon;                // +0x360
   char *selected;                          // +0x364
   Vector<Entry> entries;                   // +0x368

   GuiPhoneList();                          // 0x4e6734
   bool onAdd();                            // 0x4e67c4, slot 13
   void setSelectedRow(int row);            // 0x4e6984, slot 67
   void findSelected();                     // 0x4e6a08 (GUESS 0.3)
   void setSelected(const char *address);   // 0x4e6a88 (GUESS 0.3)
   void addEntry(const char *name, const char *address);   // 0x4e6af4 (GUESS 0.3)
   void removeEntry(const char *address);   // 0x4e6cf4 (GUESS 0.3)
   void clear();                            // 0x4e6dbc (GUESS 0.3)
   void sort();                             // 0x4e6e18, slot 66
   void onRenderCell(GFXSurface *sfc, int col, Point2I pos, int row);   // 0x4e6e74, slot 72
};

class GuiPhoneScrollList : public GuiFancyScrollList
{
private:
   typedef GuiFancyScrollList Parent;

public:
   GuiPhoneScrollList();
   ~GuiPhoneScrollList();
   bool onAdd();                            // declared only: retail's vtable is not in this file
   void onWake();                           // 0x4e6fc8, slot 44 (GUESS: the list is made when the dialog wakes)
};

};

#endif
