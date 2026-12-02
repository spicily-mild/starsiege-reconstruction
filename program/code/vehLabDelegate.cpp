// Reconstruction (retail 1.000), Starsiege-only: SimGui::VehLabDelegate, retail 0x540d68-0x54106c (constructor .. onDialogPop, and the
// Responder thunk 0x541064 that the constructor part emits). File name GUESS (0.4). Layout and names: vehLabDelegate_p.h (GUESSES 0.2-0.3).
// Bounds (evidence): helperSet_540c74 (0x540c74-0x540d68, swapped) ends the previous file (LoadingDelegate); 0x540d68 is a constructor (stores
// the vtable 0x6e5fcc and Responder table 0x6e6058, the first vtable user) and so begins this file; the helper set 0x54106c-0x541160 (swapped)
// follows the thunk. The data starts with the header literals ".sae" ".dtb" ".dtf" (0x6e5f08, simAction.h, grdBlock.h, grdFile.h) and ends with
// the vtable and Responder table.
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "vehLabDelegate_p.h"

namespace SimGui
{

// 0x540d68 (C30: emits the vtable and the Responder thunk)
VehLabDelegate::VehLabDelegate()
{
}

// 0x540d98 (slot 32): 0x1fe2a = leave the lab; unsaved changes ask first ($Dlg::Confirm / $Gui::ConfirmExit)
DWORD VehLabDelegate::onMessage(SimObject *sender, DWORD msg)
{
   if (msg == 0x1fe2a)
   {
      GuiVehCustController *veh = (GuiVehCustController *) canvas->getContentControl()->findControlWithTag(0x2259c);
      bool ok = veh->vehicle ? veh->nameChanged : true;
      if (!ok)
      {
         Console->setVariable("$Dlg::Confirm", SimTagDictionary::getString(0x1ff08));
         Console->setBoolVariable("$Gui::ConfirmExit", true);
         canvas->onMessage(0, 0x1adb9);
         return msg;
      }
      leave();
      return msg;
   }
   return Parent::onMessage(sender, msg);
}

// 0x540e2c: remember the vehicle as $client::Vehicle, save the prefs, close the screen
void VehLabDelegate::leave()
{
   GuiVehCustController *veh = (GuiVehCustController *) canvas->getContentControl()->findControlWithTag(0x2259c);
   if (veh->vehicle ? veh->vehicle->getDisplayName() : 0)
      Console->setVariable("$client::Vehicle", veh->vehicle ? veh->vehicle->getDisplayName() : 0);
   Console->evaluate("export(\"$client::*\",\"playerPrefs.cs\");", false, 0, 0);
   Parent::onMessage(this, 0x186ad);
}

// 0x540eb4 (slot 13)
bool VehLabDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   return true;
}

// 0x540ef0 (slot 29)
void VehLabDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   Control *content = canvas->getContentControl();
   GuiVehCustController *veh = (GuiVehCustController *) content->findControlWithTag(0x2259c);
   Console->evaluate("loadPlayerPref();", true, 0, 0);
   const char *name = Console->getVariable("$client::Vehicle");
   if (name && *name)
      veh->setVehicle(name);
   if (!veh->vehicle)
      veh->rebuildAndSelect();
}

// 0x540f50 (slot 28): answers of the two confirm dialogs (delete a custom vehicle / leave with unsaved changes)
Int32 VehLabDelegate::onDialogPop(Control *dialogGui, Int32 message)
{
   switch (dialogGui->getTag())
   {
      case 0x1adb9:
      {
      TextWrap *text = dynamic_cast<TextWrap *>(dialogGui->findControlWithTag(0x223c3));
      if (text)
      {
         if (strcmp(text->getText(), SimTagDictionary::getString(0x1fed1)) == 0 && message == 0x1adb1)
         {
            GuiVehCustController *veh = (GuiVehCustController *) canvas->getContentControl()->findControlWithTag(0x2259c);
            if (veh)
               veh->deleteCustomVehicle();
         }
      }
      if (text && strcmp(text->getText(), SimTagDictionary::getString(0x1ff08)) == 0)
      {
         if (message == 0x1adb1)
         {
            if (Console->getBoolVariable("$Gui::ConfirmExit", false))
               leave();
         }
         Console->setBoolVariable("$Gui::ConfirmExit", false);
      }
      break;
      }
   }
   return 0;
}

};
