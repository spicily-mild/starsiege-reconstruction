// Reconstruction (retail 1.000), Starsiege-only: part x3 of vehCustController.cpp (the whole-file draft holds the bounds and the evidence): retail 0x4ef0a4 clearHudPrefs alone.
// Names are GUESSES (vehCustController_p.h). A part has no constructor, so it emits no vtable.
#include "vehCustController_p.h"

namespace SimGui
{

// 0x4ef0a4 (GUESS name): forgets the $hudPref:: console variables of the weapon groups and the sensor that the vehicle's own HUD settings use
void GuiVehCustController::clearHudPrefs()
{
   char name[80];
   Console->removeVariable("$hudPref::sensorActive");
   Console->removeVariable("$hudPref::sensorRange");
   for (int g = 0; g <= 3; g++)
   {
      sprintf(name, "$hudPref::weaponGroup%dSelected", g);
      Console->removeVariable(name);
      sprintf(name, "$hudPref::weaponGroup%dMode", g);
      Console->removeVariable(name);
      if (g != 3)
      {
         for (int i = 0; i < 12; i++)
         {
            sprintf(name, "$hudPref::weaponGroup%dWeapon%d", g, i);
            Console->removeVariable(name);
         }
      }
   }
   Console->removeVariable("$hudPref::weaponGroup");
}

};
