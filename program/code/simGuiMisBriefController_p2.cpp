// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiMisBriefController, part 2 of simGuiMisBriefController.cpp: retail 0x4fdc0c-0x4fde77 (cut by tools_misbriefcont/mkparts.py).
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

// 0x4fdd70 (slot 51, the Responder's onMessage)
// 186th round: 81.8% -> SAME-SHAPE. The cast result in a named local per case keeps `sender` out of a register (3 uses of sender as a bare
// candidate won edi); retail keeps it in edx.
DWORD GuiMisBriefController::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
      case 0x22eff:
         shellMusicDuck(false);
         break;
      case 0x1fd5f:
         startBriefing();
         break;
      case 0x1fd6a:
         stopBriefing();
         break;
      case 0x22f03:
         { GuiTextWrap *w = dynamic_cast<GuiTextWrap *>(sender); showObjective(w->value); }
         break;
      case 0x22f0a:
         { GuiButton *b = dynamic_cast<GuiButton *>(sender); selectDropPoint(b->value); }
         break;
      case 0x22f0c:
         { GuiTextWrap *w = dynamic_cast<GuiTextWrap *>(sender); focusDropPoint(w->value); }
         break;
      case 0x186b8:
         Responder::onMessage(sender, msg);
         break;
   }
   return msg;
}

}