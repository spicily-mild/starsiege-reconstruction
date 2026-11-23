// Reconstruction (retail 1.000), Starsiege-only: part 6 of vehCustController.cpp (the whole-file draft holds the bounds, the evidence and the functions that do not
// match yet): retail 0x4ef844 from setTeamMode. Names are GUESSES (vehCustController_p.h). A part has no constructor, so it emits no vtable.
#include "vehCustController_p.h"

namespace SimGui
{

// 0x4ef844 (GUESS name): switches the team mode of the lab (the team's totals are shown in the status displays)
void GuiVehCustController::setTeamMode(bool on)
{
   setUpdate();
   teamMode = on;
   GuiStatusDisp *d = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x1fd40));
   if (d)
   {
      d->setVisible(on);
      d->setValue(1, f1c0);
   }
   d = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x1fd3f));
   if (d)
   {
      d->setVisible(on);
      d->setValue(1, f1bc);
   }
   if (teamMode)
      sumTeamStats();
   calculateVehicleStats();
}

};
