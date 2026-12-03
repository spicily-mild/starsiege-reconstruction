//------------------------------------------------------------------------------
// Reconstruction (retail 1.000), Starsiege-only file: SimGui::GuiFancyList (0x4f7804-0x4f9ee0) and
// SimGui::GuiFancyScrollList (0x4f9ee0-0x4fa788), then template and thunk communals to 0x4fa8c4.
// No Tribes counterpart; style and idioms follow Tribes' simGuiArrayCtrl.cpp / simGuiTextList.cpp.
// File name "simGuiFancyList.cpp" is a GUESS (confidence 0.3): no retail string names it.
// Function names: vtable overrides are the base classes' names (verified by slot); every other function name is a
// GUESS (confidence 0.3), see recon/include/simGuiFancyList.h for the layout evidence.
//------------------------------------------------------------------------------

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "r_clip.h"
#include "simGuiFancyList.h"
#include "simResource.h"
#include "simGuiCanvas.h"
#include "console.h"
#include "inspect.h"

namespace SimGui
{

GuiFancyList::GuiFancyList()
{
   numColumns = 6;
   cellHeight = 20;
   headerHeight = 19;
   fixedSize.set(2, 1);
   scrollPos.set(0, 0);
   fontNameTag = IDFNT_FONTIS_10_4;
   columns = NULL;
   active = true;
   numRows = 10;
   selectedRow = -1;
   scrollPos.set(0, 0);
   onSelectedCursorTag = IDCUR_HAND;
   extent.set(200, 200);
   sortColumn = -1;
   sortKey = 0;
   sortIncreasing = true;
   textVPosDelta = -3;
   headerColor = 240;
   headerLineColor = 238;
   gridColor = 239;
   sortBmpTag = IDBMP_SORT_ARROW;
   reposBmpTag = IDBMP_COLUMN_REPOS;
   mouseState = None;
   mouseColumn = 0;
   mouseDownPt.set(0, 0);
   varPrefix = NULL;
}

bool GuiFancyList::onAdd()
{
   if (!Parent::onAdd())
      return false;

   columns = new Column[numColumns];
   for (int i = 0; i < numColumns; i++)
   {
      columns[i].width = 60;
      columns[i].minWidth = 30;
      columns[i].maxWidth = 120;
      columns[i].unknown = 0;
      columns[i].name[0] = '\0';
      columns[i].id = i;
   }

   hSortBmp = SimResource::loadByTag(manager, sortBmpTag, true);
   hSortBmp->attribute |= BMA_TRANSPARENT;
   hReposBmp = SimResource::loadByTag(manager, reposBmpTag, true);
   hReposBmp->attribute |= BMA_TRANSPARENT;
   return true;
}

void GuiFancyList::onRemove()
{
   saveColumns();
   delete [] columns;
   Parent::onRemove();
}

void GuiFancyList::saveColumns()
{
   if (!varPrefix || !numColumns)
      return;

   for (int i = 0; i < numColumns; i++)
   {
      Console->evaluatef("%s%d = %d;", varPrefix, columns[i].id, columns[i].width);
      Console->evaluatef("%sPos%d = %d;", varPrefix, columns[i].id, i);
   }
   Console->evaluatef("%sSort = %d;", varPrefix, sortKey);
   Console->evaluatef("%sSortInc = %s;", varPrefix, sortIncreasing ? "true" : "false");
}

void GuiFancyList::loadColumns()
{
   if (!varPrefix || !numColumns)
      return;

   Vector<Column> temp;
   temp.setSize(numColumns);
   int i;
   for (i = 0; i < numColumns; i++)
      temp[i].id = -1;

   for (i = 0; i < numColumns; i++)
   {
      char buf[256];
      sprintf(buf, "%sPos%d", varPrefix, i);
      int pos = Console->getIntVariable(buf, -1);
      if (pos < 0 || pos >= numColumns)
         return;
      if (temp[pos].id != -1)
         return;
      temp[pos] = *findColumn(i);
   }
   for (i = 0; i < numColumns; i++)
      if (temp[i].id == -1)
         return;
   for (i = 0; i < numColumns; i++)
      columns[i] = temp[i];
}

GuiFancyList::Column *GuiFancyList::findColumn(int id)
{
   for (int i = 0; i < numColumns; i++)
      if (columns[i].id == id)
         return &columns[i];
   return NULL;
}

void GuiFancyList::setNumRows(int rows)
{
   if (rows < numRows)
   {
      if (rows > fixedSize.y)
         scrollPos.y += (numRows - rows) * cellHeight;
      else
         scrollPos.y = 0;
      if (scrollPos.y > 0)
         scrollPos.y = 0;
   }
   numRows = rows;
   scrollSelectionVisible();
   setUpdate();
}

void GuiFancyList::setSelectedRow(int row)
{
   if (row < -1 || row >= numRows)
   {
      selectedRow = -1;
      return;
   }
   selectedRow = row;
   setUpdate();
}

void GuiFancyList::setColumnWidth(int col, int width)
{
   if (col < 0 || col >= numColumns)
      return;
   if (width < columns[col].minWidth)
      width = columns[col].minWidth;
   if (width > columns[col].maxWidth)
      width = columns[col].maxWidth;
   columns[col].width = width;
   setUpdate();
}

void GuiFancyList::setColumnLimits(int col, int minWidth, int maxWidth)
{
   if (col < 0 || col >= numColumns)
      return;
   columns[col].minWidth = minWidth;
   columns[col].maxWidth = maxWidth;
   if (columns[col].width < minWidth)
      columns[col].width = minWidth;
   if (columns[col].width > maxWidth)
      columns[col].width = maxWidth;
}

void GuiFancyList::fitColumns()
{
   if (fixedSize.x >= numColumns)
      return;
   RectI rect;
   if (!getColumnsRect(rect))
      return;

   int total = 0;
   int i;
   for (i = fixedSize.x; i < numColumns; i++)
      total += columns[i].width;
   if (total >= rect.lowerR.x - rect.upperL.x)
      return;

   int add = ((rect.lowerR.x - rect.upperL.x) - total) / (numColumns - fixedSize.x);
   int used = 0;
   for (i = fixedSize.x; i < numColumns - 1; i++)
   {
      columns[i].width += add;
      if (columns[i].maxWidth < columns[i].width)
         columns[i].maxWidth = columns[i].width;
      used += columns[i].width;
   }
   columns[i].width = (rect.lowerR.x - rect.upperL.x) - used;
   if (columns[i].maxWidth < columns[i].width)
      columns[i].maxWidth = columns[i].width;
   if (columns[i].minWidth > columns[i].width)
      columns[i].minWidth = columns[i].width;
}

void GuiFancyList::onColumnSelect(int col)
{
   sortColumn = col;
   int key = columns[col].id;
   if (key == sortKey)
      sortIncreasing = !sortIncreasing;
   sortKey = key;
   sort();
   setUpdate();
}

void GuiFancyList::onCellSelect(int, int)
{
}

void GuiFancyList::onKeyRepeat(const Event &event)
{
   if (root->getFirstResponder() == this)
      onKeyDown(event);
}

bool GuiFancyList::getScrollArea(RectI &rect)
{
   bool ret = true;
   if (!getColumnsRect(rect))
      ret = false;
   rect.upperL.y = cellHeight * fixedSize.y + headerHeight;
   rect.lowerR.y = extent.y;
   return ret;
}

bool GuiFancyList::getColumnsRect(RectI &rect)
{
   rect.upperL.x = 0;
   rect.upperL.y = 0;
   rect.lowerR.x = extent.x;
   rect.lowerR.y = extent.y;
   if (fixedSize.x >= numColumns)
      return false;
   for (int i = 0; i < fixedSize.x; i++)
      rect.upperL.x += columns[i].width;
   if (rect.upperL.x >= rect.lowerR.x)
      return false;
   return true;
}

bool GuiFancyList::getRowsRect(RectI &rect)
{
   if (fixedSize.y >= numRows)
      return false;
   rect.upperL.x = 0;
   rect.upperL.y = cellHeight * fixedSize.y + headerHeight;
   rect.lowerR.x = extent.x;
   rect.lowerR.y = cellHeight * numRows + headerHeight;
   if (rect.lowerR.y > extent.y)
      rect.lowerR.y = extent.y;
   if (rect.upperL.y >= rect.lowerR.y)
      return false;
   return true;
}

void GuiFancyList::onKeyDown(const Event &event)
{
   RectI rect;
   switch (event.diKeyCode)
   {
      case DIK_RIGHT:
         if (getColumnsRect(rect))
         {
            int i;
            int x = scrollPos.x + rect.upperL.x;
            for (i = fixedSize.x; i < numColumns; i++)
            {
               int w = columns[i].width;
               x += w;
               if (x > rect.lowerR.x)
                  break;
            }
            if (i >= numColumns)
               i = numColumns - 1;
            int width = 0;
            for (int j = fixedSize.x; j <= i; j++)
               width += columns[j].width;
            scrollPos.x = (rect.lowerR.x - rect.upperL.x) - width;
         }
         setUpdate();
         break;

      case DIK_LEFT:
         if (getColumnsRect(rect))
         {
            int i;
            int x = scrollPos.x + rect.upperL.x;
            int last = fixedSize.x;
            for (i = fixedSize.x; i < numColumns; i++)
            {
               if (x >= rect.upperL.x)
                  break;
               last++;
               x += columns[i].width;
            }
            last--;
            if (last < fixedSize.x)
               last = fixedSize.x;
            int width = 0;
            for (i = fixedSize.x; i < last; i++)
               width += columns[i].width;
            scrollPos.x = -width;
         }
         setUpdate();
         break;

      case DIK_DOWN:
         selectedRow++;
         if (selectedRow >= numRows)
            selectedRow = numRows - 1;
         setSelectedRow(selectedRow);
         scrollSelectionVisible();
         break;

      case DIK_UP:
         selectedRow--;
         if (selectedRow < 0)
            selectedRow = 0;
         if (!numRows)
            selectedRow = -1;
         setSelectedRow(selectedRow);
         scrollSelectionVisible();
         break;

      default:
         Parent::onKeyDown(event);
   }
}

void GuiFancyList::onMouseDown(const Event &event)
{
   Parent::onMouseDown(event);
   setUpdate();
   if (!active)
      return;

   Point2I pt = globalToLocalCoord(event.ptMouse);
   int col;
   bool onEdge, leftHalf;
   if (pt.y > headerHeight)
   {
      if (findColumnHit(false, &col, pt, &onEdge, &leftHalf))
      {
         int row = (pt.y - headerHeight) / cellHeight;
         if (row < fixedSize.y)
         {
            setSelectedRow(row);
            onCellSelect(row, col);
         }
         else
         {
            RectI rect;
            if (getRowsRect(rect))
            {
               row = (pt.y - rect.upperL.y - scrollPos.y) / cellHeight + fixedSize.y;
               if (row < numRows)
               {
                  setSelectedRow(row);
                  onCellSelect(row, col);
               }
            }
         }
      }
   }
   else
   {
      if (findColumnHit(true, &col, pt, &onEdge, &leftHalf))
      {
         if (onEdge)
         {
            mouseState = ResizingColumn;
            mouseColumn = col;
            if (leftHalf)
               mouseColumn--;
            resizingFixed = mouseColumn < fixedSize.x;
            if (resizingFixed)
               calcResizeLimits();
            else
            {
               mouseDownPt = event.ptMouse;
               resizeStartWidth = columns[mouseColumn].width;
            }
         }
         else
         {
            mouseState = ClickingColumn;
            mouseColumn = col;
            mouseDownPt = event.ptMouse;
            findDropColumn(pt);
         }
      }
   }
}

void GuiFancyList::onMouseDragged(const Event &event)
{
   Parent::onMouseDragged(event);
   if (mouseState == None)
      return;

   if (mouseState == ResizingColumn)
   {
      if (resizingFixed)
         resizeFixedColumn(event);
      else
         resizeColumn(event);
      return;
   }

   if (mouseColumn < fixedSize.x || numColumns - fixedSize.x <= 1)
      mouseState = ClickingColumn;
   else
      mouseState = abs(event.ptMouse.x - mouseDownPt.x) > 4 ? DraggingColumn : ClickingColumn;

   if (mouseState == DraggingColumn)
   {
      RectI rect;
      if (getColumnsRect(rect))
      {
         rect.upperL = localToGlobalCoord(rect.upperL);
         rect.lowerR = localToGlobalCoord(rect.lowerR);
         Point2I pt = event.ptMouse;
         if (event.ptMouse.x < rect.upperL.x)
         {
            pt.set(rect.upperL.x, event.ptMouse.y);
            scrollPos.x += rect.upperL.x - event.ptMouse.x;
            if (scrollPos.x > 0)
            {
               scrollPos.x = 0;
               GuiFancyScrollList *sl = dynamic_cast<GuiFancyScrollList *>(parent);
               if (sl)
                  sl->resizeChildren();
            }
            root->setCursorPos(pt);
            setUpdate();
         }
         if (event.ptMouse.x > rect.lowerR.x)
         {
            pt.set(rect.lowerR.x, event.ptMouse.y);
            scrollPos.x += rect.lowerR.x - event.ptMouse.x;
            if (getContentExtent().x + scrollPos.x < rect.lowerR.x - rect.upperL.x)
            {
               scrollPos.x = (rect.lowerR.x - rect.upperL.x) - getContentExtent().x;
               GuiFancyScrollList *sl = dynamic_cast<GuiFancyScrollList *>(parent);
               if (sl)
                  sl->resizeChildren();
            }
            root->setCursorPos(pt);
            setUpdate();
         }
         pt = globalToLocalCoord(pt);
         findDropColumn(pt);
      }
   }
}

void GuiFancyList::findDropColumn(Point2I pt)
{
   RectI rect;
   getColumnsRect(rect);
   int x = rect.upperL.x + scrollPos.x;
   dropColumn = numColumns;
   for (int i = fixedSize.x; i < numColumns; i++)
   {
      int right = columns[i].width + x;
      if (pt.x < right)
      {
         dropColumn = i;
         if ((right - x) / 2 + x < pt.x)
         {
            dropColumn++;
            x = right;
         }
         break;
      }
      x = right;
   }
   dropPos.set(x, headerHeight);
   if (dropPos.x < rect.upperL.x)
      dropPos.x = rect.upperL.x;
   if (dropPos.x > rect.lowerR.x)
      dropPos.x = rect.lowerR.x;
}

void GuiFancyList::onMouseUp(const Event &event)
{
   Parent::onMouseUp(event);
   if (active)
   {
      Point2I pt = globalToLocalCoord(event.ptMouse);
      switch (mouseState)
      {
         case ClickingColumn:
         {
            int col;
            bool onEdge, leftHalf;
            if (pt.y <= headerHeight)   // nested ifs, not &&: retail keeps pt.y in esi (0x4f889f)
               if (findColumnHit(true, &col, pt, &onEdge, &leftHalf))
                  if (col == mouseColumn)
                     onColumnSelect(col);
            break;
         }
         case DraggingColumn:
            if (mouseColumn != dropColumn && dropColumn != mouseColumn + 1)
            {
               Column temp = columns[mouseColumn];
               if (mouseColumn < dropColumn)
               {
                  dropColumn--;
                  // retail 1.000: one byte short (size - 1), in both directions
                  memmove(&columns[mouseColumn], &columns[mouseColumn + 1], (dropColumn - mouseColumn) * sizeof(Column) - 1);
               }
               else
                  memmove(&columns[dropColumn + 1], &columns[dropColumn], (mouseColumn - dropColumn) * sizeof(Column) - 1);
               columns[dropColumn] = temp;
            }
            break;
      }
   }
   mouseState = None;
}

void GuiFancyList::calcResizeLimits()
{
   if (mouseColumn < 0 || mouseColumn >= numColumns || mouseColumn >= fixedSize.x)
      return;

   resizeMin = 0;
   int i;
   for (i = 0; i < mouseColumn; i++)
      resizeMin += columns[i].width;
   resizeMin += columns[mouseColumn].minWidth;

   resizeMax = extent.x;
   i = numColumns - 1;
   if (fixedSize.x < numColumns)
   {
      resizeMax -= 100;
      i = fixedSize.x - 1;
   }
   for (; i > mouseColumn; i--)
      resizeMax -= columns[i].minWidth;
}

void GuiFancyList::resizeFixedColumn(const Event &event)
{
   if (mouseColumn < 0 || mouseColumn >= numColumns || mouseColumn >= fixedSize.x)
      return;

   Point2I pt = globalToLocalCoord(event.ptMouse);
   if (resizeMin > pt.x)
      pt.x = resizeMin;
   if (resizeMax < pt.x)
      pt.x = resizeMax;

   int delta = columns[mouseColumn].width;
   columns[mouseColumn].width = columns[mouseColumn].minWidth + (pt.x - resizeMin);
   if (columns[mouseColumn].maxWidth < columns[mouseColumn].width)
      columns[mouseColumn].width = columns[mouseColumn].maxWidth;
   delta = columns[mouseColumn].width - delta;

   int last = fixedSize.x < numColumns ? fixedSize.x : numColumns;
   int n = last - mouseColumn - 1;
   if (n > 0)
   {
      for (int i = mouseColumn + 1; i < last; i++)
      {
         int change = columns[i].width;
         columns[i].width -= delta;
         if (columns[i].width < columns[i].minWidth)
         {
            columns[i].width = columns[i].minWidth;
            change = columns[i].width - change;
            delta += change;
         }
         else if (columns[i].width > columns[i].maxWidth)
         {
            columns[i].width = columns[i].maxWidth;
            change = columns[i].width - change;
            delta += change;
         }
         else
            break;
      }
   }

   if (parent)
   {
      GuiFancyScrollList *sl = dynamic_cast<GuiFancyScrollList *>(parent);
      if (sl)
         sl->resizeChildren();
   }
   setUpdate();
}

void GuiFancyList::resizeColumn(const Event &event)
{
   if (mouseColumn >= fixedSize.x && mouseColumn < numColumns)
   {
      int delta = event.ptMouse.x - mouseDownPt.x;
      columns[mouseColumn].width += delta - columns[mouseColumn].width + resizeStartWidth;
      if (columns[mouseColumn].width < columns[mouseColumn].minWidth)
         columns[mouseColumn].width = columns[mouseColumn].minWidth;
      if (columns[mouseColumn].width > columns[mouseColumn].maxWidth)
         columns[mouseColumn].width = columns[mouseColumn].maxWidth;

      if (parent)
      {
         if (mouseColumn == numColumns - 1)
         {
            RectI rect;
            if (getScrollArea(rect))
               scrollPos.x = (rect.lowerR.x - rect.upperL.x) - getContentExtent().x;
         }
         GuiFancyScrollList *sl = dynamic_cast<GuiFancyScrollList *>(parent);
         if (sl)
            sl->resizeChildren();
      }
      setUpdate();
   }
}

Int32 GuiFancyList::getMouseCursorTag()
{
   switch (mouseState)
   {
      case ClickingColumn:
         return mouseCursorTag;
      case ResizingColumn:
         return IDCUR_COLUMN_RESIZE;
      case DraggingColumn:
         return IDCUR_GRAB;
   }
   Point2I pt = globalToLocalCoord(root->getCursorPos());
   int col;
   bool onEdge, leftHalf;
   if (findColumnHit(true, &col, pt, &onEdge, &leftHalf) && onEdge)
      return IDCUR_COLUMN_RESIZE;
   return mouseCursorTag;
}

bool GuiFancyList::findColumnHit(bool header, int *col, Point2I pt, bool *onEdge, bool *leftHalf)
{
   int last = numColumns > fixedSize.x ? fixedSize.x : numColumns;
   int x = 0;
   int right;
   *onEdge = false;
   if (header)
   {
      if (pt.x < 0 || pt.y < 0 || pt.x >= extent.x || headerHeight < pt.y)
         return false;
   }
   else if (pt.x < 0 || headerHeight > pt.y || pt.x >= extent.x || extent.y <= pt.y)
      return false;

   for (*col = 0; *col < last; (*col)++)
   {
      right = columns[*col].width + x;
      if (pt.x < right)
      {
         int dl = pt.x - x;
         int dr = right - pt.x;
         if (dl < 4 || dr < 4)
            *onEdge = true;
         *leftHalf = pt.x < x + (right - x) / 2;
         return true;
      }
      x = right;
   }

   RectI rect;
   if (getColumnsRect(rect))
   {
      x = scrollPos.x + rect.upperL.x;
      for (*col = fixedSize.x; numColumns > *col; (*col)++)
      {
         right = columns[*col].width + x;
         if (pt.x < right)
         {
            int dl = pt.x - x;
            int dr = right - pt.x;
            if (dl < 4 || dr < 4)
               *onEdge = true;
            *leftHalf = pt.x < x + (right - x) / 2;
            return true;
         }
         x = right;
      }
   }
   return false;
}

void GuiFancyList::scrollSelectionVisible()
{
   setUpdate();
   RectI rect;
   bool visible = getRowsRect(rect);
   if (visible)
   {
      int height = (numRows - fixedSize.y) * cellHeight;
      if (height > rect.lowerR.y - rect.upperL.y && scrollPos.y + height < rect.lowerR.y)
         scrollPos.y = (rect.lowerR.y - rect.upperL.y) - height;
   }
   int fy;
   if (selectedRow >= 0 && selectedRow < numRows && selectedRow >= (fy = fixedSize.y) && visible)
   {
      int top = rect.upperL.y + scrollPos.y + (selectedRow - fy) * cellHeight;
      int bottom = cellHeight + top;
      if (top < rect.upperL.y || bottom > rect.lowerR.y)
      {
         if (top < rect.upperL.y)
            scrollPos.y += rect.upperL.y - top;
         if (bottom > rect.lowerR.y)
            scrollPos.y += rect.lowerR.y - bottom + 1;
      }
   }
}

Point2I GuiFancyList::getContentExtent()
{
   Point2I ext(0, 0);
   if (numRows > fixedSize.y)
      ext.y = (numRows - fixedSize.y) * cellHeight;
   if (numColumns > fixedSize.x)
      for (int i = fixedSize.x; i < numColumns; i++)
         ext.x += columns[i].width;
   return ext;
}

void GuiFancyList::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   RectI clipRect(updateRect.fMin.x, updateRect.fMin.y, updateRect.fMax.x, updateRect.fMax.y);
   clipRect.lowerR -= 1;
   if (clipRect.upperL.y > clipRect.lowerR.y)
      return;

