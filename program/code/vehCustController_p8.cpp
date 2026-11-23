// Reconstruction (retail 1.000), Starsiege-only: part 8 of vehCustController.cpp (the whole-file draft holds the bounds, the evidence and the functions that do not
// match yet): retail 0x4f0a6c from vehicleLab_getVehicleFileNames. Names are GUESSES (vehCustController_p.h). A part has no constructor, so it emits no vtable.
#include "vehCustController_p.h"

// 0x4f0a6c (vehicleLab__getVehicleFileNames, declared in SaveGame.h): cuts the directory off a file name
void vehicleLab_getVehicleFileNames(char *name)
{
   char *slash = strrchr(name, '\\');
   if (slash && slash != name)
      strcpy(name, slash + 1);
}

