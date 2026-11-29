// Reconstruction (retail 1.000), Starsiege-only: the recruit-a-pilot screen, SimGui::RecruitDelegate (retail 0x530b24-0x530fcc, ONE 1999 file; the
// Host game screen's file, hostDelegate.cpp, follows at 0x530fcc). Names are GUESSES (0.3-0.5); layout: recon/include/recruitDelegate_p.h.
// Bounds (evidence, recdel 2026-11-22): the file starts at 0x530b24 (the RecruitDelegate constructor, first user of the vtable 0x6e2240; the
// previous file ends with the ProfileDelegate Responder thunk + helper block 0x530a28, 252 B, whose vtable slot sits at 0x6e21e8). The data begins at
// 0x6e21f4 with the header default-argument literals ".sae" ".dtb" ".dtf" (C38), then the three literals of this file, then the type descriptor
// (0x6e2234), the class vtable 0x6e2240 (33 slots) and the Responder vtable 0x6e22cc (slot 0x6e2304 = the thunk 0x530e6c into vfunc_32). The code ends
// with that 8-byte thunk, an Axis/Timer helper block (0x530e74-0x530f67: float accessors, Timer::reset/getElapsed callers; NOT written, the delinker keeps
// it from retail) and an inline string compare (0x530f68, 100 B, not written). 0x530fcc is the HostDelegate constructor (the next vtable user, 0x6e32c4).
#include <windows.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "recruitDelegate_p.h"

namespace SimGui
{

// 0x530b24 (C30: emits the vtable, the Responder vtable and the 8-byte thunk 0x530e6c)
RecruitDelegate::RecruitDelegate()
{
}

// 0x530b54
RecruitDelegate::~RecruitDelegate()
{
}

// 0x530b88: fills the "pilot may be recruited" table: every pilot of the list, unless the campaign restricts it (the inventory of the mission does not
// list it) or it is already in the squad (GUESS 0.3)
void RecruitDelegate::fillCanRecruit()
{
   SaveGame::Inventory *inv;
   bool noAuto = Console->getBoolVariable("$Gui::NoAutoCreate", false);
   if (!noAuto)
      inv = gSaveGame.campaign->getInventory(gMissionBriefInfo->planet);
   for (Pilot **p = gSaveGame.pilotsA.begin(); p < gSaveGame.pilotsA.end(); p++)
   {
      int id = (*p)->id;
      bool ok = (*p)->flag10;
      if (!noAuto && gSaveGame.campaign->usePlanetInv && !inv->d[id])
         ok = false;
      for (int i = 0; i < 4; i++)
         if (gSaveGame.current[i] && id == gSaveGame.current[i]->id)
         {
            ok = false;
            break;
         }
      canRecruit[id] = ok;
   }
}

// 0x530c4c: fills the pilot list control (tag 0x23349) with the names of the pilots that may be recruited
void RecruitDelegate::fillPilotList()
{
   TextList_rd *list = (TextList_rd *) canvas->getContentControl()->findControlWithTag(0x23349);
   for (Pilot **p = gSaveGame.pilotsA.begin(); p < gSaveGame.pilotsA.end(); p++)
      if (!gFlag_74d85c || canRecruit[(*p)->id])
         list->addEntry((*p)->name);
}

// 0x530cac
bool RecruitDelegate::onAdd()
{
   if (Parent::onAdd())
   {
      canvas = (Canvas *) manager->findObject("simCanvas");
      if (gFlag_74d85c)
         fillCanRecruit();
      return true;
   }
   return false;
}

// 0x530cf8 (slot 29)
void RecruitDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   fillPilotList();
   Control *content = canvas->getContentControl();
   TextList_rd *list = (TextList_rd *) content->findControlWithTag(0x23349);
   Control *none = content->findControlWithTag(0x2334e);
   Control *ok = content->findControlWithTag(0x2334b);
   ok->setUpdate();
   if (list->getNumEntries() == 0)
   {
      list->setVisible(false);
      none->setVisible(true);
      ((ActiveCtrl *) ok)->active = false;
   }
   else
   {
      list->setVisible(true);
      none->setVisible(false);
      list->setSelected(0);
      ((ActiveCtrl *) ok)->active = true;
      TextLabel_rd *label = (TextLabel_rd *) canvas->getContentControl()->findControlWithTag(0x2334d);
      label->setText(list->getSelectedText());
   }
}

// 0x530dc0 (slot 32)
DWORD RecruitDelegate::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
      case 0x2334a:
      {
         TextList_rd *list = (TextList_rd *) canvas->getContentControl()->findControlWithTag(0x23349);
         TextLabel_rd *label = (TextLabel_rd *) canvas->getContentControl()->findControlWithTag(0x2334d);
         label->setText(list->getSelectedText());
         return 0;
      }
      case 0x2334b:
      {
         int slot = Console->getIntVariable("$Gui::SquadMember", 0);
         TextList_rd *list = (TextList_rd *) canvas->getContentControl()->findControlWithTag(0x23349);
         gSaveGame.selectPilotByName(slot, list->getSelectedText());
         return Parent::onMessage(this, 0x186b6);
      }
   }
   return Parent::onMessage(sender, msg);
}

};
