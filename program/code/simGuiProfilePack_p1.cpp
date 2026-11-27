// Reconstruction (retail 1.000), partial file of simGuiProfilePack.cpp (SimGui::GuiProfilePack; names GUESSES 0.3, see
// guiProfilePack_p.h): retail 0x4d64a8-0x4d697f, onAdd .. onPreRender (10 functions), _DATA 0x6d5dd4-0x6d5e03 (".sae" of
// simAction.h and the five literals of loadProfiles). Left out: the constructor and destructor (they emit the vtable, C30) and
// onRenderCell 0x4d6980 (DIFF). The qsort compare function 0x4d63d4 is the twin file recon/twins/int/code/J11Dbg_4d63d4.cpp in the
// relink, so this part calls it by the twin's name (in simGuiProfilePack.cpp it is compareEntries, GUESS name).
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "simAction.h"
#include "guiProfilePack_p.h"

void __cdecl J11Dbg_4d63d4(int **a, int **b);   // the twin's name for compareEntries (0x4d63d4)

namespace SimGui
{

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
         Entry *entry = new Entry;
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
   qsort(entries.address(), entries.size(), sizeof(Entry *), (int (__cdecl *)(const void *, const void *)) J11Dbg_4d63d4);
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
      Entry *swap = entries[i];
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

};