   int last = numColumns > fixedSize.x ? fixedSize.x : numColumns;
   int x = offset.x;
   RectI rowsRect;
   bool rowsVisible = getRowsRect(rowsRect);
   rowsRect.upperL += offset;
   rowsRect.lowerR += offset;
   int i;
   for (i = 0; i < last; i++)
   {
      sfc->setClipRect(&clipRect);
      renderColumn(sfc, rowsVisible, Point2I(x, offset.y), clipRect, rowsRect, i);
      x += columns[i].width;
   }

   RectI colsRect;
   if (getColumnsRect(colsRect))
   {
      colsRect.upperL += offset;
      colsRect.lowerR += offset;
      x = colsRect.upperL.x + scrollPos.x;
      if (rectClip(&colsRect, &clipRect))
      {
         for (i = fixedSize.x; i < numColumns; i++)
         {
            sfc->setClipRect(&colsRect);
            renderColumn(sfc, rowsVisible, Point2I(x, offset.y), colsRect, rowsRect, i);
            x += columns[i].width;
         }
      }
   }

   sfc->setClipRect(&clipRect);
   Point2I start(offset.x + extent.x - 1, offset.y);
   Point2I end(start.x, offset.y + headerHeight);
   sfc->drawLine2d(&start, &end, headerLineColor);
   start.y = end.y;
   end.y = offset.y + extent.y;
   sfc->drawLine2d(&start, &end, gridColor);
   start.x = offset.x;
   end.y = offset.y + extent.y - 1;
   end.x = offset.x + extent.x - 1;
   start.y = end.y;
   sfc->drawLine2d(&start, &end, gridColor);

