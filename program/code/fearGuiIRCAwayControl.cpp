// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiIRCAwayControl (RTTI name), the IRC "away" dialog. Layout and names: ircAway_p.h.
// File name GUESS (0.5). BOUNDS (evidence 2026-11-27): code 0x4bf698-0x4bf958, data 0x6cd608-0x6cd764.
//  * 0x4bf698 is the constructor (calls Control::Control, stores the vtables 0x6cd648 / Responder 0x6cd720); before it lie the
//    GuiEnterTextEdit thunks (vtable 0x6cd4f0.., ending 0x4bf690). After the onMessage 0x4bf828 come the type descriptors 0x4bf8ec (100 B)
//    and the Responder thunk 0x4bf950; 0x4bf958 is the constructor of fearGuiIRCBanControl.cpp (swapped).
//  * Data: the header literal ".sae" (quirk O3b) at 0x6cd608, then YES, NO, OK, CANCEL, $IRCMsg::AwayMsg, Dlg::Error (without the '$' the
//    Ban file writes), the type-descriptor pointer 0x6cd63c and the vtable 0x6cd648.
//  * What it does (the Tribes FGIRCChatDlg IDDLG_IRC_AWAY case does the same through the console): when the user is away the buttons read
//    YES / NO and the edit is hidden (prompt tag 0x1febb); otherwise OK / CANCEL, prompt 0x1fe9f, the edit is shown with the default message
//    0x1ffe9. OK (0x1adb1) while not away stores the edit's text in $IRCMsg::AwayMsg, or shows the error 0x1ffee when it is empty.
#include "ircAway_p.h"

namespace SimGui
{

// 0x4bf698
GuiIRCAwayControl::GuiIRCAwayControl()
{
}

// 0x4bf6b4 (slot 7)
GuiIRCAwayControl::~GuiIRCAwayControl()
{
}

// 0x4bf6e8 (slot 44)
void GuiIRCAwayControl::onWake()
{
   objIRCClient = IRCClient::find(manager);
   IRCClient::Person *person = objIRCClient->getMe();
   TextWrap *prompt;
   TextEdit *edit;

   if (person && (person->flags & IRCClient::PERSON_AWAY))
   {
      ((SimpleText *)findControlWithTag(0x1adb1))->setText("YES");
      ((SimpleText *)findControlWithTag(0x1adb2))->setText("NO");
      prompt = (TextWrap *)findControlWithTag(0x233c8);
      prompt->setText(SimTagDictionary::getString(manager, 0x1febb));
      edit = (TextEdit *)findControlWithTag(0x233c7);
      edit->setVisible(false);
   }
   else
   {
      ((SimpleText *)findControlWithTag(0x1adb1))->setText("OK");
      ((SimpleText *)findControlWithTag(0x1adb2))->setText("CANCEL");
      prompt = (TextWrap *)findControlWithTag(0x233c8);
      prompt->setText(SimTagDictionary::getString(manager, 0x1fe9f));
      edit = (TextEdit *)findControlWithTag(0x233c7);
      edit->setVisible(true);
      edit->setText(SimTagDictionary::getString(0x1ffe9));
   }
}

// 0x4bf828 (Responder::onMessage, thunk 0x4bf950)
DWORD GuiIRCAwayControl::onMessage(SimObject *sender, DWORD msg)
{
   char szBuf[256];

   switch (msg)
   {
      case 0x1adb1:
      {
         IRCClient::Person *person = objIRCClient->getMe();

         if (person && !(person->flags & IRCClient::PERSON_AWAY))
         {
            ((TextEdit *)findControlWithTag(0x233c7))->getText(szBuf);

            if (strlen(szBuf))
            {
               Console->setVariable("$IRCMsg::AwayMsg", szBuf);
            }
            else
            {
               Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1ffee));
               root->onMessage(NULL, 0x1adb4);
               return 0;
            }
         }
         break;
      }
   }

   return Parent::onMessage(sender, msg);
}

};
