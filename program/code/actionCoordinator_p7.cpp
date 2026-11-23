// Reconstruction (partial file p7 of the ActionCoordinator file, Starsiege-only; retail 1.000 0x45a894-0x45a8e8: popActionMap). Data-free run: no literals of its own.
// Names are GUESSES (see actionCoordinator.h and actionCoordinator.cpp for the file bounds and the evidence).
#include "actionCoordinator.h"


// 0x45a894 (GUESS name 0.3)
void ActionCoordinator::popActionMap()
{
   if ((bool) actionMap)
      SimActionHandler::find(manager)->pop(this, actionMap);
}

