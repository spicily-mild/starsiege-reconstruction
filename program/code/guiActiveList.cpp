// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiActiveArray (member functions 0x4f63a4-0x4f6f18) and SimGui::GuiActiveList
// (0x4f6f28-0x4f77f4). Layout and names: guiActiveList.h (all names GUESSES). Written as ONE draft in retail address order; the
// lead's swaps lines cut it into parts at function starts.
// Bounds (evidence): the file starts at 0x4f631c, the GuiActiveArray constructor (first user of vtable 0x6d9d28); the 8-byte functions
// before it (0x4f62f8-0x4f6314: inspect jumps, two "add eax,-0x6c" thunks) are the thunk block of the preceding file (0x4f59f0, the
// swapped ChatController twin). 0x4f639c is the 8-byte setNumCols (`mov [eax+0x21ac],edx`, called from RecruitDelegate/HostDelegate).
// The file ends with the Responder thunks 0x4f6f20 (GuiActiveArray) and 0x4f77fc (GuiActiveList); 0x4f7804 is the GuiFancyList
// constructor (simGuiFancyList.cpp, its own file). No string literals; data = the two classes' vtables (0x6d9d28-0x6d9f6c).
#include "guiActiveList.h"
#include "simGuiActiveCtrl.h"

#define IDITG_ENUMERATE_LIST    1100029     // the tag of every inspector row here (0x10c8fd)

