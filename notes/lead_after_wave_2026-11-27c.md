# Lead, after the wave 2026-11-27c (volumetric, headanimate, irchelpcontr, ynbutton[Opus], vehiclerende)
Wave args: recon/notes/classruns_2026-11-27c_args.json (dlgchat left out: wave_items said CHECK THE RANGE; VehicleRenderImage took its place).
Done earlier (checked 2026-11-27 morning): missionBrief note steps 1-3 and 6 (header moved, netStats/esCSDelegate renames).

Owner's "All" (79th session): after the wave's wrap-up, one item at a time, one full check for the lot:
1. savegame renames (recon/notes/reports/savegame_2026-11-27.md, Requests): vehicle_p2ha `pilotTable.find` / `_pilotTable` ->
   gSaveGame.findPilot (0x556cdc) / gSaveGame (0x74c16c); SaveGame_p1 `currentRaceName` -> gSaveGame.pilot.race; a `_hudExtra` owner for
   0x74d85c; then SaveGameRest_p2.cpp for p2a+p2b and p3_with_globals for p3. Was-comments + tables/placeholder_names.csv rows.
2. inputConfigPlugin_p1/p2/p3.cpp -> file names after their contents (Database, ProbeA, ToggledSystem; names are guesses) with
   swaps lines; report recon/notes/reports/inputconfigp_2026-11-27.md requests 1-4, 6 (private header inputConfigPlugin_p.h; vehicle_p.h
   ProbeA/ToggledSystem layout; Obj9c8 = ShieldEffectList; Weapon_c reactorAttach/Detach = ShieldEffectList::add/remove; esMain_p.h Database).
3. missionBrief step 4 header request: vehCustController_p.h:80 stand-in struct -> include missionBrief_p.h, `campaignName` -> `planet`
   (vehCustController.cpp:353, vehCustController_p4.cpp:10, swapped); recruitDelegate_p.h:35-36 gMissionInfo_rd -> same object.
4. Leftovers: missionBrief step 5 (rest of file 0x552f78-0x553650) = a class-run item; button delinker lead; GuiIRCAwayControl 0x4bf698.
