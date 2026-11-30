// Reconstruction (partial file of the player's packet stream client file, Starsiege-only; retail 1.000 0x419934-0x419970): the first of the three
// chat-dispatcher header helpers ("Delayed", 60 B, ret 0xc), the same helper as chatSendDelayed in actionCoordinator_p1.cpp (0x45915c) and chat41b59cSendDelayed
// (0x41b59c). The file's other two helpers 0x419970/0x4199a8 are chatHelpers_419970.cpp. Name GUESS 0.1 (the 1999 name is unknown). Bounds: playerPacketStream.cpp.
#include "guiChatRecieve_p.h"

// 0x419934
void chat419934SendDelayed(SimManager *manager, int sender, int target, const char *text, int x2, float delay)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, x2, 0, delay, 0, 0);
}
