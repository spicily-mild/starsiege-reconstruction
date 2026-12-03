// Reconstruction (retail 1.000), Starsiege-only: part z1 of the host-game screen file (hostDelegate.cpp): buildTeamButtons, 0x532964-0x532ae4
// (wd_host_a 2026-12-03). The button position is a local Point2I that is copied into the button and advanced (retail keeps x and y in two stack slots).
#include <windows.h>
#include "recruitDelegate_p.h"

namespace SimGui
{

// 0x532964: one toggle button per team (bits 1, 2, 4, 8), in the team array (tag 0x22ea9)
void HostDelegate::buildTeamButtons()
{
   if (!Console->getBoolVariable("Gui::NoAutoCreate", false))
   {
      Control *teams = canvas->getContentControl()->findControlWithTag(0x22ea9);
      Point2I p(5, 5);
      int i = 0;
      do
      {
         GuiButton *b = new GuiButton;
         manager->addObject(b);
         teams->addObject(b);
         b->position = p;
         p.y += 0x14;
         b->setStyle(8);
         b->setText(getTeamName(1 << i, manager));
         b->value = 1 << i;
         b->message = 0x22ea9;
         b->extent.x = 0x13b;
         switch (b->value)
         {
            case 4: b->checked = Console->getBoolVariable("$server::AllowTeamRed", true); b->setUpdate(); break;
            case 1: b->checked = Console->getBoolVariable("$server::AllowTeamYellow", true); b->setUpdate(); break;
            case 2: b->checked = Console->getBoolVariable("$server::AllowTeamBlue", true); b->setUpdate(); break;
            case 8: b->checked = Console->getBoolVariable("$server::AllowTeamPurple", true); b->setUpdate(); break;
         }
         i++;
      } while (i < 4);
   }
}

}
