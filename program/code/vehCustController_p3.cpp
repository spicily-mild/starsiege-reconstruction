// Reconstruction (retail 1.000), Starsiege-only: part 3 of vehCustController.cpp (the whole-file draft holds the bounds, the evidence and the functions that do not
// match yet): retail 0x4ef06c from swapComponent and swapWeapon. Names are GUESSES (vehCustController_p.h). A part has no constructor, so it emits no vtable.
#include "vehCustController_p.h"

namespace SimGui
{

// 0x4ef06c (GUESS name): a component of the vehicle was exchanged: moves the lab's count from the old id to the new one
void GuiVehCustController::swapComponent(int oldId, int newId)
{
   if (oldId != newId)
   {
      if (oldId != 0)
         labInventory.b[oldId]--;
      if (newId != 0)
         labInventory.b[newId]++;
   }
}

// 0x4ef088 (GUESS name): the same for a weapon
void GuiVehCustController::swapWeapon(int oldId, int newId)
{
   if (oldId != newId)
   {
      if (oldId != 0)
         labInventory.a[oldId]--;
      if (newId != 0)
         labInventory.a[newId]++;
   }
}

};
