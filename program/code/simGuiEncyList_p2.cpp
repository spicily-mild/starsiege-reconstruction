// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiEncyList, part 2 of simGuiEncyList.cpp: retail 0x5083ec-0x508aa0 (drawRowBox ... write, the Responder thunks; no literals).
// File bounds and layout: simGuiEncyList.cpp, guiEncyList_p.h.
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "guiEncyList_p.h"
#include <string.h>

namespace SimGui
{

// 0x5083ec: the box lines of one row (colour 0xee); the rectangle is a by-value RectI (stack args ascending in retail)
void GuiEncyList::drawRowBox(GFXSurface *sfc, RectI r)
{
   Point2I a(r.upperL.x, r.upperL.y);
   Point2I b(r.lowerR.x, r.upperL.y);
   sfc->drawLine2d(&a, &b, 0xee);
   Point2I c, d;
   c.set(r.upperL.x + 0x44, r.upperL.y);
   d.set(r.upperL.x + 0x44, r.lowerR.y);
   sfc->drawLine2d(&c, &d, 0xee);
   c.set(r.upperL.x + 0x47, r.upperL.y);
   d.set(r.upperL.x + 0x47, r.lowerR.y);
   sfc->drawLine2d(&c, &d, 0xee);
   Point2I g, h;
   g.set(r.upperL.x, r.lowerR.y - 1);
   h.set(r.lowerR.x, r.lowerR.y - 1);
   sfc->drawLine2d(&g, &h, 0xee);
}

// 0x5084b8: the frame around the selected row, four flipped corner bitmaps and four edges
void GuiEncyList::drawSelection(GFXSurface *sfc, RectI r)
{
   sfc->drawBitmap2d(frame, &r.upperL, GFX_FLIP_NONE);
   Point2I p2;
   p2.x = r.upperL.x;
   p2.y = r.lowerR.y - frame->height;
   sfc->drawBitmap2d(frame, &p2, GFX_FLIP_Y);
   Point2I p3;
   p3.x = r.lowerR.x - frame->width;
   p3.y = r.upperL.y;
   sfc->drawBitmap2d(frame, &p3, GFX_FLIP_X);
   Point2I p4;
   p4.x = r.lowerR.x - frame->width;
   p4.y = r.lowerR.y - frame->height;
   sfc->drawBitmap2d(frame, &p4, GFX_FLIP_XY);
   RectI left;
   left.upperL.set(r.upperL.x, frame->height + r.upperL.y);
   left.lowerR.set(r.upperL.x + 1, r.lowerR.y - frame->height);
   sfc->drawRect2d(&left, 0xec);
   RectI right;
   right.upperL.set(r.lowerR.x - 1, frame->height + r.upperL.y);
   right.lowerR.set(r.lowerR.x - 2, r.lowerR.y - frame->height);
   sfc->drawRect2d(&right, 0xec);
   Point2I a(frame->width + r.upperL.x, r.upperL.y);
   Point2I b(r.lowerR.x - frame->width, r.upperL.y);
   sfc->drawLine2d(&a, &b, 0xec);
   Point2I c(frame->width + r.upperL.x, r.lowerR.y - 1);
   Point2I d(r.lowerR.x - frame->width, r.lowerR.y - 1);
   sfc->drawLine2d(&c, &d, 0xec);
}

// 0x5086d0 (slot 54)
void GuiEncyList::onMouseDown(const Event &event)
{
   if (stateOver)
   {
      mouseLock();
      root->makeFirstResponder(this);
      stateDepressed = true;
   }
   setUpdate();
   if (encyclopedia.empty())
      return;
   Point2I local = globalToLocalCoord(event.ptMouse);
   int rowEnd = encyclopedia[0]->int10;
   selected = 0;
   for (; selected < numShown - 1 && rowEnd < local.y; rowEnd += encyclopedia[selected]->int10)
      selected++;
   onAction();
}

// 0x508780 (slot 55)
void GuiEncyList::onMouseUp(const Event &)
{
   mouseUnlock();
   if (stateDepressed)
      stateDepressed = false;
   setUpdate();
}

// 0x5087b4 (slot 59)
void GuiEncyList::onKeyDown(const Event &event)
{
   if (event.diKeyCode == DIK_UP || event.diKeyCode == DIK_DOWN)
   {
      if (encyclopedia.empty())
         return;
      if (event.diKeyCode == DIK_UP)
      {
         selected--;
         if (selected < 0)
            selected = 0;
      }
      if (event.diKeyCode == DIK_DOWN)
      {
         selected++;
         if (numShown <= selected)
            selected = numShown - 1;
         if (selected < 0)
            selected = 0;
      }
      scrollToSelection();
      onAction();
   }
   else
      Parent::onKeyDown(event);
}

// 0x508844: scroll so that the selected row is inside the parent
void GuiEncyList::scrollToSelection()
{
   if (encyclopedia.empty() || !parent)
      return;
   {
      int top = 0;
      int bottom = encyclopedia[0]->int10;
      int i = 0;
      while (i < selected)
      {
         i++;
         top = bottom;
         bottom += encyclopedia[i]->int10;
      }
      if (parent->extent.y < position.y + bottom)
         position.y = parent->extent.y - bottom;
      if (position.y + top < 0)
         position.y = -top;
      resize(position, extent);
   }
}

// 0x5088d8 (slot 0): nine unused ints, then the parent
Persistent::Base::Error GuiEncyList::read( StreamIO &sio, int version, int user )
{
   Int32 unused;
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   return Parent::read(sio, version, user);
}

// 0x508988 (slot 1)
Persistent::Base::Error GuiEncyList::write( StreamIO &sio, int version, int user )
{
   Int32 unused = 0;
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   return Parent::write(sio, version, user);
}

};