   if (mouseState == DraggingColumn)
   {
      Point2I pos = dropPos + offset;
      pos.x--;
      pos.y++;
      pos.x -= hReposBmp->getWidth() >> 1;
      sfc->drawBitmap2d(hReposBmp, &pos);
   }
}

void GuiFancyList::renderColumn(GFXSurface *sfc, bool rowsVisible, Point2I pos, RectI clip, RectI rowsRect, int col)
{
   int right = columns[col].width + pos.x;
   int last = fixedSize.y < numRows ? fixedSize.y : numRows;

   RectI rect(pos.x, pos.y, right - 1, pos.y + headerHeight);
   if (rectClip(&rect, &clip))
   {
      sfc->setClipRect(&rect);
      onRenderColumnHeader(sfc, col, pos);
   }

   int top = pos.y + headerHeight;
   int bottom = top + cellHeight;
   int row;
   for (row = 0; row < last; row++)
   {
      RectI cell(pos.x, top, right - 1, bottom);
      if (rectClip(&cell, &clip))
      {
         sfc->setClipRect(&cell);
         onRenderCell(sfc, col, Point2I(pos.x, top), row);
      }
      top += cellHeight;
      bottom += cellHeight;
   }

   if (rowsVisible)
   {
      RectI rowsClip(rowsRect);
      if (rectClip(&rowsClip, &clip))
      {
         sfc->setClipRect(&rowsClip);
         top = scrollPos.y + rowsRect.upperL.y;
         bottom = top + cellHeight;
         for (row = fixedSize.y; row < numRows; row++)
         {
            RectI cell(pos.x, top, right - 1, bottom);
            if (rectClip(&cell, &rowsClip))
            {
               sfc->setClipRect(&cell);
               onRenderCell(sfc, col, Point2I(pos.x, top), row);
            }
            top += cellHeight;
            bottom += cellHeight;
         }
      }
   }

   sfc->setClipRect(&clip);
   Point2I start(columns[col].width + pos.x - 1, pos.y + headerHeight);
   Point2I end(start.x, pos.y + extent.y);
   sfc->drawLine2d(&start, &end, gridColor);
}

