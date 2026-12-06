// Reconstruction (retail 1.000), Starsiege-only: part 1 of chatPlugin_w15.cpp = ChatPlugin::init at retail 0x54e168 (108 B). Read that file for the bounds and evidence.
// Its five literals (say .. flushChannel) end at 0x6e7259, mid-dword: the part's _DATA cannot end on a dword (the next literal "false" belongs to consoleCallback).
#include "chatPlugin_w15_p.h"

// 0x54e168
void ChatPlugin::init()
{
   console->addCommand(0, "say", this);
   console->addCommand(1, "say3D", this);
   console->addCommand(2, "setChannel", this);
   console->addCommand(3, "killChannel", this);
   console->addCommand(4, "flushChannel", this);
}