namespace SimGui
{

// 0x4f631c
GuiActiveArray::GuiActiveArray()
{
   for (int row = 0; row < 256; row++)
      for (int col = 0; col < 4; col++)
      {
         cells[row][col].fixed = false;
         cells[row][col].obj = 0;
      }
   numCols = 4;
   cellSize.set(50, 100);
   gap.set(5, 10);
   autoAction = false;
}

// 0x4f639c
void GuiActiveArray::setNumCols(int n)
{
   numCols = n;
}

// 0x4f63a4 (slot 13)
bool GuiActiveArray::onAdd()
{
   if (!Parent::onAdd())
      return false;
   return true;
}

// 0x4f63bc (slot 14)
void GuiActiveArray::onRemove()
{
   Parent::onRemove();
}

// 0x4f63c4 (slot 24)
void GuiActiveArray::removeObject(SimObject *obj)
{
   Point2I cell = findCell(obj);
   if (cell.x != -1)
   {
      cells[cell.y][cell.x].obj = 0;
      cells[cell.y][cell.x].fixed = false;
      Control *loose = takeLooseControl();
      if (loose)
         placeInFirstFree(loose);
      root->rebuildTabList();
   }
   Parent::removeObject(obj);
}

// 0x4f6438 (slot 18)
void GuiActiveArray::onDeleteNotify(SimObject *obj)
{
   Point2I cell = findCell(obj);
   if (cell.x != -1)
   {
      cells[cell.y][cell.x].obj = 0;
      cells[cell.y][cell.x].fixed = false;
      Control *loose = takeLooseControl();
      if (loose)
         placeInFirstFree(loose);
      root->rebuildTabList();
   }
   Parent::onDeleteNotify(obj);
}

// 0x4f64ac: the last placed-by-default control (fixed == false), taken out of its cell (0 = none)
Control *GuiActiveArray::takeLooseControl()
{
   int row, col;
   for (row = 255; row >= 0; row--)
      for (col = numCols - 1; col >= 0; col--)
      {
         if (cells[row][col].obj && !cells[row][col].fixed)
         {
            Control *ctrl = static_cast<Control *>(cells[row][col].obj);
            cells[row][col].obj = 0;
            return ctrl;
         }
      }
   return 0;
}

// 0x4f64f8: the cell holding obj, (-1, -1) if none
Point2I GuiActiveArray::findCell(SimObject *obj)
{
   for (int row = 0; row < 256; row++)
      for (int col = 0; col < 4; col++)
         if (cells[row][col].obj == obj)
            return Point2I(col, row);
   return Point2I(-1, -1);
}

// 0x4f6540 (slot 23)
SimObject *GuiActiveArray::addObject(SimObject *obj)
{
   SimObject *result = Parent::addObject(obj);
   placeInFirstFree(obj);
   return result;
}

// 0x4f6564
SimObject *GuiActiveArray::addObject(SimObject *obj, Point2I cell)
{
   SimObject *result = Parent::addObject(obj);
   if (cells[cell.y][cell.x].obj)
   {
      SimObject *old = cells[cell.y][cell.x].obj;
      cells[cell.y][cell.x].obj = obj;
      cells[cell.y][cell.x].fixed = true;
      placeInFirstFree(old);
   }
   else
   {
      cells[cell.y][cell.x].obj = obj;
      cells[cell.y][cell.x].fixed = true;
   }
   layoutCell(cell);
   return result;
}

// 0x4f6618
void GuiActiveArray::placeInFirstFree(SimObject *obj)
{
   bool found = false;
   int row = 0;
   int col = 0;
   do
   {
      for (col = 0; col < numCols; col++)
         if (!cells[row][col].obj)
         {
            found = true;
            break;
         }
      if (found)
         break;
      row++;
   }
   while (row < 256);
   cells[row][col].obj = obj;
   layoutCell(Point2I(col, row));
}

// 0x4f6684
void GuiActiveArray::layoutCell(Point2I cell)
{
   if (cells[cell.y][cell.x].obj)
      static_cast<Control *>(cells[cell.y][cell.x].obj)->position.set(cell.x * cellSize.x + gap.x, cell.y * cellSize.y + gap.y);
   for (int row = 255; row >= 0; row--)
      for (int col = numCols - 1; col >= 0; col--)
         if (cells[row][col].obj)
         {
            extent.y = (row + 1) * cellSize.y + gap.y;
            resize(position, extent);
            return;
         }
}

// 0x4f6740
void GuiActiveArray::layoutAll()
{
   for (int row = 0; row < 256; row++)
      for (int col = 0; col < numCols; col++)
         layoutCell(Point2I(col, row));
}

// 0x4f677c (slot 51; Responder vtable thunk 0x4f6f20)
void GuiActiveArray::onKeyDown(const Event &event)
{
   iterator i;
   Control *c;
   bool flag = false;
   switch (event.diKeyCode)
   {
      case DIK_LEFT:
      case DIK_UP:
      case DIK_RIGHT:
      case DIK_DOWN:
         break;
      case DIK_TAB:
         flag = true;
         break;
      default:
         Responder::onKeyDown(event);
   }
   if (flag)
   {
      if (event.modifier & SI_SHIFT)
      {
         for (i = begin(); i < end(); i++)
         {
            c = static_cast<Control *>(*i);
            root->makeFirstResponder(c);
            if (root->getFirstResponder() == c)
               break;
         }
         root->tabPrev();
      }
      else
      {
         for (i = end() - 1; i >= begin(); i--)
         {
            c = static_cast<Control *>(*i);
            root->makeFirstResponder(c);
            if (root->getFirstResponder() == c)
               break;
         }
         root->tabNext();
      }
   }
   else
   {
      Point2I cell = findCell(dynamic_cast<Control *>(root->getFirstResponder()));
      flag = false;
      for (;;)
      {
         switch (event.diKeyCode)
         {
            case DIK_DOWN:
               cell.y++;
               break;
            case DIK_UP:
               cell.y--;
               break;
            case DIK_LEFT:
               cell.x--;
               break;
            case DIK_RIGHT:
               cell.x++;
               break;
            default:
               return;
         }
         if (cell.x < 0)
         {
            cell.x = 0;
            flag = true;
         }
         if (cell.x >= numCols)
         {
            cell.x = numCols - 1;
            flag = true;
         }
         if (cell.y < 0)
         {
            cell.y = 0;
            flag = true;
         }
         if (cell.y >= 256)
         {
            cell.y = 255;
            flag = true;
         }
         c = dynamic_cast<Control *>(cells[cell.y][cell.x].obj);
         if (c && c->isVisible())
         {
            root->makeFirstResponder(c);
            if (root->getFirstResponder() == c)
            {
               if (autoAction)
               {
                  ActiveCtrl *active = dynamic_cast<ActiveCtrl *>(c);
                  if (active)
                     active->onAction();
               }
               scrollTo(cell.x, cell.y);
               return;
            }
         }
         if (flag)
            return;
      }
   }
}

// 0x4f6a20
void GuiActiveArray::scrollTo(int col, int row)
{
   RectI view(0, 0, parent->extent.x - 1, parent->extent.y);
   RectI cell(cellSize.x * col + position.x, cellSize.y * row + position.y, cellSize.x, cellSize.y);
   cell.lowerR += cell.upperL;
   if (!(view.upperL.y <= cell.upperL.y && cell.lowerR.y <= view.lowerR.y && cell.upperL.x >= view.upperL.x && cell.lowerR.x <= view.lowerR.x))
   {
      if (view.upperL.y > cell.upperL.y)
         position.y += view.upperL.y - cell.upperL.y;
      if (view.lowerR.y < cell.lowerR.y)
         position.y += view.lowerR.y - cell.lowerR.y;
      if (view.lowerR.x < cell.lowerR.x)
      {
         position.x += view.lowerR.x - cell.lowerR.x;
         cell.upperL.x = cellSize.x * col + position.x;
      }
      if (view.upperL.x > cell.upperL.x)
         position.x += view.upperL.x - cell.upperL.x;
      resize(position, extent);
   }
}

// 0x4f6b3c (slot 1)
Persistent::Base::Error GuiActiveArray::write( StreamIO &sio, int version, int user )
{
   // retail 1.000: seven unused Int32s first
   Int32 unused = 0;
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   Int32 act = autoAction;
   sio.write(act);
   sio.write(gap.x);
   sio.write(gap.y);
   sio.write(cellSize.x);
   sio.write(cellSize.y);
   sio.write(numCols);
   return Parent::write(sio, version, user);
}

// 0x4f6c90 (slot 0)
Persistent::Base::Error GuiActiveArray::read( StreamIO &sio, int version, int user )
{
   Int32 unused;
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   Int32 act;
   sio.read(&act);
   autoAction = act != 0;
   sio.read(&gap.x);
   sio.read(&gap.y);
   sio.read(&cellSize.x);
   sio.read(&cellSize.y);
   sio.read(&numCols);
   return Parent::read(sio, version, user);
}

// 0x4f6da8 (slot 12)
void GuiActiveArray::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(IDITG_ENUMERATE_LIST, numCols);
   insp->write(IDITG_ENUMERATE_LIST, gap);
   insp->write(IDITG_ENUMERATE_LIST, cellSize);
   insp->write(IDITG_ENUMERATE_LIST, autoAction);
}

