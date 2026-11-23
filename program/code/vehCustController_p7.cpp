// Reconstruction (retail 1.000), Starsiege-only: part 7 of vehCustController.cpp (the whole-file draft holds the bounds, the evidence and the functions that do not
// match yet): retail 0x4f0900 from setPanelVisible and hasChildren. Names are GUESSES (vehCustController_p.h). A part has no constructor, so it emits no vtable.
#include "vehCustController_p.h"

namespace SimGui
{

// 0x4f0900 (vehicleLab__setPanelVisible): shows the panel with that tag and hides the others
void GuiVehCustController::setPanelVisible(int tag)
{
   panelTag = tag;
   Control *c = findControlWithTag(0x22560);
   if (c)
      c->setBranchVisible(tag == 0x22560, true);
   c = findControlWithTag(0x22556);
   if (c)
      c->setVisible(tag == 0x22556);
   c = findControlWithTag(0x22574);
   if (c)
      c->setVisible(tag == 0x22574);
   c = findControlWithTag(0x22588);
   if (c)
      c->setVisible(tag == 0x22588);
   c = findControlWithTag(0x2259d);
   if (c)
      c->setVisible(tag == 0x2259d);
   if (root)
      root->rebuildTabList();
   calculateVehicleStats();
}

// 0x4f09d8 (twin job10 name hasChildren, GUESS 0.2): another panel than the first one is showing
bool GuiVehCustController::hasChildren()
{
   return panelTag != 0x22556;
}

};
