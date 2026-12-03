// Reconstruction (retail 1.000), Starsiege-only: part zd of the host-game screen file (hostDelegate.cpp): onMessage, 0x5334cc-0x5339d4 (wd_host_b 2026-12-03). Bounds, layout and guessed names: hostDelegate.cpp.
#include <windows.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "recruitDelegate_p.h"

namespace SimGui
{
DWORD HostDelegate::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
      case 0x1fc33:
      {
         Control *teams = canvas->getContentControl()->findControlWithTag(0x22ea9);
         for (Control::iterator i = teams->begin(); i < teams->end(); i++)
         {
            GuiButton *b = dynamic_cast<GuiButton *>(*i);
            if (b)
            {
               b->checked = true;
               b->setUpdate();
               b->setUpdate();
            }
         }
         updateControls();
         break;
      }
      case 0x22ea8:
         updateControls();
         break;
      case 0x22ea6:
      {
         GuiButton *b = dynamic_cast<GuiButton *>(sender);
         findVehicleDefinition(b->value)->allowed = b->checked;
         break;
      }
      case 0x22ea7:
      {
         GuiButton *b = dynamic_cast<GuiButton *>(sender);
         findWeaponData(b->value)->allowed = b->checked;
         break;
      }
      case 0x22bdb:
      {
         GuiButton *b = dynamic_cast<GuiButton *>(sender);
         findComponent(b->value)->allowed = b->checked;
         break;
      }
      case 0x1fd4e:
         setVehicleFilter(2);
         break;
      case 0x1fd4f:
         setVehicleFilter(1);
         break;
      case 0x22ea0:
         setVehicleFilter(0);
         break;
      case 0x22e9f:
         setVehicleFilter(4);
         break;
      case 0x22e9e:
         setVehicleFilter(3);
         break;
      case 0x22bd3:
         setWeaponFilter(0);
         break;
      case 0x22ea2:
         setWeaponFilter(2);
         break;
      case 0x22ea1:
         setWeaponFilter(3);
         break;
      case 0x22bd5:
         setWeaponFilter(4);
         break;
      case 0x22bd4:
         setWeaponFilter(1);
         break;
      case 0x1fd33:
         setWeaponFilter(5);
         break;
      case 0x1fd34:
         setWeaponFilter(6);
         break;
      case 0x1fd35:
         setWeaponFilter(7);
         break;
      case 0x22bda:
         setItemFilter(0);
         break;
      case 0x22bd7:
         setItemFilter(2);
         break;
      case 0x22bd6:
         setItemFilter(3);
         break;
      case 0x22bd9:
         setItemFilter(4);
         break;
      case 0x22bd8:
         setItemFilter(1);
         break;
      case 0x22e9b:
         showPage(0x22ea5);
         break;
      case 0x22e99:
         showPage(0x22ea3);
         break;
      case 0x22e9a:
         showPage(0x22ea4);
         break;
      case 0x22e9c:
         showPage(0x22eaa);
         break;
      case 0x22e9d:
         showPage(0x22eab);
         break;
      case 0x1fbee:
         if (validate())
         {
            if (!Console->getBoolVariable("$IRC::OnInSim", false))
            {
               SimObject *mgr = manager;   // dead local: with it retail's ebp copy of the manager (0x533923) is reproduced
               ((IRCClient *) manager->findObject(0x2e))->disconnect();
            }
            saveServerSettings();
            saveServerPrefs();
            if (Console->getBoolVariable("$Pref::PromptToRecord", false))
               Console->evaluate("GuiPushDialog(simCanvas, \"MPRecord.dlg\");", false, 0, 0);
            else
               startServer();
         }
         break;
      case 0x186ad:
         Console->setIntVariable("$Gui::MainMenuTab", 0x22ab2);
         saveServerSettings();
         saveServerPrefs();
         break;
      case 0x1fc0b:
         saveServerSettings();
         saveServerPrefs();
         onMissionChanged();
         updatePreview();
      default:
         updateControls();
         break;
   }
   return Parent::onMessage(sender, msg);
}
}
