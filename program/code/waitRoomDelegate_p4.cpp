// Reconstruction (retail 1.000), Starsiege-only: SimGui::WaitRoomDelegate, part 4 of waitRoomDelegate.cpp: retail 0x53de1c-0x53de84 (focusControl, 102 B + pad; no data; byte-identical copies elsewhere: placed by hand).
// Cut out of the whole-file draft waitRoomDelegate.cpp (bounds and evidence there); light header, no literals.
#include "waitRoomDelegate_p.h"

namespace SimGui
{

// 0x53de1c: give the control the focus (activating it first when it is a button)
void WaitRoomDelegate::focusControl(int tag)
{
   Control *content = canvas->getContentControl();
   GuiButton *button = dynamic_cast<GuiButton *>(content->findControlWithTag(tag));
   if (button)
   {
      if (button->active)
         button->onAction();
      canvas->makeFirstResponder(button);
   }
}

};
