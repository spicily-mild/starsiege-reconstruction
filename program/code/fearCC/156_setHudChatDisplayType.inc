// order 156 setHudChatDisplayType (id 163), retail 0x4bb1f2, 259 B: the client manager's object 0x27a is the HudMtrChatRecieve (tpid 0x45af64); setChatSize(int) 0x5251dc (simGuiHud2.h)
if (clientManager)
{
   if (argc == 2)
   {
      SimGui::HudMtrChatRecieve *chat = dynamic_cast<SimGui::HudMtrChatRecieve *>(clientManager->findObject(0x27a));
      if (chat)
      {
         if (chat->setChatSize(atoi(argv[1])))
            return "true";
         globalConsole->printf("setHudChatDisplayType: cannot set display type %d", atoi(argv[1]));
      }
      else
         globalConsole->printf("setHudChatDisplayType: cannot locate chat window");
   }
   else
      globalConsole->printf("setHudChatDisplayType(<Type ID>);");
}
return "false";
