// Reconstruction (retail 1.000), Starsiege-only, PART 4 of joinDelegate.cpp (retail 0x537844-0x537900: JoinDelegate::onDialogPush, slot 27; 188 B, no
// literal data). saveConnectionType (0x53780c, literal retail 0x6e3920-0x6e3938) stays in joinDelegate.cpp: a part with a literal would start its _DATA
// with the header literal ".sae" that the whole file has once at 0x6e339c. Bounds, layout and names: joinDelegate.cpp, joinDelegate_p.h.
#include <string.h>
#include <stdio.h>
#include "joinDelegate_p.h"

namespace SimGui
{

// 0x537844 (slot 27)
void JoinDelegate::onDialogPush(Control *oldTopGui, Control *dialogGui, Int32 message)
{
   if (dialogGui->getTag() == 0x1fc57)
   {
      Control *parent = dialogGui->findControlWithTag(0x23100);
      GuiPlayerScrollList *scroll = new GuiPlayerScrollList;
      scroll->position.set(0x14, 0x7e);
      scroll->extent.set(0x1b0, 0x9b);
      manager->addObject(scroll);
      parent->addObject(scroll);
   }
   if (dialogGui->getTag() == 0x1adb7)
      setupAddDialog(dialogGui);
}

};
