// Reconstruction (retail 1.000): part 3 of simGuiFireChainController.cpp (whole-file draft: bounds, evidence, layout): onAdd 0x4fc454 (exact),
// owner of the literal "$Gui::NoAutoCreate" 0x6da687-0x6da69a (starts and ends mid-dword: the mid-dword _DATA device, docs/HARNESS.md; lead 2026-11-30).
// A part has no constructor, so it emits no vtable. Names are GUESSES (guiFireChainController_p.h).
#include "guiFireChainController_p.h"
#include <string.h>

namespace SimGui
{

// 0x4fc454 (slot 13)
bool GuiFireChainController::onAdd()
{
   gap.set(0x5e, 0x2b);
   cellSize.set(0x19, 0x15);
   if (!Parent::onAdd())
      return false;
   const char *s = SimTagDictionary::getString(manager, 0x1fd47);
   if (s)
      strcpy(title, s);
   font = SimResource::loadByTag(manager, 0x24e17, true);
   if (Console->getBoolVariable("$Gui::NoAutoCreate", false))
      return true;
   {
      int tag = 0x22b28;
      Point2I cell(0, 0);
      for (int i = 0; i < 0x12; i++)
      {
         GuiButton *button = new GuiButton;
         manager->addObject(button);
         addObject(button, cell);
         button->setVisible(false);
         button->setStyle(5);
         button->setTag(tag);
         button->message = tag;
         tag++;
         cell.x++;
         if (cell.x == 3)
         {
            cell.x = 0;
            cell.y++;
         }
      }
   }
   return true;
}

} // namespace SimGui
