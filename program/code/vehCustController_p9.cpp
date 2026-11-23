// Reconstruction (retail 1.000), Starsiege-only: part 9 of vehCustController.cpp (the whole-file draft holds the bounds, the evidence and the functions that do not
// match yet): retail 0x4f10c0 from rebuildAndSelect. Names are GUESSES (vehCustController_p.h). A part has no constructor, so it emits no vtable.
#include "vehCustController_p.h"

namespace SimGui
{

// 0x4f10c0 (GUESS name)
void GuiVehCustController::rebuildAndSelect()
{
   buildVehicleList(false);
   onMessage(this, 0x2258a);
}

};
