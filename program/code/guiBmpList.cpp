// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiBmpList, a GuiCellList whose cells are bitmaps loaded from a file pattern (retail
// 0x4e7920-0x4e7fc7). Layout and names: guiCellList_p.h (all names GUESSES, 0.3-0.4; sources.py found no relative in Tribes or the forks).
// Bounds (evidence): the file starts at the GuiBmpList constructor 0x4e7920 (60 B, calls the GuiCellList constructor 0x4e7134 of the previous
// file, vtable 0x6d8654, Responder vtable 0x6d8770; the only user of the vtable). It ends with the ten 8-byte Responder thunks 0x4e7f78-0x4e7fc0
// (the GUI file-end marker; the thunk at 0x4e7fc0 calls onMouseDown 0x4e71bc). Before the thunks come the Vector<Resource<GFXBitmap>> instances
// 0x4e7e94 (destructor, 48 B), 0x4e7ec4 (constructor, 28 B) and 0x4e7ee0 (resize, 152 B). The functions after 0x4e7fc8 (0x4e7fc8-0x4e80bb:
// small float getters with literals in the code, called from other files; a helper set that belongs to the next file) and the GuiCompList
// constructor 0x4e80bc (vtable 0x6d8900) are not this file's.
// Data: the vtable 0x6d8654 and the Responder vtable 0x6d8770; no literals ("skins" patterns belong to GuiCompList).
// 0x4e7d08 and 0x4e7d54 (write, read) are already in the relink as one twin file (GuiCellList_4e7d08.cpp), 0x4e795c as BitmapCtrl_g_4e795c.
#include "guiCellList_p.h"
#include "volstrm.h"
#include <new.h>
#include <windows.h>

namespace SimGui
{

// 0x4e7920
GuiBmpList::GuiBmpList() : bitmaps(5)
{
   path[0] = 0;
   onSelectedCursorTag = 0x224d6;
}

// 0x4e795c (slot 13)
bool GuiBmpList::onAdd()
{
   if (!SimpleText::onAdd())
      return false;
   loadBitmaps();
   return true;
}

// 0x4e797c (GUESS 0.3): loads every bitmap that matches the file pattern in path (the resource manager's volumes first, then the directory on
// disk) into the vector and sizes the list to them
void GuiBmpList::loadBitmaps()
{
   if (path[0])
   {
      ResourceManager *rm = getResourceManager(manager);
      if (rm)
      {
         Resource<GFXBitmap> hBmp;
         FindMatch fm(path, 256);
         getResourceManager(manager)->findMatches(&fm);
         int i;
         for (i = 0; i < fm.numMatches(); i++)
         {
            hBmp = rm->load(fm.matchList[i], true);
            if ((bool) hBmp)
            {
               bitmaps.increment();
               new (&bitmaps.last()) Resource<GFXBitmap>;
               bitmaps.last() = hBmp;
            }
         }
         WIN32_FIND_DATA fd;
         HANDLE h = FindFirstFile(path, &fd);
         if (h != INVALID_HANDLE_VALUE)
         {
            do
            {
               hBmp = rm->load(fd.cFileName, true);
               if ((bool) hBmp)
               {
                  bitmaps.increment();
                  new (&bitmaps.last()) Resource<GFXBitmap>;
                  bitmaps.last() = hBmp;
               }
            } while (FindNextFile(h, &fd));
         }
         setNumCells(bitmaps.size());
      }
   }
}

// 0x4e7c48 (slot 67): the bitmap of the cell and a two-line frame round it (0xf1 for the selected cell, 0xec for the others)
void GuiBmpList::onRenderCell(GFXSurface *sfc, Int32 index, Point2I offset)
{
   RectI rect(offset.x, offset.y, offset.x + cellSize.x - 2, offset.y + cellSize.y - 2);
   sfc->drawBitmap2d(bitmaps[index], &offset, GFX_FLIP_NONE);
   drawFrame(sfc, &rect, index == selected ? 0xf1 : 0xec);
   rect.upperL.x++;
   rect.upperL.y++;
   rect.lowerR.x--;
   rect.lowerR.y--;
   drawFrame(sfc, &rect, index == selected ? 0xf1 : 0xec);
}

// 0x4e7d08 (slot 1; a twin file, GuiCellList_4e7d08.cpp, holds it with read in the relink)
Persistent::Base::Error GuiBmpList::write( StreamIO &sio, int version, int user )
{
   sio.write(8, &cellSize);
   sio.write(0x51, path);
   return Parent::write(sio, version, user);
}

// 0x4e7d54 (slot 0)
Persistent::Base::Error GuiBmpList::read( StreamIO &sio, int version, int user )
{
   sio.read(8, &cellSize);
   sio.read(0x51, path);
   return Parent::read(sio, version, user);
}

// 0x4e7da0 (slot 12)
void GuiBmpList::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(0x10c8fd, cellSize);
   insp->write(0x10c8fd, path);
}

// 0x4e7e30 (slot 11)
void GuiBmpList::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(0x10c8fd, cellSize);
   insp->read(0x10c8fd, path);
   loadBitmaps();
}

};
