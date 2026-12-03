// Reconstruction (retail 1.000), Starsiege-only: SimGui::InputConfigDelegate, part x1: onInputEvent 0x54862c-0x54899c (880 B), the
// function right after p1 (inputConfigDelegate_p1.cpp). Layout and names: inputConfigDelegate.cpp, inputConfigDelegate_p.h.
#include "simAction.h"          // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" before the first literal (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "inputConfigDelegate_p.h"

namespace SimGui
{

// 0x54862c (called from processEvent): the next input event while the screen waits for a binding; true = event used (GUESS name 0.3)
bool InputConfigDelegate::onInputEvent(const SimInputEvent *ev)
{
   switch (ev->deviceType)
   {
   case 2:
   case 3:
      if (ev->deviceInst != 0)
         return true;
   }
   switch (ev->objType)
   {
   case 3:
   case 4:
   case 5:
      return true;
   case 0xb:
   case 0xc:
   case 0xd:
   case 0xe:
   case 0xf:
   case 0x10:
   case 0x11:
      if (ev->deviceType == 2)
      {
         if (ev->objType == 0xb)
            mouseTotalX += (int) fabs(ev->fValue);
         else if (ev->objType == 0xc)
            mouseTotalY += (int) fabs(ev->fValue);
         if (mouseTotalX < 150 && mouseTotalY < 150)
            return false;
         mouseTotalX = 0;
         mouseTotalY = 0;
      }
      else
      {
         if (ev->fValue > 0.2f && ev->fValue < 0.8f)
            return true;
         bool found = false;
         for (int i = 0; i < pending.size(); i++)
         {
            if (pending[i].deviceType == ev->deviceType && pending[i].deviceInst == ev->deviceInst &&
                pending[i].objInst == ev->objInst && pending[i].objType == ev->objType)
            {
               if (pending[i].fValue < 0.2f && ev->fValue > 0.8f)
                  found = true;
               else if (pending[i].fValue > 0.8f && ev->fValue < 0.2f)
                  found = true;
               else
                  return true;
               break;
            }
         }
         if (!found)
         {
            pending.push_back(*ev);
            return true;
         }
      }
      break;
   case 10:
      if (ev->action == 2)
         return true;
      switch (ev->objInst)
      {
      case 1:
      case 0x1d:
      case 0x29:
      case 0x2a:
      case 0x36:
      case 0x38:
      case 0x9d:
      case 0xb8:
         return true;
      }
      break;
   }
   node.event = *ev;
   node.event.fValue = 0;
   activatePage(page);
   InputConfig::ActionDefault *action = InputConfig::Plugin::findAction(node.action.action);
   bool hasAxial = action ? action->axials.size() != 0 : false;
   if (isAxialEvent(&node.event) && !hasAxial)
   {
      Console->setVariable("$Dlg::Error", SimTagDictionary::getString(0x1fed0));
      canvas->onMessage(0, 0x1adb4);
      return true;
   }
   switch (ev->objType)
   {
   case 6:
   case 7:
   case 8:
   case 9:
   {
      showPage(hasAxial ? 2 : 3);
      break;
   }
   default:
      showPage(3);
   }
   return true;
}

};

