// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiEncyList (0x507f20-0x508aa0). Layout and names (all GUESSES 0.3): guiEncyList_p.h.
// Bounds: the file starts at the constructor 0x507f20 (the only user of vtable 0x6dc130; the previous file, guiScanXList.cpp, ends with
// its nine Responder thunks and 252 B inline block just before 0x507f20) and ends with its own nine Responder thunks 0x508a58-0x508aa0
// (each adjusts this by -0x6c; the first four-and-eight dword pairs are the class's inline Responder virtuals); 0x508aa0 (hudCanvasLarge
// test, calls getClient) is another file. No data of its own: no literal in the range, the list tags are immediates; the vtables
// 0x6dc130 and 0x6dc230 come after the code.
// Sibling: GuiScanXList (guiScanXList.cpp) is the same control for another list; its bodies were the starting point.
// Evidence for the entry list: global Vector<EncyclopediaEntry *> at 0x74c0fc (datRegistry_p.h); entry +0x10 height, +0x14 lineCount,
// +0xc text, +0x18 line starts, +0x1c line lengths (datRegistry_p.h names those two the other way round: they look swapped, a request),
// +0x24 date. The retail code reads them as below.
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "guiEncyList_p.h"
#include <string.h>

namespace SimGui
{

// 0x507f20 (outside the hard limit of the run, written so that the vtable is emitted)
GuiEncyList::GuiEncyList()
{
   numShown = 0;
   selected = 0;
}

// 0x507f60 (slot 13)
bool GuiEncyList::onAdd()
{
   if (!Parent::onAdd())
      return false;
   loadResources();
   active = true;
   return true;
}

// 0x507f84
void GuiEncyList::loadResources()
{
   frame = SimResource::loadByTag(manager, 0x2713a, true);
   font = SimResource::loadByTag(manager, 0x251df, true);
}

// 0x507fe4: the text block of the selected entry (0 when the list is empty)
const char *GuiEncyList::selectedText()
{
   if (encyclopedia.empty())
      return 0;
   return encyclopedia[selected]->eventRichText;
}

// 0x50800c (slot 44, Control::onWake)
void GuiEncyList::onWake()
{
   int low = gSaveGame.campaign->intfe74;
   int high = gSaveGame.campaign->intfe78;
   position.y = 0;
   extent.y = 0;
   extent.x = 0xd5;
   int i = 0;
   while (i < encyclopedia.size())
   {
      if (encyclopedia[i]->date >= low)
         break;
      extent.y += encyclopedia[i]->int10;
      position.y = -extent.y;
      i++;
   }
   selected = i;
   numShown = i;
   while (numShown < encyclopedia.size())
   {
      if (encyclopedia[numShown]->date > high)
         break;
      extent.y += encyclopedia[numShown]->int10;
      numShown++;
   }
   if (selected == numShown)
      selected--;
   if (extent.y < 100)
      extent.y = 100;
   resize(position, extent);
}

// 0x508104 (slot 30)
void GuiEncyList::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (encyclopedia.empty() || !parent)
      return;
   {
      int rowTop = position.y;
      int rowBottom = encyclopedia[0]->int10 + rowTop;
      int index = 0;
      EncyclopediaEntry **ep = encyclopedia.address();
      while (rowBottom <= 0)
      {
         index++;
         ep++;
         rowTop = rowBottom;
         rowBottom += (*ep)->int10;
      }
      while (index < numShown && rowTop < parent->extent.y)
      {
         Point2I pt;
         char line[256];
         RectI box, sel;
         box.upperL.x = offset.x;
         box.upperL.y = offset.y + rowTop - position.y;
         box.lowerR.x = offset.x + extent.x + 1;
         box.lowerR.y = offset.y + rowBottom - position.y + 1;
         if (numShown - 1 == index)
            box.lowerR.y--;
         drawRowBox(sfc, box);
         pt.set(offset.x + 8, offset.y + rowTop - position.y + 4);
         EncyclopediaEntry *entry = encyclopedia[index];
         pt.y += 2;
         makeFileName(entry->date, line);
         sfc->drawText_p(font, &pt, line);
         pt.x += 0x48;
         for (int i = 0; i < entry->lineCount; i++)
         {
            strncpy(line, entry->timelineText + entry->lineStarts[i], entry->lineLengths[i]);
            line[entry->lineLengths[i]] = 0;
            sfc->drawText_p(font, &pt, line);
            pt.y += font->getHeight();
         }
         if (selected == index)
         {
            sel.upperL.x = offset.x;
            sel.upperL.y = offset.y + rowTop - position.y + 3;
            sel.lowerR.x = offset.x + extent.x - 1;
            sel.lowerR.y = offset.y + rowBottom - position.y - 2;
            drawSelection(sfc, sel);
         }
         index++;
         if (numShown <= index)
            return;
         rowTop = rowBottom;
         rowBottom += encyclopedia[index]->int10;
      }
   }
}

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
