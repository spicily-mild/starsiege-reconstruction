//------------------------------------------------------------------------------
// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiFancyList and SimGui::GuiFancyScrollList.
// No Tribes counterpart. Header file name is a GUESS (confidence 0.3). Class names are from retail RTTI (verified);
// every member and non-vtable-override function name is a GUESS (confidence 0.3 unless noted), chosen from what the
// retail code does with it. Tag names are from the 1999 scripts/Gui.Strings.cs and editor.strings.cs.
//
// Layout evidence (retail 1.000):
//  GuiFancyList: RTTI 864 B, base SimpleText (736 B, 0x2e0); vtable 0x6da110, 73 slots (SimpleText 66).
//    ctor 0x4f7804 sets 0x2d8 (SimpleText::textVPosDelta) = -3, 0x1b0 (ActiveCtrl::onSelectedCursorTag) = IDCUR_HAND,
//    0x1bc (fontNameTag) = IDFNT_FONTIS_10_4, extent = 200x200, and the members below.
//    0x2e0 sortColumn  0x2e4 numColumns  0x2e8 cellHeight  0x2ec headerHeight  0x2f0 fixedSize
//     0x2f8 columns (new[] of 0x68 B, onAdd 0x4f7950)  0x2fc numRows  0x300 selectedRow
//    0x304 scrollPos  0x30c mouseState (0..3)  0x310 mouseColumn  0x314 mouseDownPt (Point2I)
//    0x31c hSortBmp, 0x320 hReposBmp (Resource<GFXBitmap>, onAdd)  0x324 sortKey  0x328 sortIncreasing (bool)
//    0x32c resizeMin  0x330 resizeMax  0x334 resizingFixed (bool)  0x338 resizeStartWidth  0x33c varPrefix (char*,
//    used as "%s" of the console variables, 0x4f7a60)  0x340 dropColumn  0x344 dropPos (Point2I)
//    0x34c headerColor  0x350 headerLineColor  0x354 gridColor  0x358 sortBmpTag  0x35c reposBmpTag; size 0x360.
//    Column (0x68 B): width, minWidth, maxWidth, +0xc unknown (0 in onAdd), name +0x10, id +0x64.
//  GuiFancyScrollList: RTTI 476 B, base Control (428 B, 0x1ac); vtable 0x6d9fe8, 52 slots (Control 51).
//    0x1ac list  0x1b0 scrollCtrl (GuiScrollCtrl, 612 B)  0x1b4 contentCtrl  0x1b8 lastScroll (Point2I)
//    0x1c0 lastContentExtent (Point2I)  0x1c8 lastContentPos (Point2I)  0x1d0 headerColor  0x1d4 lineColor  0x1d8 pbaTag.
//------------------------------------------------------------------------------
#ifndef _SIMGUIFANCYLIST_H_
#define _SIMGUIFANCYLIST_H_

#include "simGuiSimpleText.h"
#include "simGuiScrollCtrl.h"
#include "g_bitmap.h"

// tags (1999 scripts, Gui.Strings.cs / editor.strings.cs)
#define IDCUR_HAND              140502
#define IDCUR_GRAB              140506
#define IDCUR_COLUMN_RESIZE     140510
#define IDFNT_FONTIS_10_4       151043
#define IDBMP_SORT_ARROW        160054
#define IDBMP_COLUMN_REPOS      160164
#define IDPBA_SCROLL            170001
#define IDITG_ENUMERATE_LIST    1100029

namespace SimGui
{

// retail 1.000: GuiScrollCtrl (612 B, ctor 0x4deb00) is a Starsiege-only ScrollCtrl subclass with no members of
// its own; only what this file uses is declared here.
class GuiScrollCtrl : public ScrollCtrl
{
   typedef ScrollCtrl Parent;
public:
   GuiScrollCtrl();
   const Resource<GFXBitmapArray> &getBitmapArray() { return bma; }
};

class GuiFancyList : public SimpleText
{
private:
   typedef SimpleText Parent;

public:
   struct Column
   {
      Int32 width;
      Int32 minWidth;
      Int32 maxWidth;
      Int32 unknown;
      char  name[84];
      Int32 id;
   };

