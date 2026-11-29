// Reconstruction (retail 1.000), Starsiege-only: the chat-dispatcher helpers that open a file of the class run ChatPlugin,
// retail 0x54dfc4-0x54e074. Written by scripts/chat_trio.py (2026-11-28): the same header helpers as simGuiChatRecieve_p7.cpp and
// actionCoordinator_p1.cpp, emitted in each file; own names (GUESS 0.1, the 1999 names are unknown). The file name is a placeholder: the
// 1999 file is not decided. No _DATA.
#include "guiChatRecieve_p.h"

// 0x54dfc4
void chat54dfc4SendDelayed(SimManager *manager, int sender, int target, const char *text, int x2, float delay)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, x2, 0, delay, 0, 0);
}

// 0x54e000
void chat54e000SendB(SimManager *manager, int sender, int target, const char *text, int x2)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, 0, x2, 0.0f, 0, 0);
}

// 0x54e038
void chat54e038SendC(SimManager *manager, int sender, int target, const char *text, int x2, int x3, int x4)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, x2, 0, 0.0f, x3, x4);
}
