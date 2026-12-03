// Reconstruction (retail 1.000), PART x3 of joinDelegate.cpp (updateButtons 454 507). See joinDelegate.cpp.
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

// ---- AddressBook ------------------------------------------------------------------------------------------------------------


extern bool gInJoinScreen;               // 0x713dd4 (BSS of another file; GUESS 0.2): set while the join screen is on
extern char versionString[];             // 0x6c3b9c (esCSDelegate.cpp)
extern void startShellMusic();           // 0x55ac00 (as in optionsDelegate.cpp; GUESS name)

namespace SimGui
{

// 0x536514: enables / shows the buttons that belong to the shown list and the selection
void JoinDelegate::updateButtons()
{
   Control *content = canvas->getContentControl();
   if (content->getTag() != 0x1fc83)
      return;
   GuiServerList *servers = dynamic_cast<GuiServerList *>(content->findControlWithTag(0x230f3));
   GuiPhoneList *phones = dynamic_cast<GuiPhoneList *>(content->findControlWithTag(0x230f5));
   bool enable;
   bool canEdit = false;
   if (!Console->getBoolVariable("$Gui::NoAutoCreate", false))
   {
      switch (kind)
      {
         case 0:
         case 3:
            enable = servers->selectedRow >= 0;
            canEdit = servers->numRows > 0;
            break;
         case 1:
            enable = phones->selectedRow >= 0;
            canEdit = phones->numRows > 0;
            break;
         case 2:
            enable = true;
            break;
      }
   }
   ActiveCtrl *ctrl = (ActiveCtrl *) content->findControlWithTag(0x230f6);
   ctrl->active = enable;
   ctrl->setUpdate();
   ctrl = (ActiveCtrl *) content->findControlWithTag(0x230f7);
   ctrl->setVisible(kind != 2);
   ctrl = (ActiveCtrl *) content->findControlWithTag(0x230f9);
   ctrl->setVisible(kind == 1);
   ctrl->active = enable;
   ctrl->setUpdate();
   ctrl = (ActiveCtrl *) content->findControlWithTag(0x230f8);
   ctrl->setVisible(kind != 2);
   ctrl->active = enable;
   ctrl->setUpdate();
   bool listKind = kind == 3 || kind == 0;
   ctrl = (ActiveCtrl *) content->findControlWithTag(0x230fa);
   ctrl->setVisible(listKind);
   ctrl->active = enable;
   ctrl->setUpdate();
   ctrl = (ActiveCtrl *) content->findControlWithTag(0x230fc);
   ctrl->setVisible(listKind);
   ctrl->active = canEdit;
   ctrl->setUpdate();
   ctrl = (ActiveCtrl *) content->findControlWithTag(0x230fd);
   ctrl->setVisible(listKind);
   ctrl->setUpdate();
}

}
