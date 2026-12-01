// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiSquadSummaryCtrl (this run: the functions of retail 0x4dadbc-0x4db014).
// Layout and names: guiSquadSummaryCtrl_p.h (names GUESSES 0.3).
// Bounds (evidence, run squadsummary 2026-12-01): the previous file (GuiVehicleSummaryCtrl) ends with its header helper set 0x4dacc8-0x4dadbc
// (helperSet_4dacc8.cpp); this file starts at the constructor 0x4dadbc (the only user of vtable 0x6d6508). After onWake 0x4dae0c comes the
// header helper set 0x4db014-0x4db108 (helperSet_4db014.cpp) of the unit GuiSquadSummaryCtrl+GuiSquadMissionHistoryCtrl, so the 1999 file also
// holds GuiSquadMissionHistoryCtrl (0x4db108..); the 28 B + 52 B + body shape repeats there. Data: the header literals ".dtb"/".dtf" (C38),
// the literals "" "" "%d" 0x6d64f7-0x6d64fb (end on the dword 0x6d64fc), then the type descriptor pointer and vtable 0x6d6508.
#include "simAction.h"          // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" before the first literal (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "guiSquadSummaryCtrl_p.h"

namespace SimGui
{

// 0x4dadbc
GuiSquadSummaryCtrl::GuiSquadSummaryCtrl()
{
}

// 0x4dadd8 (slot 7, the deleting destructor)
GuiSquadSummaryCtrl::~GuiSquadSummaryCtrl()
{
}

// 0x4dae0c (slot 44): FUNCTIONAL (funcdiff -S identical after normalisation, 99.4% raw): the only difference is the register of the two
// pilot-row pointers (retail names=esi, kills=edi; here the other way, so the two `add` lines swap). Tried: decl order, init order, increment
// order and form (11 spellings) and the permuter (found `4 > i`, which gives the top-of-loop test). The logo, the squad name and per pilot the name and the kill count
void GuiSquadSummaryCtrl::onWake()
{
   logo = dynamic_cast<GuiButton *>(root->getContentControl()->findControlWithTag(0x23443));
   if (logo)
      logo->setBitmap(gSaveGame.str16e8, 0, 0);
   name = dynamic_cast<SimpleText *>(root->getContentControl()->findControlWithTag(0x23444));
   if (name)
      name->setText(gSaveGame.str16ec);
   char buf[256];
   SimpleText *names[4];
   SimpleText *kills[4];
   for (int i = 0; i < 4; i++)
   {
      names[i] = dynamic_cast<SimpleText *>(root->getContentControl()->findControlWithTag(0x23445 + i));
      if (names[i])
         names[i]->setText("");
      kills[i] = dynamic_cast<SimpleText *>(root->getContentControl()->findControlWithTag(0x23449 + i));
      if (kills[i])
         kills[i]->setText("");
   }
   SimpleText **k, **n;
   Pilot **p;
   int i;
   for (i = 0, k = kills, n = names, p = gSaveGame.current; 4 > i; i++, p++)
   {
      if (*p && *n && *k)
      {
         sprintf(buf, "%d", (*p)->kills);
         (*n)->setText((*p)->name);
         (*k)->setText(buf);
         n++;
         k++;
      }
   }
}

};
