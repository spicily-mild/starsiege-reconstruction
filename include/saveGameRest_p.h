// Reconstruction (private header of SaveGameRest_p2.cpp, SaveGameRest_p2b.cpp; nothing else includes it).
// Vehicle::saveToMemory (retail 0x479468, swapped in vehicle_p1e.cpp under that name) is called by SaveGame::saveVehicle (0x557000).
// Only a call stub of the retail class Vehicle (a SimNetObject, see esNavMarker_p.h / PlayerManager.cpp) is needed here: the callee's
// real mangled name (@Vehicle@saveToMemory$qqrppcpi) keeps the swapped caller linkable. Replaces the draft's free function
// Vehicle_saveToMemory (a stand-in name, SaveGame.h; kept there as was).
#ifndef _SAVEGAMEREST_P_H_
#define _SAVEGAMEREST_P_H_
#include "SaveGame.h"
class Vehicle
{
public:
   void saveToMemory(char **data, int *size);   // 0x479468 (retail name; the class's real base and layout are in other files)
};
#endif
