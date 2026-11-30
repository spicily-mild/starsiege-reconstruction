// Reconstruction (retail 1.000, Starsiege-only; lead 2026-11-30), PART 4 of simGuiServerList.cpp: retail 0x4e5d3c-0x4e5dfc (clear, sort;
// both exact). compareServers lives in part 3 (public there, static in the 1999 file). See simGuiServerList.cpp for bounds.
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

// the sort of the list: retail 0x6d7ff0 / 0x6d7ff4, defined in simGuiServerList.cpp (not swapped); resolved by address in the relink
extern int gServerSortKey;
extern bool gServerSortInc;

int _USERENTRY compareServers(const void *pa, const void *pb);   // part 3 (0x4e4a64)

// 0x4e5d3c (GUESS 0.3)
void GuiServerList::clear()
{
   numRows = 0;
   for (int i = 0; i < servers.size(); i++)
      delete servers[i];
   servers.clear();
   delete [] selectedAddress;
   selectedAddress = 0;
}

// 0x4e5da0, slot 66
void GuiServerList::sort()
{
   numRows = servers.size();
   gServerSortKey = sortKey;
   gServerSortInc = sortIncreasing;
   if (servers.size() > 1)
      m_qsort(servers.address(), servers.size(), 4, compareServers);
   findSelectedAddress();
   setUpdate();
}
} // namespace SimGui
