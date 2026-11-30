// Reconstruction (retail 1.000, Starsiege-only; class run `gsl1` 2026-11-30), PART 1 of simGuiServerList.cpp: retail 0x4e56f4-0x4e5c68
// (onCellSelect, setSelectedRow, findSelectedAddress, addAddress, addServer; 2,372 B, all exact; no literals). See simGuiServerList.cpp for bounds.
#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "simGuiCanvas.h"
#include "simGuiServerList.h"
#include "simTagDictionary.h"
#include "console.h"
#include "m_qsort.h"

namespace SimGui
{

typedef ESCSDelegate::GameInfo GameInfo;

// 0x4e56f4, slot 69: a click on the favorite column toggles the flag of the row
void GuiServerList::onCellSelect(int row, int col)
{
   if (columns[col].id == 9)
   {
      servers[row]->b5e = !servers[row]->b5e;
      setUpdate();
   }
}

// 0x4e5734, slot 67: remember the address of the selected row
void GuiServerList::setSelectedRow(int row)
{
   Parent::setSelectedRow(row);
   delete [] selectedAddress;
   selectedAddress = 0;
   if (selectedRow >= 0 && selectedRow < numRows)
      selectedAddress = strnew(servers[selectedRow]->address);
}

// 0x4e57b8 (GUESS): after a sort, find the remembered address again and select its row, else clear the selection
void GuiServerList::findSelectedAddress()
{
   bool found = false;
   if (selectedAddress)
   {
      for (int i = 0; i < servers.size(); i++)
      {
         if (!strcmp(selectedAddress, servers[i]->address))
         {
            selectedRow = i;
            found = true;
            break;
         }
      }
   }
   if (!found)
   {
      selectedRow = -1;
      delete [] selectedAddress;
      selectedAddress = 0;
   }
}

// 0x4e583c (GUESS 0.3): add a favorite / typed-in address as a server row that has not answered yet
void GuiServerList::addAddress(const char *name, const char *address, bool favorite)
{
   GameInfo info;
   info.serverName[0] = '\0';
   if (name)
   {
      strncpy(info.serverName, name, 0x16);
      info.serverName[0x15] = '\0';
   }
   strncpy(info.address, address, 0x28);
   info.address[0x27] = '\0';
   info.version[0] = '\0';
   info.valid = false;
   info.match = true;
   info.b5e = favorite;
   info.ping = 99999;
   info.flags = 0;
   addServer(&info);
}

// 0x4e5974 (GUESS 0.3): copy a record into the list (replacing the one with the same address, keeping its favorite flag), then sort
void GuiServerList::addServer(GameInfo *info)
{
   bool replaced = false;
   info->serverName[0x15] = '\0';       // retail 0x4e597d, 0x4e5981: the name and the address are cut before the copy
   info->address[0x27] = '\0';
   GameInfo *copy = new GameInfo;
   *copy = *info;
   for (int i = 0; i < servers.size(); i++)
   {
      if (!strcmp(info->address, servers[i]->address))
      {
         copy->b5e = servers[i]->b5e;
         delete servers[i];
         servers[i] = copy;
         replaced = true;
         break;
      }
   }
   if (!replaced)
      servers.push_back(copy);
   sort();
}

};
