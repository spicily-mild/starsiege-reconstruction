// Reconstruction (retail 1.000), Starsiege-only: SimGui::LoadingDelegate, retail 0x540af4-0x540c74 (onMessage, onAdd, preRender,
// onNewContentControl). File name GUESS (0.4). Layout and names: loadingDelegate_p.h (GUESSES 0.2-0.3).
// Bounds (evidence): the previous file is introDelegate (ends 0x540a00; helperSet_540a00 0x540a00-0x540af4 is between). 0x540c74 starts
// helperSet_540c74.cpp (swapped). No constructor (inline one of persistent.cpp's create(), which emits the vtable 0x6e1c78): none here. The 48 B
// 0x540d68 after the helper set is VehLabDelegate's constructor (vtable 0x6e5fcc), the first function of the next file. Data 0x6e5ec4-0x6e5f04:
// ".dtb" ".dtf" ".sae" (grdBlock.h, grdFile.h, simAction.h in that order), "cDel" "simCanvas" "Gui::LoadingFromJoin" "$Gui::RecLoading".
#include "grdBlock.h"
#include "grdFile.h"
#include "simAction.h"
#include "loadingDelegate_p.h"

namespace SimGui
{

// 0x540af4 (slot 32): 0x1fbdd = the cancel button: the client delegate "cDel" is told (Net::CSDelegate::simDisconnect, +0x7c) and the canvas gets 0x186ab
DWORD LoadingDelegate::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
      case 0x1fbdd:
      {
         Net::CSDelegate *cDel = (Net::CSDelegate *) manager->findObject("cDel");
         if (cDel)
            cDel->simDisconnect();
         canvas->onMessage(0, 0x186ab);
      }
   }
   return Parent::onMessage(sender, msg);
}

// 0x540b44 (slot 13)
bool LoadingDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   return true;
}

// 0x540b80 (slot 23)
void LoadingDelegate::preRender()
{
   canvas->resetUpdateRegions();
}

// 0x540b8c (slot 29): which of the screen's controls are shown depends on the join / recorder-loading state
void LoadingDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   bool fromJoin = Console->getBoolVariable("Gui::LoadingFromJoin", false);
   Control *content = canvas->getContentControl();
   {
      Control *cancel = content->findControlWithTag(0x1fbdd);
      if (cancel)
         cancel->setVisible(fromJoin);
   }
   Control *ctrl = content->findControlWithTag(0x29845);
   bool normal = !gSaveGame.flag16f0;
   if (normal)
   {
      if (Console->getBoolVariable("$Gui::RecLoading", false))
         normal = false;
   }
   ctrl->setVisible(!normal);
   ctrl = content->findControlWithTag(0x29846);
   ctrl->setVisible(!normal);
   ctrl = content->findControlWithTag(0x2982d);
   ctrl->setVisible(normal);
   ctrl = content->findControlWithTag(0x2982d);
   ctrl->setVisible(normal);
}

};
