// Reconstruction (retail 1.000), Starsiege-only: SimGui::IntroDelegate, retail 0x540824-0x540a00 (onMessage .. onNewContentControl). File
// name GUESS (0.4, after the sibling delegate files). Layout and names: introDelegate_p.h (all GUESSES 0.2-0.3).
// Bounds (evidence): the previous file is spMainDelegate (ends with its Responder thunk 0x54081c, 8 B, at 0x540824); 0x540a00 starts
// helperSet_540a00.cpp (a 244 B header helper set, swapped). The class constructor is the inline one of persistent.cpp's create() (0x52f364),
// which also emits the vtable 0x6e1b98 and the Responder thunks: no constructor and no vtable here. Data: ".sae" 0x6e5ea0 (C38 header
// literal), "$Gui::NoAutoCreate" 0x6e5ea5, "simCanvas" 0x6e5eb8, ends at 0x6e5ec2 (dword end 0x6e5ec4).
#include "simAction.h"          // literal ".sae" only (retail 0x6e5ea0): this file includes simAction.h but not grdBlock.h / grdFile.h (the preflight fails with all three)
#include "introDelegate_p.h"

extern void stopShellMusic();           // 0x55ac80

namespace SimGui
{

// 0x540824 (slot 32): 0x1fbdc = skip button, 0x1fdda = movie-done tag (both end the intro / start the movie)
DWORD IntroDelegate::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
      case 0x1fbdc:
         skipIntro();
         return 1;
      case 0x1fdda:
         playMovie();
         return 1;
   }
   return Parent::onMessage(sender, msg);
}

// 0x54085c
void IntroDelegate::skipIntro()
{
   canvas->onMessage(0, 0x186ad);
}

// 0x540874: unless $Gui::NoAutoCreate, open the intro movie in the SmackerCtrl (tag 0x1fc67) and have it report 0x1fbdc when done
void IntroDelegate::playMovie()
{
   if (!Console->getBoolVariable("$Gui::NoAutoCreate", false))
   {
      Control *content = canvas->getContentControl();
      SmackerCtrl *smk = dynamic_cast<SmackerCtrl *>(content->findControlWithTag(0x1fc67));
      smk->movieDoneTag = 0x1fbdc;
      smk->open(0x5ad34);
   }
}

// 0x5408dc (slot 33): space skips
void IntroDelegate::onKeyDown(const Event &event)
{
   if (event.ascii == ' ')
      skipIntro();
   Parent::onKeyDown(event);
}

// 0x5408fc (slot 23)
void IntroDelegate::preRender()
{
   if (tabPending)
   {
      canvas->resetMouse();
      canvas->tabNext();
      tabPending = false;
   }
}

// 0x54091c (slot 13)
bool IntroDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   return true;
}

// 0x540958 (slot 29)
void IntroDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   stopShellMusic();
   if (newGui)
   {
      newGui->setMouseCursorTag(0x224df);
      ActiveCtrl *active = dynamic_cast<ActiveCtrl *>(newGui);
      if (active)
         active->setSelectedCursorTag(0x224df);
      for (Control::iterator it = newGui->begin(); it < newGui->end(); it++)
      {
         Control *ctrl = (Control *) *it;
         ctrl->setMouseCursorTag(0x224df);
         ActiveCtrl *child = dynamic_cast<ActiveCtrl *>(ctrl);
         if (child)
            child->setSelectedCursorTag(0x224df);
      }
      tabPending = true;
   }
}

};
