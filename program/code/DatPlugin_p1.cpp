// Reconstruction (partial file 1 of the DatPlugin file, retail 1.000 0x40fe7c-0x4108a0): the echo helper and DatPlugin::init (the 117
// addCommand calls of the data scripts); the projectile-definition lookup 0x4108a0 is DatPlugin_p1b.cpp (waits for a ProjDef header change). The constructor 0x40fe24 (it emits the vtable
// 0x6b7028) and consoleCallback 0x41092c (32,680 B) are left to the delinked code. All names GUESSES unless a string gives them.
//
// Bounds and evidence (datplugin run, 2026-11-29):
//  - The file starts at the constructor 0x40fe24 (sets the singleton pointer 0x6b5940, the first word of the file's _DATA, then the
//    header literals ".dtb .dtf .sae" 0x6b5944, then echo's "%s..." formats from 0x6b5953, then init's command names from 0x6b597a).
//  - _DATA: the part's literals start mid-dword at 0x6b5953 (after the header literals) and end mid-dword at 0x6b5f21: mid-dword device.
#include "DatPlugin_p.h"
#include <grdBlock.h>
#include <grdFile.h>
#include <simAction.h>

// 0x40fe7c: prints the call line of a script command as the console received it (argc 1..4); GUESS name
void DatPlugin::echoCall(int argc, const char **argv)
{
   switch (argc)
   {
      case 1:
         Console->printf("%s", argv[0]);
         break;
      case 2:
         Console->printf("%s(%s);", argv[0], argv[1]);
         break;
      case 3:
         Console->printf("%s(%s, %s);", argv[0], argv[1], argv[2]);
         break;
      case 4:
         Console->printf("%s(%s, %s, %s);", argv[0], argv[1], argv[2], argv[3]);
         break;
   }
}

