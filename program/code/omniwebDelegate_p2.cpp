// Reconstruction (retail 1.000), Starsiege-only: SimGui::OmniwebDelegate, part 2 of omniwebDelegate.cpp: retail 0x541798-0x541854 (updateText).
// Part 1 is 0x54155c-0x541710; updateVideo 0x541710 (stop rule, see the draft omniwebDelegate.cpp) and the slot-32 thunk 0x541854 stay with the draft / retail.
#include "omniwebDelegate_p.h"

namespace SimGui
{

// 0x541798
void OmniwebDelegate::updateText()
{
   Control *content = canvas->getContentControl();
   TextFormat *text = dynamic_cast<TextFormat *>(content->findControlWithTag(0x23541));
   GuiEncyList *list = dynamic_cast<GuiEncyList *>(content->findControlWithTag(0x2353e));
   const char *str = list->selectedText();
   text->formatControlString(str, text->extent.x, false, false);
   text->extent.y = text->getHeight() + 5;
   text->position.set(0, 0);
   text->resize(text->position, text->extent);
}

};
