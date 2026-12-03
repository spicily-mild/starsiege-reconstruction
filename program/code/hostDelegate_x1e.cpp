// Reconstruction (retail 1.000), Starsiege-only: part x1e of the host-game screen file (hostDelegate.cpp): onMissionChanged, onNewContentControl, onAdd, saveServerPrefs, 0x5339d4-0x533cf8 (wb_recruit 2026-12-03). Bounds, layout and guessed names: hostDelegate.cpp.
#include <windows.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "recruitDelegate_p.h"

namespace SimGui
{

// 0x5339d4: another mission was picked: takes the mission script's default options and items
void HostDelegate::onMissionChanged()
{
   TextList_hd *list = ((ComboBox_hd *) canvas->getContentControl()->findControlWithTag(0x1fc0b))->getArrayCtrl();
   const char *mission = list->getSelectedText();
   if (mission && *mission)
   {
      Console->setBoolVariable("$server::AllowDeathmatch", true);
      Console->setBoolVariable("$server::AllowTeamPlay", true);
      Console->evaluate("function setDefaultMissionOptions() { }", true, 0, 0);
      Console->evaluate("function setDefaultMissionItems() { }", true, 0, 0);
      Console->setVariable("$temp", mission);
      Console->evaluate("exec(strcat($temp, \".cs\"));", true, 0, 0);
      Console->evaluate("setDefaultMissionOptions();", true, 0, 0);
      Console->evaluate("setDefaultMissionItems();", true, 0, 0);
      loadVehicleChecks();
      loadWeaponChecks();
      loadItemChecks();
      loadSettings(false);
      if (!Console->getBoolVariable("$Gui::NoAutoCreate", false))
      {
         Control *teams = canvas->getContentControl()->findControlWithTag(0x22ea9);
         for (Control::iterator i = teams->begin(); i < teams->end(); i++)
         {
            GuiButton *b = dynamic_cast<GuiButton *>(*i);
            if (b)
            {
               switch (b->value)
               {
                  case 4: b->checked = Console->getBoolVariable("$server::AllowTeamRed", true); b->setUpdate(); break;
                  case 1: b->checked = Console->getBoolVariable("$server::AllowTeamYellow", true); b->setUpdate(); break;
                  case 2: b->checked = Console->getBoolVariable("$server::AllowTeamBlue", true); b->setUpdate(); break;
                  case 8: b->checked = Console->getBoolVariable("$server::AllowTeamPurple", true); b->setUpdate(); break;
               }
            }
         }
      }
   }
}

// 0x533bd8 (slot 29): the host screen was made the content control: builds its lists and buttons from the server prefs
void HostDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   if (newGui)
   {
      if (newGui->getTag() == 0x1fc0e)
      {
         loadMissionList();
         resetMissionCycling();
         buildVehicleButtons();
         buildItemButtons();
         buildWeaponButtons();
         buildTeamButtons();
         loadSettings(true);
         fillTransportCombo();
         updateControls();
         loadVehicleChecks();
         loadWeaponChecks();
         loadItemChecks();
         ActiveCtrl *start = (ActiveCtrl *) newGui->findControlWithTag(0x1fbee);
         if (start->active)
            canvas->makeFirstResponder(start);
         focusEdit(0x22e99);
      }
   }
}

// 0x533c80
bool HostDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   Console->setBoolVariable("$Gui::PromptedForRecord", false);
   return true;
}

// 0x533ccc: stores the $server:: prefs while the host screen is up
void HostDelegate::saveServerPrefs()
{
   Control *content = canvas->getContentControl();
   if (content->getTag() == 0x1fc0e)
      Console->evaluate("export(\"$server::*\",\"serverPrefs.cs\");", false, 0, 0);
}


}
