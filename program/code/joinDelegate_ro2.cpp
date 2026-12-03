// Reconstruction (retail 1.000), Starsiege-only, PART joinDelegate_ro2 of joinDelegate.cpp: JoinDelegate::onNewContentControl (0x537194, 399 B). See joinDelegate.cpp.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "simBase.h"
#include "simGame.h"
#include "console.h"
#include "tVector.h"
#include "simTagDictionary.h"
#include "simGuiCanvas.h"
#include "simGuiCtrl.h"
#include "streamio.h"
#include "simGuiTextEdit.h"
#include "joinDelegate_p.h"


extern bool gInJoinScreen;               // 0x713dd4 (BSS of another file; GUESS 0.2): set while the join screen is on
extern char versionString[];             // 0x6c3b9c (esCSDelegate.cpp)
extern void startShellMusic();           // 0x55ac00 (as in optionsDelegate.cpp; GUESS name)

namespace SimGui
{

// 0x537194 (slot 29): the screen's content control arrives: puts the scroll containers of the server and phone lists into it
void JoinDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   if (newGui)
   {
      startShellMusic();
      if (newGui->getTag() != 0x1fc83)
         showList(true, 4);
      else
      {
         kind = 4;
         if (!Console->getBoolVariable("$Gui::NoAutoCreate", false))
         {
            Control *parent = canvas->getContentControl()->findControlWithTag(0x1fc88);
            GuiServerScrollList *servers = new GuiServerScrollList;
            servers->position.set(7, 0x32);
            servers->extent.set(0x210, 0x111);
            manager->addObject(servers);
            parent->addObject(servers);
            servers->onWake();
            servers->setVisible(false);
            GuiPhoneScrollList *phones = new GuiPhoneScrollList;
            phones->position.set(7, 0x32);
            phones->extent.set(0x210, 0x111);
            manager->addObject(phones);
            parent->addObject(phones);
            phones->onWake();
            phones->setVisible(false);
         }
         setupConnectionCombo();
         updateButtons();
         canvas->rebuildTabList();
      }
   }
}

};
