# wb_recruit 2026-12-03 (RecruitDelegate + HostDelegate, 0x530dc0-0x535400)
- recruitDelegate_x1.cpp (530dc0, _DATA 6e2220): preflight PASS here with the explicit data address. The lead's failure was most likely the default _DATA (6e2211, mid-dword, O3; wa_recruit report). Not reproducible; no x1b needed. Line must carry `6e2220`.
- NEW PART hostDelegate_x1b.cpp 0x531110-0x531650: saveServerSettings (805 B), saveTeamAllowance (344 B), saveTransport (189 B), EXACT (try_func strict), preflight PASS (_DATA placed from fixups 0x6e244c, 676 B equal).
- Not swappable (files kept, strict exact, preflight FAIL for reason outside the part):
  - hostDelegate_x1.cpp (getVisiblePageTab..saveTransport 0x530ffc, 6 fns exact): `@$xt$16SimGui@GuiButton` (focusEdit's dynamic_cast) resolves to several retail addresses: communal typeid, needs a pin.  Request: pin/placement for xt GuiButton (lead).
  - x1b covers its tail without focusEdit; getVisiblePageTab/showPage alone (0x530ffc, 2 fns) fail data: the _DATA is the 2 page tables then retail's `prev_` buffer (updatePreview's local), so the data is not contiguous. Same for hostDelegate_x1d.cpp (fillGameTypeCombo, updatePreview 0x533084: data 0x6e234c.. then literals at 0x6e2aae, 51 B differ).
  - hostDelegate_x1c.cpp (loadMissionList, resetMissionCycling 0x5318f4, 2 fns exact): literal pool starts at 0x6e2991, mid-dword.
  - hostDelegate_x1e.cpp (onMissionChanged, onNewContentControl, onAdd, saveServerPrefs 0x5339d4, 4 fns exact): _DATA 0x6e2bae not a multiple of 4.
  These three need the whole-file swap (or the neighbour function that owns the preceding bytes).
- startServer 0x531650 675 B: 97.9% (try_func strict), REGISTERS-ONLY (-S 100%): functional.
- buildVehicleButtons 0x5319b0 561 B: 97.5% (try_func strict), permuter 3 rounds, nothing better. Retail loads &vehicleDefs (esi=0x71f860) after the setMode/array stores and the i=0 init sits elsewhere; my variants (i inside for, no defs reference) were worse (49.8%). Stop rule.
- Not worked: buildWeaponButtons, buildTeamButtons, fillTransportCombo, set{Weapon,Item}Filter, updateControls, onMessage, loadSettings, validate (drafts 15-85%), buildItemButtons (97.2% port_file), parseNumber/isNumber (earlier stop rule), Vector tail 0x535314.
- Lab proposals: none
```records
class_run:
  file: hostDelegate.cpp
  retail_range: 0x530dc0-0x535400
  runs: 2
  written: 6
  exact_swapped: 3
  exact_waiting: 12
  functional: 2
  diff: 14
  left: 20
  report: recon/notes/reports/wb_recruit_2026-12-03.md
```