void GuiFancyList::onRenderCell(GFXSurface *sfc, int col, Point2I pos, int)
{
   Point2I start(pos.x, pos.y + cellHeight);
   Point2I end(columns[col].width + pos.x, start.y);
   sfc->drawLine2d(&start, &end, gridColor);
}

void GuiFancyList::onRenderColumnHeader(GFXSurface *sfc, int col, Point2I pos)
{
   RectI rect(pos.x, pos.y, columns[col].width + pos.x - 1, pos.y + headerHeight - 1);
   sfc->drawRect2d_f(&rect, headerColor);
   if (col)
      rect.upperL.x--;
   sfc->drawRect2d(&rect, headerLineColor);

   GFXFont *font = hFont;
   if (columns[col].name[0])
   {
      bool sorted = columns[col].id == sortKey;
      int textWidth = font->getStrWidth(columns[col].name) + 5;
      int width = sorted ? hSortBmp->getWidth() + textWidth + 5 : textWidth;
      Point2I textPos;
      textPos.x = pos.x + 3;
      textPos.y = ((headerHeight - font->getHeight()) >> 1) + pos.y + textVPosDelta;
      if (width < rect.lowerR.x - rect.upperL.x)
      {
         sfc->drawText_p(font, &textPos, columns[col].name);
         textPos.x += textWidth;
      }
      else
      {
         int avail = rect.lowerR.x - rect.upperL.x - font->getStrWidth("...") - 5;
         if (sorted)
            avail -= hSortBmp->getWidth() + 5;
         char buf[256];
         strcpy(buf, columns[col].name);
         int i;
         char *p;
         for (i = strlen(buf) - 1, p = &buf[i]; i >= 0; i--, p--)
         {
            *p = '\0';
            if (font->getStrWidth(buf) < avail)
               break;
         }
         sfc->drawText_p(font, &textPos, buf);
         textPos.x += font->getStrWidth(buf) + 1;
         sfc->drawText_p(font, &textPos, "...");
         textPos.x += font->getStrWidth("...") + 5;
      }

      if (sorted)
      {
         textPos.y = ((headerHeight - hSortBmp->getHeight()) >> 1) + pos.y;
         if (sortIncreasing)
            sfc->drawBitmap2d(hSortBmp, &textPos, GFX_FLIP_Y);
         else
            sfc->drawBitmap2d(hSortBmp, &textPos);
      }
   }
}

