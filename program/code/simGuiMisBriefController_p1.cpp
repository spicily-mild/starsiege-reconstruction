// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiMisBriefController, part 1 of simGuiMisBriefController.cpp: retail 0x4fceb8-0x4fd293 (cut by tools_misbriefcont/mkparts.py).
// Bounds, layout and names: simGuiMisBriefController.cpp, guiMisBriefController_p.h.
#include <string.h>
#include <stdio.h>
#include "simAction.h"          // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" before the first literal (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "guiMisBriefController_p.h"

namespace SimGui
{

// 0x4fceb8 (slot 13)
bool GuiMisBriefController::onAdd()
{
   if (!Parent::onAdd())
      return false;
   return true;
}

// 0x4fced0 (slot 14)
void GuiMisBriefController::onRemove()
{
   if (soundHandle)
   {
      Sfx::Manager::Stop(manager, soundHandle);
      soundHandle = 0;
   }
   Parent::onRemove();
}

// 0x4fcf18 (slot 39)
void GuiMisBriefController::setVisible(bool visible)
{
   if (isVisible() != visible)
   {
      Parent::setVisible(visible);
      if (visible)
         startBriefing();
      else
      {
         ((SmackerCtrl *) findControlWithTag(0x22eff))->close();
         Sfx::Manager::Stop(manager, soundHandle);
         soundHandle = 0;
      }
   }
}

// 0x4fcfa0 (slot 44)
void GuiMisBriefController::onWake()
{
   fillTexts();
   buildLists();
   focusDropPoint(Console->getIntVariable("$Client::DropPoint", 0));
   startBriefing();
}

// 0x4fcfd4: the briefing text, the campaign, the mission, the planet, the location and the date
void GuiMisBriefController::fillTexts()
{
   if (gMissionBriefInfo)
   {
      GuiTextFormat *text = dynamic_cast<GuiTextFormat *>(findControlWithTag(0x22f01));
      if (text)
      {
         text->setFont(0, 0x251e0);
         text->setFont(1, 0x251e2);
         text->formatControlString(gMissionBriefInfo->longDescRichText, text->extent.x, false, true);
         text->extent.y = text->getHeight();
         text->resize(text->position, text->extent);
      }
      SimpleText *st = dynamic_cast<SimpleText *>(findControlWithTag(0x22f04));
      if (st)
         st->setText(gMissionBriefInfo->campaign);
      st = dynamic_cast<SimpleText *>(findControlWithTag(0x22f05));
      if (st)
         st->setText(gMissionBriefInfo->title);
      st = dynamic_cast<SimpleText *>(findControlWithTag(0x22f06));
      if (st)
      {
         if (gMissionBriefInfo->planet)
         {
            bool known = false;
            if (stricmp(gMissionBriefInfo->planet, SimTagDictionary::getString(0x1fe3b)) == 0)
               known = true;
            if (stricmp(gMissionBriefInfo->planet, SimTagDictionary::getString(0x1fe39)) == 0)
               known = true;
            if (stricmp(gMissionBriefInfo->planet, SimTagDictionary::getString(0x1fe40)) == 0)
               known = true;
            if (known)
               st->setText(SimTagDictionary::getString(0x1ff36));
            else
               st->setText(gMissionBriefInfo->planet);
         }
         else
            st->setText("");
      }
      st = dynamic_cast<SimpleText *>(findControlWithTag(0x22f07));
      if (st)
         st->setText(gMissionBriefInfo->location);
      st = dynamic_cast<SimpleText *>(findControlWithTag(0x22f08));
      if (st)
      {
         char date[32];
         makeFileName(gSaveGame.campaign->date, date);
         st->setText(date);
      }
   }
}

}
