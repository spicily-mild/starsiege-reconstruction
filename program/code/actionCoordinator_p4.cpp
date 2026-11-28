// Reconstruction (partial file p4 of the ActionCoordinator file, Starsiege-only; retail 1.000 0x45990c-0x459940: sub_45990c). Data-free run: no literals of its own.
// Names are GUESSES (see actionCoordinator.h and actionCoordinator.cpp for the file bounds and the evidence).
#include "actionCoordinator.h"
#include "simGuiCanvas.h"


// 0x45990c (GUESS name 0.2): called by the vehicle (Vehicle::onGroupAdd path) when the local player gets a vehicle
void ActionCoordinator::sub_45990c(Vehicle *)
{
   StreamClientView *client = (StreamClientView *) manager->findObject(0x27c);
   if (!client->isPlayback())
      pushActionMap();
   respawnPending = true;
}