Persistent::Base::Error GuiFancyList::write( StreamIO &sio, int version, int user )
{
   // retail 1.000: ten unused Int32s before the base class data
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
   sio.write(unused);
   return Parent::write(sio, version, user);
}

Persistent::Base::Error GuiFancyList::read( StreamIO &sio, int version, int user )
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
   sio.read(&unused);
   return Parent::read(sio, version, user);
}

void GuiFancyList::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(IDITG_ENUMERATE_LIST, numRows);
   insp->write(IDITG_ENUMERATE_LIST, false);
   insp->write(IDITG_ENUMERATE_LIST, fixedSize);
}

void GuiFancyList::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   Int32 rows;
   insp->read(IDITG_ENUMERATE_LIST, rows);
   setNumRows(rows);
   setUpdate();
   bool fit;
   insp->read(IDITG_ENUMERATE_LIST, fit);
   if (fit)
      fitColumns();
   insp->read(IDITG_ENUMERATE_LIST, fixedSize);
}

//------------------------------------------------------------------------------

GuiFancyScrollList::GuiFancyScrollList()
{
   list = NULL;
   contentCtrl = NULL;
   scrollCtrl = NULL;
   lastScroll.set(0, 0);
   lastContentPos.set(0, 0);
   pbaTag = IDPBA_SCROLL;
   headerColor = 240;
   lineColor = 238;
}

