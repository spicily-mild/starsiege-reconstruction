// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiActiveArray (RTTI 8644 B) and SimGui::GuiActiveList (RTTI 468 B), two
// Control subclasses that lay out their child controls (the 1999 scripts do not name them). Private header of
// recon/program/code/guiActiveList*.cpp (nothing else includes it). Class names are from retail RTTI (verified); every member and
// helper name is a GUESS (confidence 0.3).
//
// GuiActiveArray: RTTI 0x4c9374, 8644 B (0x21c4), base Control (0x1ac); vtable 0x6d9d28, 52 slots (Control 51), Responder vtable
//   0x6d9e00 at +0x6c. Constructor 0x4f631c starts this file. Layout
//   (constructor 0x4f631c, findCell 0x4f64f8, layoutCell 0x4f6684):
//   +0x1ac  Cell cells[256][4]  (0x2000 B; Cell = byte flag +0, SimObject *obj +4; row stride 0x20, column stride 8; ctor zeroes all)
//           flag = the control was placed at a chosen cell (addObject with a cell, 0x4f6564); 0 = it was put in the first free one
//   +0x21ac numCols (4)  +0x21b0 cellSize (0x32, 100: Point2I, written to the inspector as one row)  +0x21b8 gap.x (5)  +0x21bc gap.y (10)  +0x21c0 bool flag
//   (the key handler fires ActiveCtrl::onAction of the control it moved to when set: GUESS "autoAction")
//   Derived class GuiFireChainController (8740 B) shares the virtuals.
// GuiActiveList: RTTI 0x4c93d4, 468 B (0x1d4), base Control; vtable 0x6d9e50, 52 slots, Responder vtable 0x6d9f28; constructor
//   0x4f6f28 (this file). Layout: +0x1ac Int32 orientation (ctor 1; 1 = vertical list: children stacked along y, Up/Down move
//   inside the list, Left/Right leave it) +0x1b0 Vector<Int32> starts (children's start offsets, chunk 5) +0x1c0 Vector<Int32> ends
//   (end offsets) +0x1d0 Int32 spacing (returned by the vtable-48 scroll_Line_V) = 0x1d4.
// Both classes put a new virtual in slot 51: the Responder::onKeyDown override (0x4f677c, 0x4f7098); the Responder-vtable entry is
// the 8-byte "add eax,-0x6c" thunk (0x4f6f20, 0x4f77fc). Slot 48 (scroll_Line_V) returns +0x21b4 / +0x1d0.
#ifndef _GUIACTIVELIST_H_
#define _GUIACTIVELIST_H_

#include <g_surfac.h>
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "tVector.h"

namespace SimGui
{

class GuiActiveArray : public Control
{
private:
   typedef Control Parent;

public:
   struct Cell
   {
      bool fixed;
      SimObject *obj;
   };

   Cell  cells[256][4];       // +0x1ac
   Int32 numCols;             // +0x21ac
   Point2I cellSize;          // +0x21b0 (width, height)
   Point2I gap;               // +0x21b8
   bool  autoAction;          // +0x21c0

   GuiActiveArray();                                   // 0x4f631c
   void setNumCols(int n);                             // 0x4f639c (GUESS 0.4; recruitDelegate_p.h calls it setMode, GuiActiveArray_hd)

   bool onAdd();
   void onRemove();
   void onDeleteNotify(SimObject *obj);
   void removeObject(SimObject *obj);
   SimObject *addObject(SimObject *obj);
   SimObject *addObject(SimObject *obj, Point2I cell);
   Int32 scroll_Line_V(RectI &clientRect);
   void onKeyDown(const Event &event);

   DECLARE_PERSISTENT(GuiActiveArray);
   Persistent::Base::Error write( StreamIO &sio, int, int );
   Persistent::Base::Error read( StreamIO &sio, int, int );
   void inspectRead(Inspect *insp);
   void inspectWrite(Inspect *insp);

   Control *takeLooseControl();
   Point2I findCell(SimObject *obj);
   void placeInFirstFree(SimObject *obj);
   void layoutCell(Point2I cell);
   void layoutAll();
   void scrollTo(int col, int row);
};

class GuiActiveList : public Control
{
private:
   typedef Control Parent;

public:
   Int32 orientation;         // +0x1ac
   Vector<Int32> starts;      // +0x1b0
   Vector<Int32> ends;        // +0x1c0
   Int32 spacing;             // +0x1d0

   GuiActiveList();                                    // 0x4f6f28

   SimObject *addObject(SimObject *obj);
   Int32 scroll_Line_V(RectI &clientRect);
   void onKeyDown(const Event &event);

   DECLARE_PERSISTENT(GuiActiveList);
   Persistent::Base::Error write( StreamIO &sio, int, int );
   Persistent::Base::Error read( StreamIO &sio, int, int );
   void inspectRead(Inspect *insp);
   void inspectWrite(Inspect *insp);

   void appendControl(Control *ctrl);
   void relayout();
   void scrollTo(Control *ctrl);
};

};

#endif //_GUIACTIVELIST_H_
