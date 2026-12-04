// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiProfilePack, the picture grid of the player-profile screen (pilot faces from
// faces\*.bmp or squad logos from logos\*.bmp, 2 or 4 columns of 108 or 54 pixel cells). Layout and names: guiProfilePack_p.h (class
// name verified by RTTI; all other names GUESSES 0.3; sources.py found no relative in Tribes, the forks, Tribes 2 or the June 1999 debug build).
// Bounds (evidence): the file starts at 0x4d63d4, the qsort compare function of loadProfiles (0x4d6740 pushes 0x4d63d4; it compares the
// names of two Entry pointers), in the relink the part simGuiProfilePack_p0.cpp (until 2026-11-27 the twin J11Dbg_4d63d4.cpp); then the constructor
// 0x4d63f4 (calls the ArrayCtrl constructor 0x5bdda4, stores vtable 0x6d5e10 and Responder vtable 0x6d5f2c). It ends with the
// Vector<Entry*> template triple (0x4d6e7c destructor, 0x4d6eac constructor, 0x4d6ec8 resize) and the eleven 8-byte Responder thunks
// 0x4d6f60-0x4d6fb0 (the GUI file-end marker); 0x4d6fb8 is the GuiButton constructor (vtable 0x6d5fcc), the first function of
// simGuiButton.cpp. The previous file's data ends at 0x6d5dd4.
// Data: ".sae" at 0x6d5dd4 (the simAction.h default-argument literal), the five literals 0x6d5dd9-0x6d5e03 (faces\*.bmp, faces\,
// logos\*.bmp, logos\, %s%s), then the RTTI pointer and vtable 0x6d5e10, the Responder vtable 0x6d5f2c.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "simAction.h"
#include "guiProfilePack_p.h"