bool GuiFancyScrollList::onAdd()
{
   if (!Parent::onAdd())
      return false;
   if (Console->getBoolVariable("$Gui::NoAutoCreate", false))
      return true;

   scrollCtrl = new GuiScrollCtrl;
   scrollCtrl->pbaTag = pbaTag;
   scrollCtrl->forceHScrollBar = ScrollCtrl::ScrollBarAlwaysOn;
   scrollCtrl->forceVScrollBar = ScrollCtrl::ScrollBarAlwaysOn;
   scrollCtrl->willFirstRespond = false;
   manager->addObject(scrollCtrl);
   addObject(scrollCtrl);

   contentCtrl = new Control;
   manager->addObject(contentCtrl);
   scrollCtrl->addObject(contentCtrl);

   list = new GuiFancyList;
   manager->addObject(list);
   addObject(list);
   resizeChildren();
   return true;
}

void GuiFancyScrollList::setList(GuiFancyList *newList)
{
   if (!scrollCtrl)
      return;
   if (list)
   {
      manager->unregisterObject(list);
      delete list;
   }
   list = newList;
   addObject(newList);
   resizeChildren();
}

void GuiFancyScrollList::resizeChildren()
{
   if (!scrollCtrl)
      return;

   int barWidth;
   if (bool(scrollCtrl->getBitmapArray()))
      barWidth = scrollCtrl->getBitmapArray()->getBitmap(23)->getWidth();
   else
      barWidth = 0;

   list->position.set(0, 0);
   list->extent.set(extent.x - barWidth - 2, extent.y - barWidth - 2);

   RectI rect;
   list->getScrollArea(rect);
   scrollCtrl->extent.set(extent.x - rect.upperL.x + 2, extent.y - rect.upperL.y + 2);
   scrollCtrl->position = rect.upperL;
   scrollCtrl->position -= 1;

   contentCtrl->position = list->scrollPos;
   contentCtrl->extent = list->getContentExtent();
   contentCtrl->extent += 2;
   scrollCtrl->resize(scrollCtrl->position, scrollCtrl->extent);
   list->fitColumns();
   contentCtrl->vLineScroll = list->scroll_Line_V();
   contentCtrl->hLineScroll = list->scroll_Line_H();
}

