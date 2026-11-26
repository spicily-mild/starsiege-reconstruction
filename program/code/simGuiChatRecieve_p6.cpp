// Reconstruction (retail 1.000), Starsiege-only: part 6 of simGuiChatRecieve.cpp, retail 0x4f50ec-0x4f519b: the three chat-dispatcher helpers 0x4f50ec, 0x4f5128 and 0x4f5160 (the start
// of the GuiChatRecieve file; byte-identical to actionCoordinator_p1.cpp's chatSendDelayed/chatSendB/chatSendC at 0x45915c-0x4591d0; own names because those are public).
// No _DATA. Bounds, layout and names: simGuiChatRecieve.cpp, guiChatRecieve_p.h.
#include "guiChatRecieve_p.h"

void chatRecvSendDelayed(SimManager *manager, int sender, int target, const char *text, int x2, float delay)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, x2, 0, delay, 0, 0);
}

void chatRecvSendB(SimManager *manager, int sender, int target, const char *text, int x2)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, 0, x2, 0.0f, 0, 0);
}

void chatRecvSendC(SimManager *manager, int sender, int target, const char *text, int x2, int x3, int x4)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, x2, 0, 0.0f, x3, x4);
}

static inline PlayerManager *findPM(SimManager *m) { return dynamic_cast<PlayerManager *>(m->findObject(0x273)); }   // as in actionCoordinator.cpp
