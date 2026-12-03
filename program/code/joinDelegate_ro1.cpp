// Reconstruction (retail 1.000), Starsiege-only, PART joinDelegate_ro1 of joinDelegate.cpp: JoinDelegate::onDialogPush, setupAddDialog (0x537844-0x537aa4). See joinDelegate.cpp.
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

namespace SimGui
{

// 0x537844 (slot 27)
void JoinDelegate::onDialogPush(Control *oldTopGui, Control *dialogGui, Int32 message)
{
   if (dialogGui->getTag() == 0x1fc57)
   {
      Control *parent = dialogGui->findControlWithTag(0x23100);
      GuiPlayerScrollList *scroll = new GuiPlayerScrollList;
      scroll->position.set(0x14, 0x7e);
      scroll->extent.set(0x1b0, 0x9b);
      manager->addObject(scroll);
      parent->addObject(scroll);
   }
   if (dialogGui->getTag() == 0x1adb7)
      setupAddDialog(dialogGui);
}

// 0x537900: prepares the add / edit dialog (caption, which fields show for the shown list, the fields of the entry when editing)
void JoinDelegate::setupAddDialog(Control *dialog)
{
   SimpleText *caption = (SimpleText *) dialog->findControlWithTag(0x1fc63);
   caption->setText(SimTagDictionary::getString(manager, editMode == 0 ? 0x1fc84 : 0x1fc85));
   Control *ctrl = dialog->findControlWithTag(0x22eb0);
   ctrl->setVisible(kind == 0 || kind == 3);
   SimpleText *label = (SimpleText *) dialog->findControlWithTag(0x22eb2);
   switch (kind)
   {
      case 0: label->setText(SimTagDictionary::getString(manager, 0x1fd5a)); break;
      case 3: label->setText(SimTagDictionary::getString(manager, 0x1fd5c)); break;
      case 1: label->setText(SimTagDictionary::getString(manager, 0x1fd5b)); break;
   }
   label = (SimpleText *) dialog->findControlWithTag(0x22eb3);
   label->setVisible(kind == 0 || kind == 3);
   canvas->rebuildTabList();
   if (editMode)
   {
      GuiPhoneList *phones = dynamic_cast<GuiPhoneList *>(canvas->getContentControl()->findControlWithTag(0x230f5));
      SimpleText *nameField = (SimpleText *) dialog->findControlWithTag(0x22eae);
      SimpleText *addressField = (SimpleText *) dialog->findControlWithTag(0x22eaf);
      nameField->setText(phones->phones.items[phones->selectedRow].name);
      addressField->setText(phones->phones.items[phones->selectedRow].number + 6);
   }
}

};
