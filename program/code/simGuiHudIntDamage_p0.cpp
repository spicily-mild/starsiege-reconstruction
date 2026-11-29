// Reconstruction (retail 1.000), Starsiege-only: head of the Chat + SelectPopUp file (bounds: simGuiHudIntDamage.cpp, retail 0x524514-0x525ab0),
// retail 0x524514-0x5245c4: the three chat-dispatcher helpers that open it. Byte-identical to simGuiChatRecieve_p7.cpp's chatCtrlSend* (0x4f58cc..,
// BSim similarity 1.000, file_twins.py 2026-11-28) and actionCoordinator_p1.cpp's chatSend* (0x45915c..): the same header helpers emitted in each
// file, so each copy gets its own name here (GUESS names, 0.1; the 1999 name of the set is unknown). The small helpers 0x5245c4-0x5246b8 that follow
// (getElapsed/reset callers and member getters) are not written. No _DATA.
#include "guiChatRecieve_p.h"

void hudChatSendDelayed(SimManager *manager, int sender, int target, const char *text, int x2, float delay)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, x2, 0, delay, 0, 0);
}

void hudChatSendB(SimManager *manager, int sender, int target, const char *text, int x2)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, 0, x2, 0.0f, 0, 0);
}

void hudChatSendC(SimManager *manager, int sender, int target, const char *text, int x2, int x3, int x4)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, x2, 0, 0.0f, x3, x4);
}
