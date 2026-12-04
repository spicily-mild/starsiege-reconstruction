// Reconstruction (dc_skel, 2026-12-03): DatPlugin::consoleCallback, retail 1.000 0x41092c-0x4188d4 (ONE function of 32,680 B).
// SKELETON: the head and the case labels in retail SOURCE (address) order; every case body is an include file datCC/NNN_name.inc
// (NNN = source order of recon/notes/datplug_cases_2026-12-03.csv). Stubs are `break;`. How to score a case: datCC/README.txt.
// Names of the commands: the addCommand(id, "name") calls of DatPlugin::init (DatPlugin_p1.cpp, 1.000 ids). Other names are GUESSES.
// Head from retail 0x41092c: no manager locals (unlike ESBasePlugin): this=eax->esi, console=edx [ebp-4], id=ecx, argc [ebp+8]->ebx,
// argv [ebp+0xc]; frame 0x6a0 B (locals of the bodies); `cmp ecx,0x78; ja default; jmp [ecx*4+0x410950]`. Default 0x418881 returns "".
// NOT a swap candidate until every case is written (frame size, registers and literal order are function-wide).
#include <grdBlock.h>
#include <grdFile.h>
#include <simAction.h>
#include "code/datCC/standins.h"
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

const char *DatPlugin::consoleCallback(CMDConsole *con, int id, int argc, const char *argv[])
{
   switch (id)
   {
      // order 001: newFormation (ids 104) retail 0x410b34, 413 B
      case 104:
#include "code/datCC/001_newFormation.inc"
      // order 002: inventoryComponentSet (ids 105) retail 0x410cd1, 218 B
      case 105:
#include "code/datCC/002_inventoryComponentSet.inc"
      // order 003: inventoryComponentAdjust (ids 106) retail 0x410dab, 218 B
      case 106:
#include "code/datCC/003_inventoryComponentAdjust.inc"
      // order 004: inventoryWeaponSet (ids 107) retail 0x410e85, 218 B
      case 107:
#include "code/datCC/004_inventoryWeaponSet.inc"
      // order 005: inventoryWeaponAdjust (ids 108) retail 0x410f5f, 218 B
      case 108:
#include "code/datCC/005_inventoryWeaponAdjust.inc"
      // order 006: inventoryVehicleSet (ids 109) retail 0x411039, 218 B
      case 109:
#include "code/datCC/006_inventoryVehicleSet.inc"
      // order 007: inventoryVehicleAdjust (ids 110) retail 0x411113, 224 B
      case 110:
#include "code/datCC/007_inventoryVehicleAdjust.inc"
      // order 008: inventoryPilotSet (ids 111) retail 0x4111f3, 348 B
      case 111:
#include "code/datCC/008_inventoryPilotSet.inc"
      // order 009: inventoryList (ids 112) retail 0x41134f, 441 B
      case 112:
#include "code/datCC/009_inventoryList.inc"
      // order 010: getPlanet (ids 113) retail 0x411508, 27 B
      case 113:
#include "code/datCC/010_getPlanet.inc"
      // order 011: addWeaponToPlanetSalvage (ids 115) retail 0x411523, 142 B
      case 115:
#include "code/datCC/011_addWeaponToPlanetSalvage.inc"
      // order 012: addComponentToPlanetSalvage (ids 114) retail 0x4115b1, 141 B
      case 114:
#include "code/datCC/012_addComponentToPlanetSalvage.inc"
      // order 013: addWeaponToStashSalvage (ids 117) retail 0x41163e, 141 B
      case 117:
#include "code/datCC/013_addWeaponToStashSalvage.inc"
      // order 014: addComponentToStashSalvage (ids 116) retail 0x4116cb, 141 B
      case 116:
#include "code/datCC/014_addComponentToStashSalvage.inc"
      // order 015: defaultWeapons (ids 42) retail 0x411758, 61 B
      case 42:
#include "code/datCC/015_defaultWeapons.inc"
      // order 016: defaultMountables (ids 43) retail 0x411795, 62 B
      case 43:
#include "code/datCC/016_defaultMountables.inc"
      // order 017: newTurret (ids 44) retail 0x4117d3, 276 B
      case 44:
#include "code/datCC/017_newTurret.inc"
      // order 018: turretBase (ids 45) retail 0x4118e7, 503 B
      case 45:
#include "code/datCC/018_turretBase.inc"
      // order 019: turretAI (ids 46) retail 0x411ade, 157 B
      case 46:
#include "code/datCC/019_turretAI.inc"
      // order 020: newBullet (ids 64) retail 0x411b7b, 971 B
      case 64:
#include "code/datCC/020_newBullet.inc"
      // order 021: newMissile (ids 63) retail 0x411f46, 2010 B
      case 63:
#include "code/datCC/021_newMissile.inc"
      // order 022: newEnergy (ids 65) retail 0x412720, 1005 B
      case 65:
#include "code/datCC/022_newEnergy.inc"
      // order 023: newBeam (ids 66) retail 0x412b0d, 1215 B
      case 66:
#include "code/datCC/023_newBeam.inc"
      // order 024: newMine (ids 67) retail 0x412fcc, 1153 B
      case 67:
#include "code/datCC/024_newMine.inc"
      // order 025: newBomb (ids 68) retail 0x41344d, 848 B
      case 68:
#include "code/datCC/025_newBomb.inc"
      // order 026: newWeapon (ids 55) retail 0x41379d, 712 B
      case 55:
#include "code/datCC/026_newWeapon.inc"
      // order 027: weaponInfo1 (ids 56) retail 0x413a65, 302 B
      case 56:
#include "code/datCC/027_weaponInfo1.inc"
      // order 028: weaponInfo2 (ids 57) retail 0x413b93, 124 B
      case 57:
#include "code/datCC/028_weaponInfo2.inc"
      // order 029: weaponMuzzle (ids 58) retail 0x413c0f, 387 B
      case 58:
#include "code/datCC/029_weaponMuzzle.inc"
      // order 030: weaponGeneral (ids 59) retail 0x413d92, 203 B
      case 59:
#include "code/datCC/030_weaponGeneral.inc"
      // order 031: weaponShot (ids 60) retail 0x413e5d, 252 B
      case 60:
#include "code/datCC/031_weaponShot.inc"
      // order 032: weaponAmmo (ids 61) retail 0x413f59, 139 B
      case 61:
#include "code/datCC/032_weaponAmmo.inc"
      // order 033: weaponEnergy (ids 62) retail 0x413fe4, 84 B
      case 62:
#include "code/datCC/033_weaponEnergy.inc"
      // order 034: newHerc (ids 1) retail 0x414038, 833 B
      case 1:
#include "code/datCC/034_newHerc.inc"
      // order 035: hercBase (ids 2) retail 0x414379, 226 B
      case 2:
#include "code/datCC/035_hercBase.inc"
      // order 036: hercPos (ids 3) retail 0x41445b, 164 B
      case 3:
#include "code/datCC/036_hercPos.inc"
      // order 037: hercRot (ids 4) retail 0x4144ff, 89 B
      case 4:
#include "code/datCC/037_hercRot.inc"
      // order 038: hercAnim (ids 5) retail 0x414558, 87 B
      case 5:
#include "code/datCC/038_hercAnim.inc"
      // order 039: hercFootprint (ids 6) retail 0x4145af, 36 B
      case 6:
#include "code/datCC/039_hercFootprint.inc"
      // order 040: hercCpit (ids 7) retail 0x4145d3, 53 B
      case 7:
#include "code/datCC/040_hercCpit.inc"
      // order 041: hercColl (ids 8) retail 0x414608, 69 B
      case 8:
#include "code/datCC/041_hercColl.inc"
      // order 042: hercAI (ids 9) retail 0x41464d, 255 B
      case 9:
#include "code/datCC/042_hercAI.inc"
      // order 043: newDrone (ids 21) retail 0x41474c, 757 B
      case 21:
#include "code/datCC/043_newDrone.inc"
      // order 044: newTank (ids 10) retail 0x414a41, 846 B
      case 10:
#include "code/datCC/044_newTank.inc"
      // order 045: droneExplosion (ids 29) retail 0x414d8f, 134 B
      case 29:
#include "code/datCC/045_droneExplosion.inc"
      // order 046: vehiclePilotable (ids 47) retail 0x414e15, 107 B
      case 47:
#include "code/datCC/046_vehiclePilotable.inc"
      // order 047: TankBase (ids 11,22) retail 0x414e80, 213 B
      case 11:
      case 22:
#include "code/datCC/047_TankBase.inc"
      // order 048: TankPos (ids 12,23) retail 0x414f55, 160 B
      case 12:
      case 23:
#include "code/datCC/048_TankPos.inc"
      // order 049: TankRot (ids 13,24) retail 0x414ff5, 114 B
      case 13:
      case 24:
#include "code/datCC/049_TankRot.inc"
      // order 050: TankCpit (ids 14) retail 0x415067, 53 B
      case 14:
#include "code/datCC/050_TankCpit.inc"
      // order 051: TankColl (ids 15,25) retail 0x41509c, 69 B
      case 15:
      case 25:
#include "code/datCC/051_TankColl.inc"
      // order 052: tankAnim (ids 16,26) retail 0x4150e1, 43 B
      case 16:
      case 26:
#include "code/datCC/052_tankAnim.inc"
      // order 053: tankSound (ids 17,27) retail 0x41510c, 99 B
      case 17:
      case 27:
#include "code/datCC/053_tankSound.inc"
      // order 054: tankSlide (ids 18,28) retail 0x41516f, 24 B
      case 18:
      case 28:
#include "code/datCC/054_tankSlide.inc"
      // order 055: tankAI (ids 19) retail 0x415187, 256 B
      case 19:
#include "code/datCC/055_tankAI.inc"
      // order 056: vehicleArtillery (ids 20) retail 0x415287, 15 B
      case 20:
#include "code/datCC/056_vehicleArtillery.inc"
      // order 057: newFlyer (ids 30) retail 0x415296, 787 B
      case 30:
#include "code/datCC/057_newFlyer.inc"
      // order 058: FlyerBase (ids 31) retail 0x4155a9, 213 B
      case 31:
#include "code/datCC/058_FlyerBase.inc"
      // order 059: FlyerPos (ids 32) retail 0x41567e, 160 B
      case 32:
#include "code/datCC/059_FlyerPos.inc"
      // order 060: FlyerRot (ids 33) retail 0x41571e, 80 B
      case 33:
#include "code/datCC/060_FlyerRot.inc"
      // order 061: FlyerCpit (ids 34) retail 0x41576e, 53 B
      case 34:
#include "code/datCC/061_FlyerCpit.inc"
      // order 062: FlyerColl (ids 35) retail 0x4157a3, 72 B
      case 35:
#include "code/datCC/062_FlyerColl.inc"
      // order 063: FlyerExhaust (ids 36) retail 0x4157eb, 299 B
      case 36:
#include "code/datCC/063_FlyerExhaust.inc"
      // order 064: FlyerExhaustOffset (ids 37) retail 0x415916, 147 B
      case 37:
#include "code/datCC/064_FlyerExhaustOffset.inc"
      // order 065: FlyerAI (ids 38) retail 0x4159a9, 255 B
      case 38:
#include "code/datCC/065_FlyerAI.inc"
      // order 066: FlyerNav (ids 39) retail 0x415aa8, 159 B
      case 39:
#include "code/datCC/066_FlyerNav.inc"
      // order 067: FlyerSound (ids 40) retail 0x415b47, 188 B
      case 40:
#include "code/datCC/067_FlyerSound.inc"
      // order 068: translucentCockpit (ids 41) retail 0x415c03, 15 B
      case 41:
#include "code/datCC/068_translucentCockpit.inc"
      // order 069: newMountPoint (ids 49) retail 0x415c12, 439 B
      case 49:
#include "code/datCC/069_newMountPoint.inc"
      // order 070: newHardPoint (ids 48) retail 0x415dc9, 708 B
      case 48:
#include "code/datCC/070_newHardPoint.inc"
      // order 071: hardPointDamage (ids 51) retail 0x41608d, 21 B
      case 51:
#include "code/datCC/071_hardPointDamage.inc"
      // order 072: hardPointSpecial (ids 50) retail 0x4160a2, 33 B
      case 50:
#include "code/datCC/072_hardPointSpecial.inc"
      // order 073: newHardPointExt (ids 52) retail 0x4160c3, 761 B
      case 52:
#include "code/datCC/073_newHardPointExt.inc"
      // order 074: newComponent (ids 53) retail 0x4163bc, 288 B
      case 53:
#include "code/datCC/074_newComponent.inc"
      // order 075: newConfiguration (ids 54) retail 0x4164dc, 235 B
      case 54:
#include "code/datCC/075_newConfiguration.inc"
      // order 076: newArmor (ids 97) retail 0x4165c7, 337 B
      case 97:
#include "code/datCC/076_newArmor.inc"
      // order 077: armorInfoSpecial (ids 100) retail 0x416718, 125 B
      case 100:
#include "code/datCC/077_armorInfoSpecial.inc"
      // order 078: newECM (ids 94) retail 0x416795, 194 B
      case 94:
#include "code/datCC/078_newECM.inc"
      // order 079: newBattery (ids 96) retail 0x416857, 128 B
      case 96:
#include "code/datCC/079_newBattery.inc"
      // order 080: newThermal (ids 95) retail 0x4168d7, 194 B
      case 95:
#include "code/datCC/080_newThermal.inc"
      // order 081: newMountable (ids 69) retail 0x416999, 157 B
      case 69:
#include "code/datCC/081_newMountable.inc"
      // order 082: mountInfo1 (ids 71,74,77,81,84,92,98,102) retail 0x416a36, 360 B
      case 71:
      case 74:
      case 77:
      case 81:
      case 84:
      case 92:
      case 98:
      case 102:
#include "code/datCC/082_mountInfo1.inc"
      // order 083: mountInfo2 (ids 72,75,78,82,85,93,99,103) retail 0x416b9e, 388 B
      case 72:
      case 75:
      case 78:
      case 82:
      case 85:
      case 93:
      case 99:
      case 103:
#include "code/datCC/083_mountInfo2.inc"
      // order 084: newCloak (ids 91) retail 0x416d22, 224 B
      case 91:
#include "code/datCC/084_newCloak.inc"
      // order 085: newEngine (ids 73) retail 0x416e02, 172 B
      case 73:
#include "code/datCC/085_newEngine.inc"
      // order 086: newReactor (ids 80) retail 0x416eae, 231 B
      case 80:
#include "code/datCC/086_newReactor.inc"
      // order 087: newShield (ids 83) retail 0x416f95, 203 B
      case 83:
#include "code/datCC/087_newShield.inc"
      // order 088: newModulator (ids 86) retail 0x417060, 128 B
      case 86:
#include "code/datCC/088_newModulator.inc"
      // order 089: newAmplifier (ids 87) retail 0x4170e0, 128 B
      case 87:
#include "code/datCC/089_newAmplifier.inc"
      // order 090: newCapacitor (ids 88) retail 0x417160, 176 B
      case 88:
#include "code/datCC/090_newCapacitor.inc"
      // order 091: newComputer (ids 101) retail 0x417210, 588 B
      case 101:
#include "code/datCC/091_newComputer.inc"
      // order 092: newBooster (ids 89) retail 0x41745c, 198 B
      case 89:
#include "code/datCC/092_newBooster.inc"
      // order 093: newRepair (ids 90) retail 0x417522, 150 B
      case 90:
#include "code/datCC/093_newRepair.inc"
      // order 094: newSensor (ids 76) retail 0x4175b8, 110 B
      case 76:
#include "code/datCC/094_newSensor.inc"
      // order 095: sensorMode (ids 79) retail 0x417626, 280 B
      case 79:
#include "code/datCC/095_sensorMode.inc"
      // order 096: allowVehicle (ids 118) retail 0x41773e, 1202 B
      case 118:
#include "code/datCC/096_allowVehicle.inc"
      // order 097: allowComponent (ids 119) retail 0x417bf0, 1341 B
      case 119:
#include "code/datCC/097_allowComponent.inc"
      // order 098: allowWeapon (ids 120) retail 0x41812d, 1876 B
      case 120:
#include "code/datCC/098_allowWeapon.inc"
   }
   return 0;
}
