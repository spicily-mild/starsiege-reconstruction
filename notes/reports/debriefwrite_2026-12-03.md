# debriefwrite 2026-12-03 (buildScreen 0x542738)
Result: NOT WRITTEN as matching C++ (0% , time box 11 min). Draft with the full behavioural description: recon/program/code/debriefDelegate_buildScreen.draft.cpp (body empty).
Blocker: Campaign layout (+0x14 flag, +0xd414/+0xe944 inventories, +0xed54, +0xfe7c level) absent from recon/include; header request below. Structure of the five loops is in the draft comment.
Callees: Inventory::clear 0x55497c, Campaign::getInventory, findComponentDefinition 0x4192a8, findWeaponData 0x49839c, findVehicleDefinition 0x4670c0, loadVehicleFromMemory, SaveGame::findPilot 0x556cdc.
## Lab proposals
none
```records
header_request
  header: SaveGame.h
  change: declare Campaign members at +0x14 (bool active), +0xd414, +0xe944 (Inventory), +0xd824/+0xed54 (int[1024] pair), +0xfe7c (int level)
  evidence: buildScreen 0x542738 reads them through DAT_0074c2fc (gSaveGame.campaign)
log
  session: debriefwrite 2026-12-03
  text: buildScreen 0x542738 only described, not written (time box); draft in debriefDelegate_buildScreen.draft.cpp
```
