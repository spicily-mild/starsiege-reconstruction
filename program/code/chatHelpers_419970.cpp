// Reconstruction (retail 1.000), Starsiege-only: the chat-dispatcher helpers that open a file of the class run DatPlugin,
// retail 0x419970-0x4199e4. Written by scripts/chat_trio.py (2026-11-28): the same header helpers as simGuiChatRecieve_p7.cpp and
// actionCoordinator_p1.cpp, emitted in each file; own names (GUESS 0.1, the 1999 names are unknown). The file name is a placeholder: the
// 1999 file is not decided. No _DATA.
#include "guiChatRecieve_p.h"

// 0x419970
void chat419970SendB(SimManager *manager, int sender, int target, const char *text, int x2)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, 0, x2, 0.0f, 0, 0);
}

// 0x4199a8
void chat4199a8SendC(SimManager *manager, int sender, int target, const char *text, int x2, int x3, int x4)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, x2, 0, 0.0f, x3, x4);
}
