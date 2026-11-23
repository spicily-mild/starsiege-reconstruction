// Reconstruction (partial file p6 of the ActionCoordinator file, Starsiege-only; retail 1.000 0x45a5e8-0x45a7d0: mapActions, unmapActions). Data-free run: no literals of its own.
// Names are GUESSES (see actionCoordinator.h and actionCoordinator.cpp for the file bounds and the evidence).
#include "actionCoordinator.h"
#include "simInput.h"
#include <dinput.h>


// 0x45a5e8 (GUESS name 0.3): binds the keys of the play screen into the map: Esc = exit sim, Ctrl-E = easy camera, Ctrl-F = fly camera
void ActionCoordinator::mapActions()
{
   if ((bool) actionMap)
   {
      SimInputEvent ie;
      ie.deviceInst = 0;
      ie.deviceType = SI_KEYBOARD;
      ie.objType = SI_KEY;
      ie.objInst = 1;
      ie.action = SI_MAKE;
      ie.modifier = 0;
      SimActionEvent ae;
      ae.action = IDACTION_EXIT_SIM;
      ae.fValue = 1.0f;
      ae.deadZone = 0;
      ae.scale = 0;
      actionMap->mapEvent(&ie, &ae, 1);
      if (isConsoleEnabled)                  // sic: the function's address, not a call (retail tests the address 0x45afc8)
      {
         ie.modifier = SI_CTRL;
         ie.objInst = 0x12;
         ae.action = IDACTION_EASY_CAMERA;
         actionMap->mapEvent(&ie, &ae, 1);
         ie.objInst = 0x21;
         ae.action = IDACTION_FLY_CAMERA;
         actionMap->mapEvent(&ie, &ae, 1);
      }
   }
}

// 0x45a728 (GUESS name 0.3): takes the Esc key out of the map again (make and break)
void ActionCoordinator::unmapActions()
{
   if ((bool) actionMap)
   {
      SimInputEvent ie;
      ie.deviceInst = 0;
      ie.deviceType = SI_KEYBOARD;
      ie.objType = SI_KEY;
      ie.objInst = 1;
      ie.action = SI_MAKE;
      ie.modifier = 0;
      actionMap->unmapEvent(&ie);
      ie.action = SI_BREAK;
      actionMap->unmapEvent(&ie);
   }
}

