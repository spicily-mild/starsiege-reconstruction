// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiIRCConnectControl (guess name 0.4), the IRC connect dialog's control.
// Bounds (evidence): 0x4c17ec is the constructor (calls Control::Control; the first vtable user of the range): the file start; the
// ChannelProperties thunk 0x4c17e4 before it (an 8-byte Responder thunk "this - 0x6c") ends the previous file. The file ends with
// the Responder thunk 0x4c1d34 after the type-descriptor block 0x4c1ccc; 0x4c1d3c is the constructor of the next class
// (GuiIRCHelpCtrl, see fearGuiIRCHelp.cpp). The class's getClass (slot 5, 0x4c5bb4) and its TaggedClass static are in another file's
// tail, so no IMPLEMENT_PERSISTENT here. Data: the file's literals begin at 0x6cdced ($IRC::NickName) and end before the vtable 0x6cde4c.
#include "ircConnect_p.h"

namespace SimGui
{

// 0x4c17ec
GuiIRCConnectControl::GuiIRCConnectControl()
{
}

// 0x4c1808 (slot 7)
GuiIRCConnectControl::~GuiIRCConnectControl()
{
}

// 0x4c183c (slot 44). Fills the dialog from the $IRC:: variables; the server list is the default server plus $IRC::Server1..9.
void GuiIRCConnectControl::onWake()
{
   char buf[512];
   TextEdit *edit = (TextEdit *)findControlWithTag(0x233d7);
   edit->setText(Console->getVariable("$IRC::NickName"));
   edit = (TextEdit *)findControlWithTag(0x233d8);
   edit->setText(Console->getVariable("$IRC::RealName"));
   CheckBox_g *chk = (CheckBox_g *)findControlWithTag(0x233d9);
   chk->set = Console->getBoolVariable("$IRC::AutoReconnect", false);
   ((Control *)chk)->setUpdate();
   chk = (CheckBox_g *)findControlWithTag(0x233db);
   chk->set = Console->getBoolVariable("$IRC::ShowJoinLeave", false);
   ((Control *)chk)->setUpdate();

   SimGui::GuiComboBox *combo = (SimGui::GuiComboBox *)findControlWithTag(0x233d5);
   sprintf(buf, "%s:%s", SimTagDictionary::getString(manager, 0x20017), SimTagDictionary::getString(manager, 0x20018));
   combo->getArrayCtrl()->addEntry(buf);
   for (int i = 1; i < 10; i++)
   {
      const char *server, *port;
      sprintf(buf, "$IRC::Server%d", i);
      server = Console->getVariable(buf);
      sprintf(buf, "$IRC::Port%d", i);
      port = Console->getVariable(buf);
      if (server && *server)
      {
         sprintf(buf, "%s:%s", server, (port && atoi(port)) ? port : "6667");
         combo->getArrayCtrl()->addEntry(buf);
      }
   }
   if (!strlen(Console->getVariable("$IRC::Server")))
      Console->setVariable("$IRC::Server", SimTagDictionary::getString(manager, 0x20017));
   if (!Console->getIntVariable("$IRC::ServerPort", 0))
      Console->setIntVariable("$IRC::ServerPort", atoi(SimTagDictionary::getString(manager, 0x20018)));
   sprintf(buf, "%s:%d", Console->getVariable("$IRC::Server"), Console->getIntVariable("$IRC::ServerPort", 0));
   combo->getArrayCtrl()->setSelected(combo->getArrayCtrl()->findEntry(buf));
   if (combo->getArrayCtrl()->getSelectedIndex() != -1)
      combo->setText(buf);
}

// 0x4c1ad4 (Responder::onMessage; message 0x1adb1 = the dialog's OK button, 0x1adb4 = the error pop-up message)
DWORD GuiIRCConnectControl::onMessage(SimObject *sender, DWORD msg)
{
   char buf[512];
   switch (msg)
   {
   case 0x1adb1:
   {
      TextEdit *edit = (TextEdit *)findControlWithTag(0x233d7);
      edit->getText(buf);
      if (!strlen(buf))
      {
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1ffeb));
         root->onMessage(NULL, 0x1adb4);
         return 0;
      }
      Console->setVariable("$IRC::NickName", buf);
      edit = (TextEdit *)findControlWithTag(0x233d8);
      edit->getText(buf);
      if (!strlen(buf))
      {
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1ffeb));
         root->onMessage(NULL, 0x1adb4);
         return 0;
      }
      Console->setVariable("$IRC::RealName", buf);
      Console->setBoolVariable("$IRC::AutoReconnect", ((CheckBox_g *)findControlWithTag(0x233d9))->set);
      Console->setBoolVariable("$IRC::ShowJoinLeave", ((CheckBox_g *)findControlWithTag(0x233db))->set);
      char *text = (char *)findControlWithTag(0x233d5) + 0x1d8;
      strcpy(buf, text);
      char *port = strchr(buf, ':');
      if (port)
         *port++ = 0;
      Console->setVariable("$IRCMsg::NewServer", buf);
      Console->setIntVariable("$IRCMsg::NewPort", atoi(port) ? atoi(port) : 6667);
      break;
   }
   }
   return Parent::onMessage(sender, msg);
}

};
