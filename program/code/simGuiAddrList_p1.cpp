// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiAddrList (run `addrlist1`), part p1 of simGuiAddrList.cpp: retail 0x4e3b9c (vfunc_68, 33 B). Bounds and evidence: simGuiAddrList.cpp. Names GUESSES (0.3).
#include <string.h>
#include "guiAddrList_p.h"

namespace SimGui
{

// 0x4e3b9c (slot 66)
void GuiAddrList::vfunc_68(Entry &entry)
{
   if (entry.text)
      delete [] entry.text;
   if (entry.data)
      delete [] (char *)entry.data;
}


};
