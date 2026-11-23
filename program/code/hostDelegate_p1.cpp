// Reconstruction (retail 1.000), Starsiege-only, PART 1 of the host-game screen's file (hostDelegate.cpp; retail 0x534df8-0x535314: showError, onDialogPop and the three check-state loaders; 1308 B; literals 0x6e317c-0x6e32b5). Bounds, layout and names:
// hostDelegate.cpp and recruitDelegate_p.h; this part uses the light header hostDelegate_t.h (no ".sae" literals in front of its data).
#include "hostDelegate_t.h"

namespace SimGui
{

// 0x534df8: sets $Dlg::Error to the text of error `code` and asks the canvas to push the error dialog
void HostDelegate::showError(int code)
{
   switch (code)
   {
      case 1:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fd53));
         break;
      case 3:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fd58));
         break;
      case 2:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fc61));
         break;
      case 4:
      {
         char text[0x400];
         sprintf(text, SimTagDictionary::getString(0x1fc5c), Console->getIntVariable("$server::NoneDedicatedPlayerLimit", 0x10));
         Console->setVariable("Dlg::Error", text);
         break;
      }
      case 5:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fc5d));
         break;
      case 6:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fc5e));
         break;
      case 0x13:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1ff4c));
         break;
      case 7:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fcdf));
         break;
      case 8:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fce0));
         break;
      case 9:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fce1));
         break;
      case 10:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fd3d));
         break;
      case 0xb:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fd3e));
         break;
      case 0xc:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fd71));
         break;
      case 0xd:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fd92));
         break;
      case 0xe:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fde6));
         break;
      case 0xf:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1ff27));
         break;
      case 0x10:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1ff28));
         break;
      case 0x11:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1ff29));
         break;
      case 0x12:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1ff2a));
         break;
      case 0x15:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1ff51));
         break;
      case 0x14:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1ff50));
         break;
   }
   canvas->onMessage(NULL, 0x1adb4);
}

// 0x535138 (slot 28)
Int32 HostDelegate::onDialogPop(Control *dialogGui, Int32 message)
{
   switch (dialogGui->getTag())
   {
      case 0x1adc6:
         if (!Console->getBoolVariable("$Gui::PromptedForRecord", false))
         {
            Console->setBoolVariable("$Gui::PromptedForRecord", true);
            startServer();
         }
         break;
   }
   return 0;
}

// 0x53517c: the vehicle buttons take their state from the definitions
void HostDelegate::loadVehicleChecks()
{
   Control *array = canvas->getContentControl()->findControlWithTag(0x22ea6);
   for (Control::iterator i = array->begin(); i < array->end(); i++)
   {
      GuiButton *b = dynamic_cast<GuiButton *>(*i);
      if (b)
      {
         bool a = findVehicleDefinition(b->value)->allowed;
         b->checked = a;
         b->setUpdate();
         b->setUpdate();
      }
   }
}

// 0x535204
void HostDelegate::loadWeaponChecks()
{
   Control *array = canvas->getContentControl()->findControlWithTag(0x22ea7);
   for (Control::iterator i = array->begin(); i < array->end(); i++)
   {
      GuiButton *b = dynamic_cast<GuiButton *>(*i);
      if (b)
      {
         bool a = findWeaponData(b->value)->allowed;
         b->checked = a;
         b->setUpdate();
         b->setUpdate();
      }
   }
}

// 0x53528c
void HostDelegate::loadItemChecks()
{
   Control *array = canvas->getContentControl()->findControlWithTag(0x22bdb);
   for (Control::iterator i = array->begin(); i < array->end(); i++)
   {
      GuiButton *b = dynamic_cast<GuiButton *>(*i);
      if (b)
      {
         bool a = findComponent(b->value)->allowed;
         b->checked = a;
         b->setUpdate();
         b->setUpdate();
      }
   }
}

};
