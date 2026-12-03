// Reconstruction (retail 1.000), Starsiege-only: part x1b of the host-game screen file (hostDelegate.cpp): saveServerSettings, saveTeamAllowance, saveTransport, 0x531110-0x531650 (wb_recruit 2026-12-03). Bounds, layout and guessed names: hostDelegate.cpp.
#include <windows.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "recruitDelegate_p.h"

namespace SimGui
{


// the check box view of the retail check controls (+0x2f0 the state; as CheckCtrl_g of optionsDelegate_p.h)
struct CheckCtrl_hd
{
   char pad[0x2f0];
   bool value;
};

// 0x531110: the $server:: variables from the controls of the host screen
void HostDelegate::saveServerSettings()
{
   char buf[256];
   Control *content = canvas->getContentControl();
   Console->evaluate("deleteVariables(\"$server::*\");", true, 0, 0);
   const char *mission = ((ComboBox_hd *) content->findControlWithTag(0x1fc0b))->getArrayCtrl()->getSelectedText();
   Console->setVariable("$server::Mission", mission ? mission : "");
   const char *type = ((ComboBox_hd *) content->findControlWithTag(0x1fc33))->getArrayCtrl()->getSelectedText();
   bool teamPlay = type && !strcmp(type, SimTagDictionary::getString(manager, 0x1fc35));
   Console->setBoolVariable("$server::TeamPlay", teamPlay);
   ((TextEdit *) content->findControlWithTag(0x1fbe7))->getText(buf);
   Console->setVariable("$server::HostName", buf);
   ((TextEdit *) content->findControlWithTag(0x1fc37))->getText(buf);
   Console->setIntVariable("$server::UDPPortNumber", atoi(buf));
   ((TextEdit *) content->findControlWithTag(0x1fd59))->getText(buf);
   Console->setIntVariable("$server::IPXPortNumber", atoi(buf));
   ((TextEdit *) content->findControlWithTag(0x1fbe8))->getText(buf);
   Console->setIntVariable("$server::MaxPlayers", atoi(buf));
   ((TextEdit *) content->findControlWithTag(0x1fc31))->getText(buf);
   Console->setVariable("$server::FragLimit", buf);
   ((TextEdit *) content->findControlWithTag(0x1fc32))->getText(buf);
   Console->setVariable("$server::TimeLimit", buf);
   ((TextEdit *) content->findControlWithTag(0x1fd4d))->getText(buf);
   Console->setVariable("$server::SpawnLimit", buf);
   ((TextEdit *) content->findControlWithTag(0x1fbf3))->getText(buf);
   Console->setVariable("$server::Password", buf);
   Console->setBoolVariable("$server::DropInProgress", ((CheckCtrl_hd *) content->findControlWithTag(0x1fcce))->value);
   Console->setBoolVariable("$server::AllowMixedTech", ((CheckCtrl_hd *) content->findControlWithTag(0x1fee6))->value);
   Console->setBoolVariable("$server::FactoryVehOnly", ((CheckCtrl_hd *) content->findControlWithTag(0x1ff21))->value);
   ((TextEdit *) content->findControlWithTag(0x1fcd1))->getText(buf);
   Console->setVariable("$server::TechLevelLimit", buf);
   ((TextEdit *) content->findControlWithTag(0x1fcd0))->getText(buf);
   Console->setVariable("$server::CombatValueLimit", buf);
   ((TextEdit *) content->findControlWithTag(0x1fcd2))->getText(buf);
   Console->setVariable("$server::MassLimit", buf);
   ((TextEdit *) content->findControlWithTag(0x223b4))->getText(buf);
   Console->setVariable("$server::TeamCombatValueLimit", buf);
   ((TextEdit *) content->findControlWithTag(0x223b5))->getText(buf);
   Console->setVariable("$server::TeamMassLimit", buf);
   saveTransport();
   saveTeamAllowance();
}

// 0x531438: the team buttons' states into $server::AllowTeam*
void HostDelegate::saveTeamAllowance()
{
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
               case 4: Console->setBoolVariable("$server::AllowTeamRed", b->active && b->checked); break;
               case 1: Console->setBoolVariable("$server::AllowTeamYellow", b->active && b->checked); break;
               case 2: Console->setBoolVariable("$server::AllowTeamBlue", b->active && b->checked); break;
               case 8: Console->setBoolVariable("$server::AllowTeamPurple", b->active && b->checked); break;
            }
         }
      }
   }
}

// 0x531590: the transport combo into $server::UDPActivate / IPXActivate
void HostDelegate::saveTransport()
{
   const char *sel = ((ComboBox_hd *) canvas->getContentControl()->findControlWithTag(0x22ea8))->getArrayCtrl()->getSelectedText();
   Console->setBoolVariable("$server::UDPActivate", false);
   Console->setBoolVariable("$server::IPXActivate", false);
   if (!stricmp(sel, SimTagDictionary::getString(0x1fc64)))
      Console->setBoolVariable("$server::UDPActivate", true);
   else if (!stricmp(sel, SimTagDictionary::getString(0x1fc68)))
      Console->setBoolVariable("$server::IPXActivate", true);
   else
   {
      Console->setBoolVariable("$server::UDPActivate", true);
      Console->setBoolVariable("$server::IPXActivate", true);
   }
}


}
