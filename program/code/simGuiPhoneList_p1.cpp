// Reconstruction (retail 1.000, Starsiege-only; class run `phonelist1` 2026-11-30), PART 1 of simGuiPhoneList.cpp: retail 0x4e6678, the qsort comparator (188 B).
// The static sort key / direction it reads (retail 0x6d82d0 / 0x6d82d4) are defined in part 2. Bounds and layout: simGuiPhoneList.cpp, guiPhoneList_p.h.
#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "simGuiCanvas.h"
#include "guiPhoneList_p.h"
#include "simTagDictionary.h"
#include "m_qsort.h"
#include "simAction.h"   // ".sae" (C38)
#include "grdBlock.h"    // ".dtb"
#include "grdFile.h"     // ".dtf"

namespace SimGui
{

extern int gSortKey;
extern bool gSortInc;

// 0x4e6678 (GUESS 0.3): qsort comparator over Entry rows; key 0 = name, 1 = address, ties fall through to the address
int _USERENTRY comparePhones(const void *pa, const void *pb)
{
   const GuiPhoneList::Entry *a = (const GuiPhoneList::Entry *) pa;
   const GuiPhoneList::Entry *b = (const GuiPhoneList::Entry *) pb;
   bool tie = false;
   bool less = true;
   switch (gSortKey)
   {
      case 0:
      {
         int c = stricmp(a->name, b->name);
         if (c == 0)
            tie = true;
         else
            less = c < 0;
         break;
      }
      case 1:
      {
         int c = stricmp(a->address, b->address);
         if (c == 0)
            tie = true;
         else
            less = c < 0;
         break;
      }
   }
   if (tie)
   {
      int c = stricmp(a->address, b->address);
      if (c == 0)
         return 0;
      less = c < 0;
   }
   if (less)
   {
      int r = -1;
      if (!gSortInc)
         r += 2;
      return r;
   }
   int r = 1;
   if (!gSortInc)
      r += -2;
   return r;
}

};
