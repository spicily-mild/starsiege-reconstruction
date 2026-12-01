// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiSquadMissionHistoryCtrl (retail 0x4db108-0x4db344).
// Layout and names: guiSquadSummaryCtrl2_p.h (names GUESSES 0.3).
// Bounds (evidence, run squadsummary2 2026-12-01): this is the second class of the 1999 file whose first part is simGuiSquadSummaryCtrl.cpp
// (GuiSquadSummaryCtrl 0x4dadbc-0x4db014, helperSet_4db014.cpp 0x4db014-0x4db108 between them). The part starts at the constructor 0x4db108 (only user of
// vtable 0x6d6644) and ends at the end of onWake 0x4db344; the next function, 0x4db344, is GuiYNButton's constructor (simGuiYNButton.cpp).
// Data: the literals "%s\n" "None" 0x6d662f-0x6d6637 (ends on the dword 0x6d6638), then the type descriptor pointer and vtable 0x6d6644.
#include "simAction.h"          // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" before the first literal (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "guiSquadSummaryCtrl2_p.h"

namespace SimGui
{


// 0x4db108
GuiSquadMissionHistoryCtrl::GuiSquadMissionHistoryCtrl()
{
}

// 0x4db124 (slot 7, the deleting destructor)
GuiSquadMissionHistoryCtrl::~GuiSquadMissionHistoryCtrl()
{
}

// 0x4db158 (slot 44): the squad logo, the squad name and the names of the missions seen (all but the last), one per line; the list control grows to its
// lines and this control's height follows it
void GuiSquadMissionHistoryCtrl::onWake()
{
   Control *content = root->getContentControl();
   GuiButton *logo = dynamic_cast<GuiButton *>(content->findControlWithTag(0x2345c));
   if (logo)
      logo->setBitmap(gSaveGame.str16e8, 0, 0);
   SimpleText *name = dynamic_cast<SimpleText *>(content->findControlWithTag(0x2345d));
   if (name)
      name->setText(gSaveGame.str16ec);
   GuiTextWrap *list = dynamic_cast<GuiTextWrap *>(content->findControlWithTag(0x2345e));
   if (!list)
      return;
   char buf[1028];
   Point2I unused1, unused3;
   buf[0] = 0;
   int i = 0, n = 0;
   for (; i < gSaveGame.inventoryNames.size() - 1; i++)
      n += sprintf(buf + n, "%s\n", gSaveGame.inventoryNames[i]);
   if (!strlen(buf))
      strcpy(buf, "None");
   list->setText(buf);
   list->extent.y = list->getMinYExtent();
   list->resize(list->position, list->extent);
   extent.y = list->position.y + list->extent.y + 5;
   resize(position, extent);
}

};
