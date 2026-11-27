// Reconstruction (retail 1.000), Starsiege-only: private header of recon/program/code/guiCellList*.cpp and guiBmpList*.cpp (SimGui::GuiCellList,
// the base of a list of equal-sized cells in a row or a column, and SimGui::GuiBmpList, a cell list of bitmaps loaded from a file pattern;
// retail 0x4e7134-0x4e7fc7). Nothing else includes it (vehCustController_p.h holds an empty stand-in `class GuiCellList : public SimpleText`
// for GuiCompList, which derives from this class too). Class names are the retail RTTI names (verified); EVERY member and function name is a
// GUESS (0.3-0.4): sources.py GuiCellList / GuiBmpList / CellList found no Tribes, fork or June 1999 build relative.
//
// RTTI (verified): GuiCellList 756 B (0x2f4), base SimpleText@0 (0x2e0), vtable 0x6d84e8 (69 slots), Responder vtable 0x6d8604 at +0x6c;
//                  GuiBmpList  856 B (0x358), base GuiCellList@0, vtable 0x6d8654 (69 slots), Responder vtable 0x6d8770.
// GuiCellList layout (constructor 0x4e7134; moveSelection 0x4e7284, cellAt 0x4e757c, onRender 0x4e75b4, write 0x4e7718, inspectRead 0x4e7808):
//   +0x2e0 Point2I cellSize   ctor 40,40 (GuiBmpList reads it from the file; GuiCompList sets 30,30)
//   +0x2e8 Int32 numCells     ctor 0; onRender draws cells 0..numCells-1; inspectRead clamps it to >= 0
//   +0x2ec Int32 selected     ctor -1; setSelected 0x4e7198 accepts -1..numCells-1; the highlighted cell (colour 0xfe against 0xfd)
//   +0x2f0 Int32 horizontal   ctor 0: 0 = a column (cells stacked in y, the up / down keys), 1 = a row (x, the left / right keys); persisted
//   Control +0x1a4 extent is set to 200,200 by the ctor, and to cellSize * numCells along the list axis by inspectRead / loadBitmaps.
// Virtual slots added by this class (retail vtable 0x6d84e8): 66 (+0x108) setSelected 0x4e7198, 67 (+0x10c) onRenderCell 0x4e76a0,
//   68 (+0x110) onKeyRepeat 0x4e71fc (a Responder override: the primary vtable gets a new slot, as GuiSlider's onKeyRepeat/onMouseEnter do).
// Overrides: 54 onMouseDown 0x4e71bc, 59 onKeyDown 0x4e721c, 30 onRender 0x4e75b4, 11/12 inspectRead/inspectWrite, 0/1 read/write.
// GuiBmpList layout (constructor 0x4e7920; loadBitmaps 0x4e797c, onRenderCell 0x4e7c48, write/read 0x4e7d08/0x4e7d54, inspect 0x4e7e30/0x4e7da0):
//   +0x2f4 char path[0x51]    the file pattern ("skins\\*.bmp" style: GuiBmpList::loadBitmaps matches it in the resource manager and on disk)
//   +0x348 Vector<Resource<GFXBitmap>> bitmaps   ctor 0x4e7ec4 (increment 5): count +0x348, capacity +0x34c, increment +0x350 (short),
//                                                state +0x352 (short), array pointer +0x354
#ifndef _GUICELLLIST_P_H_
#define _GUICELLLIST_P_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include <g_barray.h>
#include <tVector.h>
#include "simResource.h"
#include "resManager.h"
#include "simGuiSimpleText.h"
#include "simGuiCanvas.h"
#include "console.h"
#include "inspect.h"

#ifndef RESHOLDER_DECLARED                 // one stand-in, declared in several private headers (each guards it)
#define RESHOLDER_DECLARED
struct ResHolder { char pad[0x60]; ResourceManager *rm; };   // what the manager returns for id 2: the resource manager at +0x60 (as SaveGame.h, GUESS)
#endif
inline ResourceManager *getResourceManager(SimManager *m)         // inline helper of the 1999 source (GUESS, as SaveGame.cpp's): retail copies the manager pointer
{
   ResHolder *holder = (ResHolder *) m->findObject(2);
   return holder ? holder->rm : 0;
}
void drawFrame(GFXSurface *sfc, const RectI *rect, DWORD color);   // 0x4bf000 (another file: a two-line rectangle outline, GUESS 0.3)

namespace SimGui
{

// 0x2f4 B
class GuiCellList : public SimpleText
{
private:
   typedef SimpleText Parent;

public:
   Point2I cellSize;                     // +0x2e0
   Int32 numCells;                       // +0x2e8
   Int32 selected;                       // +0x2ec
   Int32 horizontal;                     // +0x2f0

   GuiCellList();                        // 0x4e7134
   virtual void setSelected(Int32 index);                              // slot 66, 0x4e7198
   virtual void onMouseDown(const Event &event);                       // slot 54, 0x4e71bc
   virtual void onKeyDown(const Event &event);                         // slot 59, 0x4e721c
   void moveSelection(UInt32 dir);                                     // 0x4e7284 (0 / 2 = previous, 1 / 3 = next)
   void setNumCells(Int32 n)                                          // inline (inspectRead 0x4e7808, GuiBmpList::loadBitmaps 0x4e797c; GUESS 0.3)
   {
      numCells = n;
      if (numCells < 0)
         numCells = 0;
      if (selected >= numCells)
         selected = -1;
      if (horizontal == 0)
         extent.y = cellSize.y * numCells;
      else
         extent.x = cellSize.x * numCells;
   }
   void scrollToSelected();                                            // 0x4e7434 (GUESS 0.2)
   Int32 cellAt(const Point2I &pt);                                    // 0x4e757c
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4e75b4
   virtual void onRenderCell(GFXSurface *sfc, Int32 index, Point2I offset);          // slot 67, 0x4e76a0
   virtual void onKeyRepeat(const Event &event);                       // slot 68, 0x4e71fc (a twin file holds it)
   DECLARE_PERSISTENT(GuiCellList);
   Persistent::Base::Error write( StreamIO &sio, int, int );           // slot 1, 0x4e7718
   Persistent::Base::Error read( StreamIO &sio, int, int );            // slot 0, 0x4e775c
   void inspectRead(Inspect *insp);                                    // slot 11, 0x4e7808
   void inspectWrite(Inspect *insp);                                   // slot 12, 0x4e77a0
};

// 0x358 B
class GuiBmpList : public GuiCellList
{
private:
   typedef GuiCellList Parent;

public:
   char path[0x51];                      // +0x2f4
   Vector< Resource<GFXBitmap> > bitmaps;   // +0x348

   GuiBmpList();                         // 0x4e7920
   virtual bool onAdd();                                               // slot 13, 0x4e795c
   void loadBitmaps();                                                 // 0x4e797c (GUESS 0.3)
   virtual void onRenderCell(GFXSurface *sfc, Int32 index, Point2I offset);          // slot 67, 0x4e7c48
   DECLARE_PERSISTENT(GuiBmpList);
   Persistent::Base::Error write( StreamIO &sio, int, int );           // slot 1, 0x4e7d08
   Persistent::Base::Error read( StreamIO &sio, int, int );            // slot 0, 0x4e7d54
   void inspectRead(Inspect *insp);                                    // slot 11, 0x4e7e30
   void inspectWrite(Inspect *insp);                                   // slot 12, 0x4e7da0
};

};

#endif //_GUICELLLIST_P_H_
