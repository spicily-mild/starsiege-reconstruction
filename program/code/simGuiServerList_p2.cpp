// Reconstruction (retail 1.000, Starsiege-only; class run `gsl1` 2026-11-30), PART 2 of simGuiServerList.cpp: retail 0x4e650c, GuiServerScrollList::onWake
// (56 B, exact). The scroll list's vtable 0x6d4eb4 lies in another file. See simGuiServerList.cpp for bounds.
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

// 0x4e650c, slot 44 of GuiServerScrollList (GUESS 0.3): make the list and hand it to the scroll container
void GuiServerScrollList::onWake()
{
   GuiServerList *list = new GuiServerList;
   manager->addObject(list);
   setList(list);
}
};
