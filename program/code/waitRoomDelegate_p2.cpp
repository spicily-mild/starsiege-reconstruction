// Reconstruction (retail 1.000), Starsiege-only: SimGui::WaitRoomDelegate, part 2 of waitRoomDelegate.cpp: retail 0x53c070-0x53c0c0 (cancelReady, 78 B + pad; no data).
// Cut out of the whole-file draft waitRoomDelegate.cpp (bounds and evidence there); light header, no literals.
#include "waitRoomDelegate_p.h"

namespace SimGui
{

// 0x53c070: leave the ready state
void WaitRoomDelegate::cancelReady()
{
   setButtonsEnabled(false);
   ready = false;
   findPlayerManager(manager)->sendReady(false);
}

};