   enum MouseState
   {
      None = 0,
      ResizingColumn,
      DraggingColumn,
      ClickingColumn,
   };

public:
   Int32 sortColumn;
   Int32 numColumns;
   Int32 cellHeight;
   Int32 headerHeight;
   Point2I fixedSize;      // x: fixed (unscrolled) columns, y: fixed rows (ctor 0x4f7804 sets it as one Point2I)
   Column *columns;
   Int32 numRows;
   Int32 selectedRow;
   Point2I scrollPos;      // x: column scroll, y: row scroll (both <= 0)
   Int32 mouseState;
   Int32 mouseColumn;
   Point2I mouseDownPt;
   Resource<GFXBitmap> hSortBmp;
   Resource<GFXBitmap> hReposBmp;
   Int32 sortKey;
   bool sortIncreasing;
   Int32 resizeMin;
   Int32 resizeMax;
   bool resizingFixed;
   Int32 resizeStartWidth;
   const char *varPrefix;
   Int32 dropColumn;
   Point2I dropPos;
   Int32 headerColor;
   Int32 headerLineColor;
   Int32 gridColor;
   Int32 sortBmpTag;
   Int32 reposBmpTag;

   void saveColumns();
   void loadColumns();
   Column *findColumn(int id);
   void fitColumns();
   bool getColumnsRect(RectI &rect);
   bool getRowsRect(RectI &rect);
   void findDropColumn(Point2I pt);
   void calcResizeLimits();
   void resizeFixedColumn(const Event &event);
   void resizeColumn(const Event &event);
   bool findColumnHit(bool header, int *col, Point2I pt, bool *onEdge, bool *leftHalf);
   void scrollSelectionVisible();
   void renderColumn(GFXSurface *sfc, bool rowsVisible, Point2I pos, RectI clip, RectI rowsRect, int col);

public:
   GuiFancyList();

   void setNumRows(int rows);
   void setColumnWidth(int col, int width);
   void setColumnLimits(int col, int minWidth, int maxWidth);
   bool getScrollArea(RectI &rect);
   Point2I getContentExtent();

   bool onAdd();
   void onRemove();
   void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);
   Int32 getMouseCursorTag();
   Int32 scroll_Line_H(RectI &) { return 20; }
   Int32 scroll_Line_V(RectI &) { return cellHeight; }
   void onKeyDown(const Event &event);
   void onMouseDown(const Event &event);
   void onMouseUp(const Event &event);
   void onMouseDragged(const Event &event);

   virtual void sort() {}
   virtual void setSelectedRow(int row);
   virtual void onColumnSelect(int col);
   virtual void onCellSelect(int row, int col);
   void onKeyRepeat(const Event &event);     // retail 1.000: vtable slot 70, between the new virtuals
   virtual void onRenderColumnHeader(GFXSurface *sfc, int col, Point2I pos);
   virtual void onRenderCell(GFXSurface *sfc, int col, Point2I pos, int row);

   void inspectRead(Inspect *insp);
   void inspectWrite(Inspect *insp);
   DECLARE_PERSISTENT(GuiFancyList);
   Persistent::Base::Error write( StreamIO &sio, int, int );
   Persistent::Base::Error read( StreamIO &sio, int, int );
};

class GuiFancyScrollList : public Control
{
private:
   typedef Control Parent;

protected:
   GuiFancyList *list;
   GuiScrollCtrl *scrollCtrl;
   Control *contentCtrl;
   Point2I lastScroll;
   Point2I lastContentExtent;
   Point2I lastContentPos;
   Int32 headerColor;
   Int32 lineColor;
   Int32 pbaTag;

public:
   GuiFancyScrollList();

   void setList(GuiFancyList *newList);
   void setActive(bool active);

   bool onAdd();
   virtual void resizeChildren();
   void onPreRender();
   void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);
   void resize(const Point2I &newPosition, const Point2I &newExtent);
   void editResized();

   void inspectRead(Inspect *insp);
   void inspectWrite(Inspect *insp);
   DECLARE_PERSISTENT(GuiFancyScrollList);
   Persistent::Base::Error write( StreamIO &sio, int, int );
   Persistent::Base::Error read( StreamIO &sio, int, int );
};

};

#endif //_SIMGUIFANCYLIST_H_