// 0x4f6e60 (slot 11)
void GuiActiveArray::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(IDITG_ENUMERATE_LIST, numCols);
   insp->read(IDITG_ENUMERATE_LIST, gap);
   insp->read(IDITG_ENUMERATE_LIST, cellSize);
   insp->read(IDITG_ENUMERATE_LIST, autoAction);
   layoutAll();
}

// 0x4f6f18 (slot 48)
Int32 GuiActiveArray::scroll_Line_V(RectI &)
{
   return cellSize.y;
}

// 0x4f6f20: Responder vtable thunk (compiler generated)

//------------------------------------------------------------------------------

// 0x4f6f28
GuiActiveList::GuiActiveList() : starts(5), ends(5)
{
   orientation = 1;
}

// 0x4f6f6c (slot 23)
SimObject *GuiActiveList::addObject(SimObject *obj)
{
   SimObject *result = Parent::addObject(obj);
   appendControl(static_cast<Control *>(obj));
   return result;
}

// 0x4f6f90
void GuiActiveList::appendControl(Control *ctrl)
{
   Int32 pos = ends.size() != 0 ? ends.last() + 1 : 0;
   Int32 end;
   if (orientation == 1)
   {
      ctrl->position.y = pos;
      end = ctrl->extent.y + pos;
   }
   else
   {
      ctrl->position.x = pos;
      end = ctrl->extent.x + pos;
   }
   starts.push_back(pos);
   ends.push_back(end);
   if (orientation == 1)
      extent.y = end;
   else
      extent.x = end;
   resize(position, extent);
}

// 0x4f705c
void GuiActiveList::relayout()
{
   starts.clear();
   ends.clear();
   for (iterator i = begin(); i < end(); i++)
      appendControl(static_cast<Control *>(*i));
}

