// Reconstruction (retail 1.000), Starsiege-only: the chat-dispatcher helpers that open a file of the class run SimGui::HudDlgChat+SimGui::HudDlgScoreBoard+SimGui::HudDlgPrefPopUp,
// retail 0x528130-0x5281e0. Written by scripts/chat_trio.py (2026-11-28): the same header helpers as simGuiChatRecieve_p7.cpp and
// actionCoordinator_p1.cpp, emitted in each file; own names (GUESS 0.1, the 1999 names are unknown). The file name is a placeholder: the
// 1999 file is not decided. No _DATA.
#include "guiChatRecieve_p.h"

// 0x528130
void chat528130SendDelayed(SimManager *manager, int sender, int target, const char *text, int x2, float delay)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, x2, 0, delay, 0, 0);
}

// 0x52816c
void chat52816cSendB(SimManager *manager, int sender, int target, const char *text, int x2)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, 0, x2, 0.0f, 0, 0);
}

// 0x5281a4
void chat5281a4SendC(SimManager *manager, int sender, int target, const char *text, int x2, int x3, int x4)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, x2, 0, 0.0f, x3, x4);
}
