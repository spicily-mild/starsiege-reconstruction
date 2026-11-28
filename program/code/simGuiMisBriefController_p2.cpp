// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiMisBriefController, part 2 of simGuiMisBriefController.cpp: retail 0x4fdc0c-0x4fdd6f (cut by tools_misbriefcont/mkparts.py).
// Bounds, layout and names: simGuiMisBriefController.cpp, guiMisBriefController_p.h.
#include <string.h>
#include <stdio.h>
#include "guiMisBriefController_p.h"

namespace SimGui
{

// 0x4fdc0c: back to the objectives pane, stop the movie and the sound, focus the first objective row
void GuiMisBriefController::stopBriefing()
{
   shellMusicDuck(false);
   Control *c = findControlWithTag(0x22f00);
   c->setVisible(false);
   c = findControlWithTag(0x22f02);
   c->setVisible(true);
   SmackerCtrl *smk = (SmackerCtrl *) findControlWithTag(0x22eff);
   smk->setVisible(false);
   smk->close();
   Sfx::Manager::Stop(manager, soundHandle);
   soundHandle = 0;
   c = findControlWithTag(0x22f03);
   for (SimGroup::iterator it = c->begin(); it < c->end(); it++)
   {
      GuiTextWrap *row = dynamic_cast<GuiTextWrap *>(*it);
      if (row)
      {
         row->onAction();
         root->makeFirstResponder(row);
         break;
      }
   }
}

// 0x4fdd10: show the picture of the objective (index > 0 primary, < 0 secondary)
void GuiMisBriefController::showObjective(int index)
{
   GuiBitmapCtrl *bmp = (GuiBitmapCtrl *) findControlWithTag(0x22efe);
   bmp->setVisible(false);
   const char *name;
   if (index > 0)
      name = primaryObjectives[index - 1]->bmpName;
   else
      name = secondaryObjectives[-index - 1]->bmpName;
   if (name && *name)
   {
      bmp->setBitmap(name);
      bmp->setVisible(true);
   }
}

}