namespace SimGui
{

// 0x4d63d4 (in the relink: simGuiProfilePack_p0.cpp, two locals as there): qsort compare of two Entry pointers by name (GUESS name;
// the callee 0x671af8 is stricmp, Tribes program/code/stdlib.asm)
static int __cdecl compareEntries(const void *a, const void *b)
{
   return stricmp((*(GuiProfilePack::CellItem **) a)->name, (*(GuiProfilePack::CellItem **) b)->name);
}

// 0x4d63f4
GuiProfilePack::GuiProfilePack()
: entries(5)
{
   onSelectedCursorTag = 0x224d6;
   profileType = 0;
   ascending = true;
}

// 0x4d6444 (slot 7)
GuiProfilePack::~GuiProfilePack()
{
}

// 0x4d64a8 (slot 13)
bool GuiProfilePack::onAdd()
{
   if (! Parent::onAdd())
      return false;
   frameBitmaps = SimResource::loadByTag(manager, 0x29827, true);
   for (int i = 0; i < 3; i++)
      frameBitmaps->getBitmap(i)->attribute |= BMA_TRANSPARENT;
   loadProfiles(profileType);
   return true;
}

// 0x4d6550 (slot 14)
void GuiProfilePack::onRemove()
{
   Parent::onRemove();
   clearEntries();
}

// 0x4d6564
void GuiProfilePack::clearEntries()
{
   for (int i = 0; i < entries.size(); i++)
   {
      delete entries[i];
   }
   entries.clear();
}

// 0x4d65b8
void GuiProfilePack::loadProfiles(Int32 type)
{
   const char *pattern = NULL;
   const char *dir = NULL;
   profileType = type;
   ascending = true;
   switch (profileType)
   {
      case 0:
         cellSize.set(108, 108);
         pattern = "faces\\*.bmp";
         size.x = 2;
         dir = "faces\\";
         break;
      case 1:
         cellSize.set(54, 54);
         pattern = "logos\\*.bmp";
         size.x = 4;
         dir = "logos\\";
         break;
   }
   clearEntries();

   char buffer[256];
   WIN32_FIND_DATA findData;
   HANDLE hFind = FindFirstFile(pattern, &findData);
   if (hFind != INVALID_HANDLE_VALUE)
   {
      do
      {
         sprintf(buffer, "%s%s", dir, findData.cFileName);
         CellItem *entry = new CellItem;
         entry->bitmap = SimResource::loadByName(manager, buffer, true);
         if (bool(entry->bitmap) && entry->bitmap->getBitDepth() == 8)
         {
            entry->name = stringTable.insert(buffer);
            entries.push_back(entry);
         }
      }
      while (FindNextFile(hFind, &findData));
      FindClose(hFind);
   }
   qsort(entries.address(), entries.size(), sizeof(CellItem *), compareEntries);
   size.y = entries.size() / size.x;
   if (entries.size() % size.x)
      size.y++;
   if (entries.size())
      setSelectedCell(Point2I(0, 0));
   else
      setSelectedCell(Point2I(-1, -1));
}

// 0x4d67cc
void GuiProfilePack::setAscending(bool asc)
{
   if (asc == ascending)
      return;
   ascending = asc;
   int half = entries.size() / 2;
   for (int i = 0; i < half; i++)
   {
      CellItem *swap = entries[i];
      entries[i] = entries[entries.size() - i - 1];
      entries[entries.size() - i - 1] = swap;
   }
   if (entries.size())
      setSelectedCell(Point2I(0, 0));
   else
      setSelectedCell(Point2I(-1, -1));
}

// 0x4d6860 (slot 53): as ActiveCtrl::onMouseMove (Tribes simGuiActiveCtrl.cpp:61) after the ArrayCtrl one
void GuiProfilePack::onMouseMove(const Event &event)
{
   Parent::onMouseMove(event);
   mouseCursorTag = stateOver ? onSelectedCursorTag : 0;
}

// 0x4d6888
void GuiProfilePack::setSelected(const char *name)
{
   StringTableEntry entryName = stringTable.insert(name);
   for (int i = 0; i < entries.size(); i++)
   {
      if (entries[i]->name == entryName)
      {
         cellSelected(Point2I(i % size.x, i / size.x));
         return;
      }
   }
}

// 0x4d68e8
StringTableEntry GuiProfilePack::getSelected()
{
   if (selectedCell.x < 0 || selectedCell.y < 0)
      return NULL;
   int index = selectedCell.y * size.x + selectedCell.x;
   if (index < entries.size())
      return entries[index]->name;
   return NULL;
}

// 0x4d6928 (slot 62)
bool GuiProfilePack::cellSelected(Point2I cell)
{
   if (cell.y * size.x + cell.x < entries.size())
   {
      Parent::cellSelected(cell);
      onAction();
      setUpdate();
      return true;
   }
   return false;
}

// 0x4d6978 (slot 43)
void GuiProfilePack::onPreRender()
{
   Parent::onPreRender();
}

// 0x4d6980 (slot 66)
void GuiProfilePack::onRenderCell(GFXSurface *sfc, Point2I offset, Point2I cell, bool selected, bool)
{
   int index = cell.y * size.x + cell.x;
   if (index >= entries.size())
      return;

   Resource<GFXBitmap> bitmap = entries[index]->bitmap;
   Point2I at(offset.x + 2, offset.y + 1);
   Point2I stretch(cellSize.x - 3, cellSize.y - 3);
   sfc->drawBitmap2d(bitmap, &at, &stretch);

   GFXBitmap *corner = frameBitmaps->getBitmap(selected ? 2 : 1);
   DWORD color = selected ? 0xec : 0xee;
   sfc->drawRect2d(&RectI(offset.x + 1, offset.y, offset.x + cellSize.x - 3, offset.y + cellSize.y - 2), color);
   sfc->drawLine2d(&Point2I(offset.x, offset.y + 3), &Point2I(offset.x, offset.y + cellSize.y - 3), color);
   sfc->drawLine2d(&Point2I(offset.x + cellSize.x - 2, offset.y + 3), &Point2I(offset.x + cellSize.x - 2, offset.y + cellSize.y - 3), color);
   sfc->drawBitmap2d(corner, &offset, GFX_FLIP_NONE);
   sfc->drawBitmap2d(corner, &Point2I(offset.x + cellSize.x - 1 - corner->width, offset.y), GFX_FLIP_X);
   sfc->drawBitmap2d(corner, &Point2I(offset.x, offset.y + cellSize.y - 1 - corner->height), GFX_FLIP_Y);
   sfc->drawBitmap2d(corner, &Point2I(offset.x + cellSize.x - 1 - corner->width, offset.y + cellSize.y - 1 - corner->height), GFX_FLIP_XY);
}

// 0x4d6c5c (slot 12)
void GuiProfilePack::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(0x10c8fd, profileType);
}

// 0x4d6c9c (slot 11)
void GuiProfilePack::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(0x10c8fd, profileType);
   loadProfiles(profileType);
}

// 0x4d6ce8 (slot 0): eight unused dwords before the type (GUESS: room kept for later fields)
Persistent::Base::Error GuiProfilePack::read( StreamIO &sio, int version, int user )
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
   Int32 type;
   sio.read(&type);
   profileType = type;
   return Parent::read(sio, version, user);
}

// 0x4d6da4 (slot 1)
Persistent::Base::Error GuiProfilePack::write( StreamIO &sio, int version, int user )
{
   Int32 zero = 0;
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(profileType);
   return Parent::write(sio, version, user);
}

};
