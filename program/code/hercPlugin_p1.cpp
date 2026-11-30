// Reconstruction (partial file 1 of the HercPlugin file, retail 1.000 0x4a4e6c-0x4a5268): HercPlugin::init (the 47 addCommand calls of the
// mission/vehicle script commands, ids = the case numbers of consoleCallback) and the empty endFrame. consoleCallback 0x4a5268 (15,432 B) is
// not written in this run. All member names are GUESSES (0.2).
//
// Bounds and evidence (hercplugin run, 2026-11-30):
//  - The file starts at init (its _DATA starts with init's command names at 0x6c7d80; the constructor/destructor are shared code elsewhere:
//    vtable slot 1 is 0x403794). The command names run 0x6c7d80-0x6c804d, then consoleCallback's strings ("MissionEditor" at 0x6c804e).
//  - The part's literals end mid-dword (0x6c804e): mid-dword device. The 1999 file reaches past 0x4a9160: 0x4a8eb0 builds an event (a
//    helper of the same file); the MissionEditor/GW destructors from 0x4a93f8 on are other TUs' template/virtual code (type descriptors
//    0x4a93f8..0x4a9978 end hints), so the file's end is probably 0x4a8fb4-0x4a9160 (not decided: no function there written).
#include "hercPlugin_p.h"

// 0x4a4e6c
void HercPlugin::init()
{
   console->addCommand(3, "goto", this);
   console->addCommand(9, "drop", this);
   console->addCommand(10, "redrop", this);
   console->addCommand(0xe, "fov", this);
   console->addCommand(0xf, "nightVision", this);
   console->addCommand(0x10, "order", this);
   console->addCommand(0x11, "orderSquadMate", this);
   console->addCommand(8, "CollisionDetail", this);
   console->addCommand(0x36, "cloneVehicle", this);
   console->addCommand(0x14, "setVehicleSpecialIdentity", this);
   console->addCommand(0x16, "addVehicleMass", this);
   console->addCommand(0x15, "setShapeVisibility", this);
   console->addCommand(0x12, "getVehicleName", this);
   console->addCommand(0x13, "getVehicleAvailableMass", this);
   console->addCommand(0x17, "setTurretOwner", this);
   console->addCommand(0x18, "setHercOwner", this);
   console->addCommand(0x19, "setPilotId", this);
   console->addCommand(0x20, "setVehicleRadarVisible", this);
   console->addCommand(0x21, "setCombatCamera", this);
   console->addCommand(0x22, "setDominantCamera", this);
   console->addCommand(0x23, "setFlybyCamera", this);
   console->addCommand(0x24, "setTowerCamera", this);
   console->addCommand(0x25, "setPlayerCamera", this);
   console->addCommand(0x26, "setOrbitCamera", this);
   console->addCommand(0x27, "cameraLockFocus", this);
   console->addCommand(0x2e, "orbitPlayer", this);
   console->addCommand(0x28, "combatCamera", this);
   console->addCommand(0x29, "targetPrimaryCamera", this);
   console->addCommand(0x2a, "targetSecondaryCamera", this);
   console->addCommand(0x2b, "freeLookCamera", this);
   console->addCommand(0x2c, "flybyCamera", this);
   console->addCommand(0x2d, "towerCamera", this);
   console->addCommand(0x1a, "getComponentCount", this);
   console->addCommand(0x1b, "getComponentId", this);
   console->addCommand(0x1c, "getWeaponCount", this);
   console->addCommand(0x1d, "getWeaponId", this);
   console->addCommand(0x30, "forceScope", this);
   console->addCommand(0x31, "getTargetId", this);
   console->addCommand(0x32, "dumpDamage", this);
   console->addCommand(0x33, "getTerrainHeight", this);
   console->addCommand(0x34, "forceCommandPopup", this);
   console->addCommand(0x1e, "componentIsInPlanetInventory", this);
   console->addCommand(0x1f, "weaponIsInPlanetInventory", this);
   console->addCommand(0x37, "localNavIgnoreObject", this);
   console->addCommand(0x38, "localNavIgnoreEverything", this);
   console->addCommand(0x3a, "getVehicleTechBase", this);
   console->addCommand(0x3b, "violate", this);
   field10 = 0;
   field14 = 0;
   field0c = 0;
   field18 = 0;
   field1c = 0;
}

// 0x4a5264
void HercPlugin::endFrame()
{
}
