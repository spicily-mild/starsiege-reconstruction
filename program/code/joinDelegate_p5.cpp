// Reconstruction (retail 1.000), Starsiege-only, PART 5 of joinDelegate.cpp (retail 0x537aa4-0x537db8: JoinDelegate::addFromDialog and onDialogPop
// (slot 28), both exact; data 0x6e3938-0x6e39a0, dword-aligned at both ends: joindel report 2026-11-22). Bounds, layout and names: joinDelegate.cpp,
// joinDelegate_p.h. The ".sae" that the SimGui headers put in front of its data is the 1999 file's single copy at the file's start (quirk O3b: the
// delinker strips it; this part needs no light header).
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

// 0x537aa4: reads the add / edit dialog's fields into the shown list and the book
void JoinDelegate::addFromDialog(Control *dialog)
{
   char name[256];
   char host[256];
   char port[256];
   char full[256];
   bool isList = false;
   ((TextEdit *) dialog->findControlWithTag(0x22eae))->getText(name);
   ((TextEdit *) dialog->findControlWithTag(0x22eaf))->getText(host);
   ((TextEdit *) dialog->findControlWithTag(0x22eb0))->getText(port);
   GuiServerList *servers = dynamic_cast<GuiServerList *>(canvas->getContentControl()->findControlWithTag(0x230f3));
   GuiPhoneList *phones = dynamic_cast<GuiPhoneList *>(canvas->getContentControl()->findControlWithTag(0x230f5));
   switch (kind)
   {
      case 0:
         sprintf(full, "IP:%s:%s", host, port);
         servers->addAddress(name, full, true);
         isList = true;
         break;
      case 3:
         sprintf(full, "IPX:%s:%s", host, port);
         servers->addAddress(name, full, true);
         isList = true;
         break;
      case 1:
      {
         sprintf(full, "MODEM:%s", host);
         if (editMode == 1)
         {
            const char *old = phones->phones.items[phones->selectedRow].number;
            book.remove(old);
            phones->removeNumber(old);
         }
         phones->addPhone(name, full);
         phones->setNumber(full);
         break;
      }
   }
   book.add(name, full, true, true);
   if (isList)
   {
      Net::CSDelegate *cDel = (Net::CSDelegate *) manager->findObject("cDel");
      for (int i = 0; i < servers->servers.count; i++)
      {
         if (strcmp(servers->servers.items[i]->address, full) == 0)
         {
            cDel->pushPingInfoRequest(servers->servers.items[i]->address, 0);
            servers->servers.items[i]->b5f = true;
            return;
         }
      }
   }
}

// 0x537d04 (slot 28)
Int32 JoinDelegate::onDialogPop(Control *dialogGui, Int32 message)
{
   char password[256];
   switch (dialogGui->getTag())
   {
      case 0x1fbf3:
         if (passwordPending)
         {
            passwordPending = false;
            if (message == 0x1adb1)
            {
               TextEdit *field = (TextEdit *) dialogGui->findControlWithTag(0x222e5);
               password[0] = 0;
               field->getText(password);
               showList(true, 4);
               Console->evaluatef("joinServer($client::ConnectTo, \"%s\", \"Join.gui\");", password);
               return 0;
            }
         }
         break;
      case 0x1adb7:
         if (message == 0x1adb1)
            addFromDialog(dialogGui);
         break;
      case 0x1adc6:
         Console->setBoolVariable("$Gui::DelayedJoin", true);
         break;
   }
   return 0;
}

};
