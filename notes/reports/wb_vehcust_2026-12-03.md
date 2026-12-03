# wb_vehcust report (GuiVehCustController 0x4ee000-0x4f26d8), 2026-12-03
Three new parts, all PREFLIGHT PASS (mid-dword _DATA lines, the O3 device):
- vehCustController_x3.cpp 4ef0a4 6d91b1: clearHudPrefs (171 B) EXACT (swap_preflight strict).
- vehCustController_x4.cpp 4ef28c 6d9250: loadVehicleFile, setVehicle, setNameText (876 B) EXACT. setVehicle was 95.4% (try_func strict): fix = `int none = 0; vehicle = (Vehicle *) none; ... vehicleLab_isLoaded(none, name, ...)` (retail reuses the zero in eax).
- vehCustController_x6.cpp 4f0aac 6d92a7: buildVehicleList (841 B) EXACT. Fix: inline helper `labResMgr(SimManager *m)` (findObject(2)->rm, GUESS, retail spills the manager) and `bool show = !(veh && ...)`.
DIFF / stop rule:
- 0x4f2084 onPlayerVehicle 118 B: 83.5% (try_func strict, variant: inline findPM + `m` after the factoryVehOnly test); permuter -S 90.3%. Retail keeps id spilled to the stack, m in ebp, copy in edi; not reproduced.
- 0x4f0df8 deleteCustomVehicle: register swap esi/edi for l/sel; three declaration-order variants unchanged (78.8% strict).
- Not touched (earlier stop rule/functional): labAddInventory, labUnsuitable, vehicleLab_isLoaded, hasVehExtension, determineVehicleFileExtension, selectWeaponMount. sumTeamStats 0x4ef920 / rebuildAndSelect 0x4f10c0 / onPreRender are wrong-bounded drafts (retail 3844/3393 B functions; updatePanel, onMessage), NOT WORKED (large).
Requests: apply the two fixes (setVehicle none-local, buildVehicleList helper+`show`) to vehCustController.cpp whole-file draft; header request from wa_vehcust still stands. Lab proposals: none.
```records
class_run
  file: vehCustController.cpp
  retail_range: 0x4ee000-0x4f26d8
  runs: 2
  written: 3
  exact_swapped: 0
  exact_waiting: 5
  functional: 5
  diff: 3
  left: 35
  report: recon/notes/reports/wb_vehcust_2026-12-03.md
```
