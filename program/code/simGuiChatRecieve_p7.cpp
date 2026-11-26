// Reconstruction (retail 1.000), Starsiege-only: part 7 of simGuiChatRecieve.cpp, retail 0x4f58cc-0x4f597b: the three chat-dispatcher helpers 0x4f58cc, 0x4f5908 and 0x4f5940 (the start
// of the GuiChatController file; byte-identical to actionCoordinator_p1.cpp's chatSendDelayed/chatSendB/chatSendC at 0x45915c-0x4591d0; own names because those are public).
// No _DATA. Bounds, layout and names: simGuiChatRecieve.cpp, guiChatRecieve_p.h.
#include "guiChatRecieve_p.h"

void chatCtrlSendDelayed(SimManager *manager, int sender, int target, const char *text, int x2, float delay)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, x2, 0, delay, 0, 0);
}

void chatCtrlSendB(SimManager *manager, int sender, int target, const char *text, int x2)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, 0, x2, 0.0f, 0, 0);
}

void chatCtrlSendC(SimManager *manager, int sender, int target, const char *text, int x2, int x3, int x4)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, x2, 0, 0.0f, x3, x4);
}

extern bool teamPlay;                  // 0x6b76b8 (PlayerManager.cpp)
extern BYTE allowedTeams;              // 0x6b76bb (PlayerManager.cpp)
inline BYTE teamMask() { return !teamPlay ? 0xf : allowedTeams; }   // as in PlayerManager.cpp (retail inlines it here too)
inline BYTE teamBit(int i) { if (i >= 0 && i < 4) return 1 << i; return 0; }   // GUESS 0.2: the bit of team i, 0 outside 0..3
