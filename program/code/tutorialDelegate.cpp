// Reconstruction (retail 1.000), Starsiege-only: SimGui::TutorialDelegate, retail 0x54abe4-0x54ad2c. Names GUESSES (0.3). Layout: tutorialDelegate2_p.h.
#include "tutorialDelegate2_p.h"

namespace SimGui
{
// 0x54abe4 (slot 32): 0x1fbdc = next step, 0x1fc01 = a numbered button (tag - 0x1fcad)
DWORD TutorialDelegate::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
      case 0x1fbdc:
      {
         int n = step + 1;
         if (n < 6)
            showStep(n);
         else
            showStep(-1);
         return true;
      }
      case 0x1fc01:
      {
         GuiButton *c = dynamic_cast<GuiButton *>(sender);
         int t = c->getTag() - 0x1fcad;
         showStep(t);
         return true;
      }
   }
   return Parent::onMessage(sender, msg);
}

// 0x54ac68
void TutorialDelegate::showStep(int n)
{
   Control *content = canvas->getContentControl();
   SmackerCtrl *smk = dynamic_cast<SmackerCtrl *>(content->findControlWithTag(0x1fc67));
   if (n == -1)
      smk->close();
   else
   {
      if (n >= 6 || n < 0)
         n = 0;
      smk->open(n + 0x5ad3e);
   }
   step = n;
}

// 0x54acd4 (slot 13)
bool TutorialDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   return true;
}

// 0x54ad10 (slot 29)
void TutorialDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   if (newGui)
   {
      stopShellMusic();
      step = 0;
      showStep(0);
   }
}
}
