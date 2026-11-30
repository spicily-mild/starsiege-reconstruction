// Reconstruction (retail 1.000): part 1 of simGuiFireChainController.cpp (whole-file draft: bounds, evidence, layout): onRemove 0x4fc5bc and
// onDeleteNotify 0x4fc5e4. A part has no constructor, so it emits no vtable. Names are GUESSES (guiFireChainController_p.h).
#include "guiFireChainController_p.h"
#include <string.h>

namespace SimGui
{

// 0x4fc5bc (slot 14)
void GuiFireChainController::onRemove()
{
   if (polledSet)
      clearNotify(polledSet);
   polledSet = 0;
   Parent::onRemove();
}

// 0x4fc5e4 (slot 18)
void GuiFireChainController::onDeleteNotify(SimObject *obj)
{
   if (obj == polledSet)
      polledSet = 0;
   Parent::onDeleteNotify(obj);
}

};