// 0x40ff00: registers the data-definition commands (ids = the case numbers of consoleCallback)
void DatPlugin::init()
{
   console->addCommand(0x2a, "defaultWeapons", this);
   console->addCommand(0x2b, "defaultMountables", this);
   console->addCommand(0x01, "newHerc", this);
   console->addCommand(0x02, "hercBase", this);
   console->addCommand(0x03, "hercPos", this);
   console->addCommand(0x04, "hercRot", this);
   console->addCommand(0x05, "hercAnim", this);
   console->addCommand(0x06, "hercFootprint", this);
   console->addCommand(0x07, "hercCpit", this);
   console->addCommand(0x08, "hercColl", this);
   console->addCommand(0x09, "hercAI", this);
   console->addCommand(0x2f, "vehiclePilotable", this);
   console->addCommand(0x0a, "newTank", this);
   console->addCommand(0x0b, "TankBase", this);
   console->addCommand(0x0c, "TankPos", this);
   console->addCommand(0x0d, "TankRot", this);
   console->addCommand(0x0e, "TankCpit", this);
   console->addCommand(0x0f, "TankColl", this);
   console->addCommand(0x10, "tankAnim", this);
   console->addCommand(0x11, "tankSound", this);
   console->addCommand(0x12, "tankSlide", this);
   console->addCommand(0x13, "tankAI", this);
   console->addCommand(0x14, "vehicleArtillery", this);
   console->addCommand(0x15, "newDrone", this);
   console->addCommand(0x16, "droneBase", this);
   console->addCommand(0x17, "dronePos", this);
   console->addCommand(0x18, "droneRot", this);
   console->addCommand(0x19, "droneColl", this);
   console->addCommand(0x1a, "droneAnim", this);
   console->addCommand(0x1b, "droneSound", this);
   console->addCommand(0x1c, "droneSlide", this);
   console->addCommand(0x1d, "droneExplosion", this);
   console->addCommand(0x1e, "newFlyer", this);
   console->addCommand(0x1f, "FlyerBase", this);
   console->addCommand(0x20, "FlyerPos", this);
   console->addCommand(0x21, "FlyerRot", this);
   console->addCommand(0x22, "FlyerCpit", this);
   console->addCommand(0x23, "FlyerColl", this);
   console->addCommand(0x24, "FlyerExhaust", this);
   console->addCommand(0x25, "FlyerExhaustOffset", this);
   console->addCommand(0x26, "FlyerAI", this);
   console->addCommand(0x27, "FlyerNav", this);
   console->addCommand(0x28, "FlyerSound", this);
   console->addCommand(0x29, "translucentCockpit", this);
   console->addCommand(0x2c, "newTurret", this);
   console->addCommand(0x2d, "turretBase", this);
   console->addCommand(0x2e, "turretAI", this);
   console->addCommand(0x30, "newHardPoint", this);
   console->addCommand(0x31, "newMountPoint", this);
   console->addCommand(0x34, "newHardPointExt", this);
   console->addCommand(0x32, "hardPointSpecial", this);
   console->addCommand(0x33, "hardPointDamage", this);
   console->addCommand(0x35, "newComponent", this);
   console->addCommand(0x36, "newConfiguration", this);
   console->addCommand(0x37, "newWeapon", this);
   console->addCommand(0x38, "weaponInfo1", this);
   console->addCommand(0x39, "weaponInfo2", this);
   console->addCommand(0x3a, "weaponMuzzle", this);
   console->addCommand(0x3b, "weaponGeneral", this);
   console->addCommand(0x3c, "weaponShot", this);
   console->addCommand(0x3d, "weaponAmmo", this);
   console->addCommand(0x3e, "weaponEnergy", this);
   console->addCommand(0x40, "newBullet", this);
   console->addCommand(0x3f, "newMissile", this);
   console->addCommand(0x41, "newEnergy", this);
   console->addCommand(0x42, "newBeam", this);
   console->addCommand(0x43, "newMine", this);
   console->addCommand(0x44, "newBomb", this);
   console->addCommand(0x45, "newMountable", this);
   console->addCommand(0x47, "mountInfo1", this);
   console->addCommand(0x48, "mountInfo2", this);
   console->addCommand(0x49, "newEngine", this);
   console->addCommand(0x4a, "engineInfo1", this);
   console->addCommand(0x4b, "engineInfo2", this);
   console->addCommand(0x4c, "newSensor", this);
   console->addCommand(0x4d, "sensorInfo1", this);
   console->addCommand(0x4e, "sensorInfo2", this);
   console->addCommand(0x4f, "sensorMode", this);
   console->addCommand(0x50, "newReactor", this);
   console->addCommand(0x51, "reactorInfo1", this);
   console->addCommand(0x52, "reactorInfo2", this);
   console->addCommand(0x53, "newShield", this);
   console->addCommand(0x54, "shieldInfo1", this);
   console->addCommand(0x55, "shieldInfo2", this);
   console->addCommand(0x56, "newModulator", this);
   console->addCommand(0x57, "newAmplifier", this);
   console->addCommand(0x58, "newCapacitor", this);
   console->addCommand(0x65, "newComputer", this);
   console->addCommand(0x59, "newBooster", this);
   console->addCommand(0x5a, "newRepair", this);
   console->addCommand(0x5b, "newCloak", this);
   console->addCommand(0x5c, "cloakInfo1", this);
   console->addCommand(0x5d, "cloakInfo2", this);
   console->addCommand(0x61, "newArmor", this);
   console->addCommand(0x62, "armorInfo1", this);
   console->addCommand(0x63, "armorInfo2", this);
   console->addCommand(0x64, "armorInfoSpecial", this);
   console->addCommand(0x5e, "newECM", this);
   console->addCommand(0x5f, "newThermal", this);
   console->addCommand(0x60, "newBattery", this);
   console->addCommand(0x68, "newFormation", this);
   console->addCommand(0x69, "inventoryComponentSet", this);
   console->addCommand(0x6a, "inventoryComponentAdjust", this);
   console->addCommand(0x6b, "inventoryWeaponSet", this);
   console->addCommand(0x6c, "inventoryWeaponAdjust", this);
   console->addCommand(0x6d, "inventoryVehicleSet", this);
   console->addCommand(0x6e, "inventoryVehicleAdjust", this);
   console->addCommand(0x6f, "inventoryPilotSet", this);
   console->addCommand(0x70, "inventoryList", this);
   console->addCommand(0x71, "getPlanet", this);
   console->addCommand(0x72, "addComponentToPlanetSalvage", this);
   console->addCommand(0x73, "addWeaponToPlanetSalvage", this);
   console->addCommand(0x74, "addComponentToStashSalvage", this);
   console->addCommand(0x75, "addWeaponToStashSalvage", this);
   console->addCommand(0x76, "allowVehicle", this);
   console->addCommand(0x77, "allowComponent", this);
   console->addCommand(0x78, "allowWeapon", this);
}
