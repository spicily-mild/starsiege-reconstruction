// Reconstruction (retail 1.000), Starsiege-only, PART 4 of dlgIRCChat.cpp (retail 0x52bdb4-0x52bebc: onDialogPush; literals 0x6e0049-0x6e0076, starts and ends MID-DWORD: borrow_data_edges). The whole file's notes: dlgIRCChat.cpp; layout: recon/include/dlgIRCChat_p.h.
#include <windows.h>
#include "simAction.h"
#include "dlgIRCChat_p.h"

namespace SimGui
{
// 0x52bdb4 (slot 27): an IRC dialog goes up; the invited dialog shows who invited you to which room
void IRCDelegate::onDialogPush(Control *oldTopGui, Control *dialogGui, Int32 message)
{
   if (dialogDepth == 0)
   {
      setActive(false);
      btn98->active = false;
      btnOptions->active = false;
   }
   dialogDepth++;
   switch (dialogGui->getTag())
   {
   case 0x1add1:
      {
         const char *fmt = SimTagDictionary::getString(manager, 0x1fff1);
         const char *person = Console->getVariable("$IRCMsg::InvitePerson");
         const char *channel = Console->getVariable("$IRCMsg::InviteChannel");
         if (fmt && *fmt && person && *person && channel && *channel)
         {
            char *text = new char[strlen(fmt) + strlen(person) + strlen(channel) - 3];
            if (text)
            {
               sprintf(text, fmt, person, channel);
               ((TextWrap *) dialogGui->findControlWithTag(0x233e9))->setText(text);
               delete [] text;
            }
         }
      }
   }
}

};
