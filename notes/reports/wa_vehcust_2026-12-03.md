# wa_vehcust report (GuiVehCustController 0x4ee000-0x4f26d8), 2026-12-03
No function exact, nothing swappable. Existing whole-file draft recon/program/code/vehCustController.cpp.
- hasVehExtension 0x4f09ec: 93.6% (try_func strict, name-pointer spellings); permuter: -S 100% register-only (functional). Retail keeps `name` in ebx: lea ebx,[ebx+eax-4].
- determineVehicleFileExtension 0x4f0a20, labUnsuitable 0x4eedb4, vehicleLab_isLoaded 0x4ef76c, deleteCustomVehicle 0x4f0df8: -S 100% (functional, register-only); strict 96.7/84.4/77.8/78.8%.
- selectWeaponMount 0x4f1fa0: 92.3% (try_func strict) in recon/program/code/vehCustController_x2.cpp (kept, NOT swapped, needs weaponGroupIds data 0x6d913c and a header fix). Local LabWeapons2::mountAt with `if (i >= size) return 0; else return &mounts[i];` helped (83.3 -> 92.3); remaining: cmp/jl order of the range test; list->labInventory at +0x30c in vehCustController_p.h's stale GuiCompList (808 B) but retail +0x320 (guiCompList_p.h has it); arg load order of buildComponentList.
- labAddInventory 0x4eeb04: draft 95.7% (-S), strict 60.9%; pointer-walking spelling worse (52.2%); stop rule.
Header request: vehCustController_p.h GuiCompList stand-in is stale (inventory at +0x30c, should be +0x320; use guiCompList_p.h).
Lab proposals: none.
```records
header_request
  header: vehCustController_p.h
  change: GuiCompList stand-in (808 B) puts labInventory at +0x30c; retail selectWeaponMount 0x4f1fa0 writes +0x320 (guiCompList_p.h inventory); use that header; LabWeapons::mountAt range test as `if (i >= size) return 0;`
  evidence: funcdiff of 0x4f1fa0 (92.3% with local mountAt fix)
class_run
  file: vehCustController.cpp
  retail_range: 0x4ee000-0x4f26d8
  runs: 1
  written: 0
  exact_swapped: 0
  exact_waiting: 0
  functional: 5
  diff: 2
  left: 40
  report: recon/notes/reports/wa_vehcust_2026-12-03.md
```
