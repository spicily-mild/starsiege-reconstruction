// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiActionScrollList::onWake, part 4 of guiActionList.cpp: retail 0x5064fc-0x506534 (1 function, no literals).
#include "simAction.h"          // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" before the first literal (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "guiActionList.h"

namespace SimGui
{

// 0x5064fc: create the action list and make it the list of this scroll control (GUESS 0.4)
void GuiActionScrollList::onWake()
{
   GuiActionList *newList = new GuiActionList;
   manager->addObject(newList);
   setList(newList);
}

};