// 0x4f7098 (slot 51; Responder vtable thunk 0x4f77fc)
void GuiActiveList::onKeyDown(const Event &event)
{
   iterator i;
   Control *c;
   Control *current;
   bool prev = false;
   bool next = false;
   switch (event.diKeyCode)
   {
      case DIK_DOWN:
         next = orientation == 0;
         break;
      case DIK_UP:
         prev = orientation == 0;
         break;
      case DIK_LEFT:
         prev = orientation == 1;
         break;
      case DIK_RIGHT:
         next = orientation == 1;
         break;
      case DIK_TAB:
         prev = (event.modifier & SI_SHIFT) != 0;
         next = !prev;
         break;
      default:
         Responder::onKeyDown(event);
   }
   if (prev)
   {
      for (i = begin(); i < end(); i++)
      {
         c = static_cast<Control *>(*i);
         root->makeFirstResponder(c);
         if (root->getFirstResponder() == c)
            break;
      }
      root->tabPrev();
   }
   else if (next)
   {
      for (i = end() - 1; i >= begin(); i--)
      {
         c = static_cast<Control *>(*i);
         root->makeFirstResponder(c);
         if (root->getFirstResponder() == c)
            break;
      }
      root->tabNext();
   }
   else
   {
      for (i = begin(); i < end(); i++)
         if (static_cast<Control *>(*i) == root->getFirstResponder())
            break;
      current = static_cast<Control *>(root->getFirstResponder());
      bool edge = false;
      do
      {
         switch (event.diKeyCode)
         {
            case DIK_DOWN:
            case DIK_RIGHT:
               i++;
               break;
            case DIK_UP:
            case DIK_LEFT:
               i--;
               break;
            default:
               return;
         }
         if (i < begin())
         {
            edge = true;
            i = begin();
         }
         if (i >= end())
         {
            i = end() - 1;
            edge = true;
         }
         c = dynamic_cast<Control *>(*i);
         if (c && c->isVisible())
         {
            root->makeFirstResponder(c);
            if (root->getFirstResponder() == c)
            {
               ActiveCtrl *active = dynamic_cast<ActiveCtrl *>(c);
               if (active)
                  active->onAction();
               scrollTo(c);
               return;
            }
         }
      }
      while (!edge);
      root->makeFirstResponder(current);
      if (root->getFirstResponder() == current)
      {
         ActiveCtrl *active = dynamic_cast<ActiveCtrl *>(c);        // retail casts the loop's last control, not current
         if (active)
            active->onAction();
         scrollTo(current);
      }
   }
}

// 0x4f73dc
void GuiActiveList::scrollTo(Control *ctrl)
{
   if (size() != 0)
   {
      int index = 0;
      iterator i;
      for (i = begin(); i < end(); i++, index++)
         if (*i == ctrl)
            break;
      RectI view(0, 0, parent->extent.x - 1, parent->extent.y - 1);
      if (orientation == 1)
      {
         Int32 top = starts[index] + position.y;
         Int32 bottom = ends[index] + position.y;
         if (top < view.upperL.y)
            position.y += view.upperL.y - top;
         if (bottom > view.lowerR.y)
            position.y += view.lowerR.y - bottom;
      }
      else
      {
         Int32 left = starts[index] + position.x;
         Int32 right = ends[index] + position.x;
         if (left < view.upperL.x)
            position.x += view.upperL.x - left;
         if (right > view.lowerR.x)
            position.x += view.lowerR.x - right;
      }
      resize(position, extent);
   }
}

// 0x4f74d4 (slot 1)
Persistent::Base::Error GuiActiveList::write( StreamIO &sio, int version, int user )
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
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(spacing);
   sio.write(orientation);
   return Parent::write(sio, version, user);
}

// 0x4f7610 (slot 0)
Persistent::Base::Error GuiActiveList::read( StreamIO &sio, int version, int user )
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
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&spacing);
   sio.read(&unused);
   orientation = unused;
   return Parent::read(sio, version, user);
}

// 0x4f771c (slot 12)
void GuiActiveList::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(IDITG_ENUMERATE_LIST, orientation == 1);
   insp->write(IDITG_ENUMERATE_LIST, spacing);
}

// 0x4f7784 (slot 11)
void GuiActiveList::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   Bool vertical;
   insp->read(IDITG_ENUMERATE_LIST, vertical);
   insp->read(IDITG_ENUMERATE_LIST, spacing);
   orientation = vertical ? 1 : 0;
   relayout();
}

// 0x4f77f4 (slot 48)
Int32 GuiActiveList::scroll_Line_V(RectI &)
{
   return spacing;
}

};