void GuiFancyScrollList::setActive(bool active)
{
   if (!scrollCtrl)
      return;
   scrollCtrl->disabled = !active;
   list->active = active;
}

void GuiFancyScrollList::onPreRender()
{
   if (!scrollCtrl || !list)
      return;

   Point2I scroll = list->scrollPos;
   Point2I ext = list->getContentExtent();
   if (lastContentExtent != ext)
   {
      contentCtrl->extent = ext;
      contentCtrl->extent += 2;
      lastContentExtent = ext;
      scrollCtrl->resize(scrollCtrl->position, scrollCtrl->extent);
   }
   if (lastScroll != scroll)
   {
      contentCtrl->position = scroll;
      lastScroll = scroll;
      lastContentPos = scroll;
      scrollCtrl->resize(scrollCtrl->position, scrollCtrl->extent);
      list->setUpdate();
   }
   else
   {
      scroll = contentCtrl->position;
      if (lastContentPos != scroll)
      {
         Point2I p = scroll;   // a named copy: retail builds it before loading list (0x4fa478)
         list->scrollPos = p;
         lastScroll = scroll;
         lastContentPos = scroll;
         list->setUpdate();
      }
   }
}

void GuiFancyScrollList::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (list)
   {
      RectI rect(list->extent.x + offset.x - 1, offset.y, offset.x + extent.x - 1, list->headerHeight + offset.y - 1);
      sfc->drawRect2d_f(&rect, headerColor);
      sfc->drawRect2d(&rect, lineColor);
   }
   Parent::onRender(sfc, offset, updateRect);
}

void GuiFancyScrollList::resize(const Point2I &newPosition, const Point2I &newExtent)
{
   Parent::resize(newPosition, newExtent);
   if (scrollCtrl && list)
      resizeChildren();
}

void GuiFancyScrollList::editResized()
{
   Parent::editResized();
   if (scrollCtrl && list)
      resizeChildren();
}

Persistent::Base::Error GuiFancyScrollList::write( StreamIO &sio, int version, int user )
{
   // retail 1.000: ten unused Int32s before the base class data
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
   sio.write(unused);
   return Parent::write(sio, version, user);
}

Persistent::Base::Error GuiFancyScrollList::read( StreamIO &sio, int version, int user )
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
   sio.read(&unused);
   return Parent::read(sio, version, user);
}

void GuiFancyScrollList::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
}

void GuiFancyScrollList::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
}

};
