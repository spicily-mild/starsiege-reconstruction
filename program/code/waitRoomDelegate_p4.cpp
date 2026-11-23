// Reconstruction (retail 1.000), Starsiege-only: SimGui::WaitRoomDelegate, part 4 of waitRoomDelegate.cpp: retail 0x53de1c-0x53de84 (focusControl, 102 B + pad; no data; byte-identical copies elsewhere: placed by hand).
// Cut out of the whole-file draft waitRoomDelegate.cpp (bounds and evidence there); light header, no literals.
#include "waitRoomDelegate_p.h"

namespace SimGui
{

// 0x53de1c: give a tab control the focus (activating it first when it is active); retail casts to SimGui::GuiTabCtrl (descriptor 0x4c917c
// referenced at 0x53de3c; lead 2026-11-22: the relink showed it, the agent's GuiButton came from a byte-identical twin)
void WaitRoomDelegate::focusControl(int tag)
{
   Control *content = canvas->getContentControl();
   GuiTabCtrl *tab = dynamic_cast<GuiTabCtrl *>(content->findControlWithTag(tag));
   if (tab)
   {
      if (tab->active)
         tab->onAction();
      canvas->makeFirstResponder(tab);
   }
}

};
