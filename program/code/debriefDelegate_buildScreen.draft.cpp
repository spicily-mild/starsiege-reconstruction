// Reconstruction (retail 1.000), Starsiege-only DRAFT, NOT COMPILED, NOT MEASURED (0% match claimed): SimGui::DebriefDelegate::buildScreen, retail 0x542738 (1,796 B).
// GUESS name 0.2 (header debriefDelegate_p.h). Structure read from the retail Ghidra export (gfn.py 0x542738); no try_func run was made (time box).
// What it does (reconstruction): if gSaveGame.campaign (0x74c2fc) +0x14 byte is set, it clears the five inventories of this delegate (inv0..inv4, Inventory::clear 0x55497c),
// takes the campaign inventory of the current mission name (gMissionBriefInfo +0x10 -> Campaign::getInventory 0x554a98) of gSaveGame (inv at DAT_0074c2fc) and of
// gSaveGame2 (0x74d9f0), then:
//  1. for 0x400 b-entries: inv4.b[i] = camp.b2[i] + camp.b3[i]; if findComponentDefinition(i) (0x4192a8) exists and its +0x10 <= campaign+0xfe7c, the surplus
//     (cur.b[i] - camp.b2[i] - other.b[i]) goes into inv0.b[i] when both other counts are <1, else into inv1.b[i]; same for the second source (0x74c734 / 0x74de28).
//  2. same for 0x100 a-entries with findWeaponData (0x49839c, +4 level).
//  3. clear campaign+0xe944 and +0xd414 inventories; for 0x40 c-entries with findVehicleDefinition (0x4670c0, +0x64 level): shortfall into inv.c.
//  4. for the four vehicle blobs (blobs[i] of gSaveGame2 at 0x74d9d0/d4 vs gSaveGame 0x74c2dc/e0): loadVehicleFromMemory both; move the pilot flag, the vehicle
//     type count, per-slot component (getComponent +0x1ca shorts, up to the def's +0x118 count) and weapon (+0xfd area, 16 bytes) counts into inv1..inv3 ; delete both vehicles (vtbl +0x1c, 3).
//  5. for 0x20 d-flags: if gSaveGame campaign d[i] set and gSaveGame2 d[i] clear and SaveGame::findPilot(i) (0x556cdc) +0x10 set: inv2.d[i] = 1.
// Not written as C++ because the Campaign layout (+0x14, +0xd414, +0xe944, +0xed54, +0xfe7c) is not in recon/include (needs a header request: Campaign members).
#include "debriefDelegate_p.h"
namespace SimGui
{
void DebriefDelegate::buildScreen()
{
   // NOT WRITTEN: see the comment above
}
}
