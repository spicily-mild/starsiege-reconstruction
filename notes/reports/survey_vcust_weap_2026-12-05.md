# Survey vcust_weap, 2026-12-05 (174th session)
Windows: 0x4eeb04-0x4f26d0 (GuiVehCustController, 20 functions, 11,456 B) and 0x496204-0x49a8f4 (Weapon group, 41 functions, 11,852 B; no ESPluginInstance rows fall in it).
All figures are try_func.py strict (no flag), then -S for the class; measured now, logs in work/sv_vcust_weap/measure*.log. Names are our guesses unless the source says otherwise.

## Summary
- GuiVehCustController: 5,264 B never written (updatePanel 0x4efa34, onMessage/vehiclePanelInteractions 0x4f10e0, the two static init/exit entries). 1,892 B are exact (SAME-SHAPE) in part files that are not in tools/swaps.txt and swap_preflight PASSES for them now (x3, x4, x6): the recorded blocker is stale. The rest is DIFF drafts, 6 of them REGISTERS-ONLY.
- Weapon group: about 7,700 B never written (the Weapon ctor/dtor/loadShape, 0x499204, 0x499b0c, Vector communals, TaggedClass communals); 3 functions SAME-SHAPE but not in the relink (ctor, dtor, configure); the rest DIFF drafts at their stop rules; 4 type-descriptor blocks inside _TEXT are not code.
- Records that name the best spelling (wb_weaponarray, wf_weapon_a) are NOT applied to recon/program/code/Weapon_p1.cpp: the file still measures far lower than the reports say.

## Functions: GuiVehCustController (file = vehCustController.cpp unless named)
| addr | size | name | state | strict | -S | file | note |
|---|---|---|---|---|---|---|---|
| 0x4eeb04 | 180 | labAddInventory | draft_diff | 60.9 | 95.7 | whole | not registers-only |
| 0x4eedb4 | 696 | labUnsuitable | draft_diff | 84.4 | REG-ONLY | whole | no functional.csv row |
| 0x4ef0a4 | 172 | clearHudPrefs | draft_same_shape | 100 | 100 | _x3 | not swapped; preflight PASS (data 0x6d91b1) |
| 0x4ef28c | 288 | loadVehicleFile | draft_same_shape | 100 | 100 | _x4 (also _p4b) | preflight PASS (data 0x6d9250) |
| 0x4ef3ac | 408 | setVehicle | draft_same_shape | 100 | 100 | _x4 | same part |
| 0x4ef544 | 180 | setNameText | draft_same_shape | 100 | 100 | _x4 | same part |
| 0x4ef76c | 216 | vehicleLab_isLoaded | draft_diff | 77.8 | REG-ONLY | whole | |
| 0x4ef920 | 276 | sumTeamStats | draft_diff | 51.4 | 84.6 | whole | |
| 0x4efa34 | 1872 | updatePanel | unwritten | | | | declared in vehCustController_p.h; layout notes there |
| 0x4f0184 | 1696 | calculateVehicleStats | draft_diff | 86.6 | 96.0 | _q4 | 5 spellings, stop rule; FPU control call explicit |
| 0x4f09ec | 52 | hasVehExtension | draft_diff | 91.3 | REG-ONLY | whole | |
| 0x4f0a20 | 76 | determineVehicleFileExtension | draft_diff | 96.7 | REG-ONLY | whole | |
| 0x4f0aac | 844 | buildVehicleList | draft_same_shape | 100 | 100 | _x6 | preflight PASS (data 0x6d92a7); whole-file copy is 88.0 |
| 0x4f0df8 | 348 | deleteCustomVehicle | draft_diff | 78.8 | REG-ONLY | whole | |
| 0x4f10e0 | 3364 | onMessage (vehiclePanelInteractions) | unwritten | | | | slot 51, Responder thunk 0x4f26d0 jumps here |
| 0x4f1e04 | 412 | onPreRender | draft_diff | 77.0 | 87.3 | whole | |
| 0x4f1fa0 | 228 | selectWeaponMount | draft_diff | 92.3 | 93.6 | _x2 | whole-file copy is 83.3 |
| 0x4f2084 | 120 | onPlayerVehicle | draft_diff | 62.1 | 85.1 | whole | |
| 0x4f26b4 | 12 | static init of labInventory | unwritten | | | | variable is defined in the draft; startup-table entry, not measurable by try_func |
| 0x4f26c0 | 16 | static exit of labInventory | unwritten | | | | same |

## Functions: Weapon group (file = Weapon_p1.cpp unless named)
| addr | size | name | state | strict | -S | file | note |
|---|---|---|---|---|---|---|---|
| 0x496204 | 128 | WeaponArray::WeaponArray | draft_same_shape | 100 | 100 | Weapon_p1 | ctor: vtable and thunks need the whole file (C30) |
| 0x4962a0 | 80 | WeaponArray::~WeaponArray | draft_same_shape | 100 | 100 | Weapon_p1 | same (C30) |
| 0x496434 | 192 | WeaponArray::processQuery | draft_diff | 56.0 | 60.0 | Weapon_p1 | wb draft tools_wb_weaponarray/Weapon_p1_wb.txt measures 96.0 / 98.7, not applied |
| 0x4964f4 | 244 | WeaponArray::configure | draft_same_shape | 100 | 100 | Weapon_p1 | W-062 (Vector<MountInfo>& parameter instantiates communals in includers); no swap line; not preflighted |
| 0x496870 | 356 | WeaponArray::selectBest | draft_diff | 60.5 | 92.1 | Weapon_p1 | best txt 68.4 / 92.1; retail spills this, idx in esi |
| 0x4969d4 | 252 | WeaponArray::inspectRead | draft_diff | 19.5 | 29.9 | Weapon_p1 | best txt tools_wf_weapon_a 82.4 / 94.5 |
| 0x496ad0 | 452 | WeaponArray::inspectWrite | draft_diff | 55.5 | 80.4 | Weapon_p1 | best txt 58.7 / 86.0; list address kept in a register |
| 0x496e58 | 76 | WeaponGroup::next | draft_diff | 93.0 | 98.6 | Weapon_p1, weaponArray_p5 | stop rule (modulo result register) |
| 0x496ea4 | 84 | WeaponGroup::prev | draft_diff | 93.7 | 98.7 | Weapon_p1, weaponArray_p5 | same |
| 0x496f88 | 644 | WeaponArray::command | draft_diff | 75.5 | 85.9 | Weapon_p1 | wb draft 90.7 / 99.0 (case order a,c,b), not applied |
| 0x497310 | 92 | WeaponArray::getMaxRange | draft_diff | 59.2 | 87.3 | Weapon_p1 | 7 spellings, loop register |
| 0x4973b0 | 76 | WeaponArray::removeMultiplier | draft_diff | 93.6 | 97.9 | Weapon_p1 | 9 spellings |
| 0x4974a0 | 48 | Vector communal (find/clear helper) | unwritten | | | | communal template function; no body in any file (scan said draft) |
| 0x4974d0 | 28 | Vector communal (ctor) | unwritten | | | | same |
| 0x4974ec | 152 | Vector communal | unwritten | | | | same |
| 0x497584 | 48 | Vector communal | unwritten | | | | same |
| 0x4975b4 | 28 | Vector communal (ctor) | unwritten | | | | same |
| 0x4975d0 | 156 | Vector communal | unwritten | | | | same |
| 0x49766c | 92 | type descriptor data | not_code | | | | data in _TEXT (no instruction sense); Weapon_p1 head names it |
| 0x4976c8 | 96 | type descriptor data | not_code | | | | same |
| 0x497728 | 40 | WeaponCollisionImage implicit dtor | unwritten | | | | calls ~SimCollisionImage; no body |
| 0x497760 | 80 | type descriptor data | not_code | | | | Vector<HardPoint> RTTI per W-062 |
| 0x4978a4 | 180 | Vector find/addUnique/remove helpers | unwritten | | | | no callers found (wd_weapon report) |
| 0x497b2c | 544 | Weapon::renderQuery | draft_diff | 93.9 | 97.5 | Weapon_uf1 | ebp/edi roles swapped; header wants SimRenderQueryImage |
| 0x497d98 | 744 | Weapon::loadShape (slot 23) | unwritten | | | | needs an inline ESPluginInstance ctor in Weapon.h (wg_weapon_a); sibling Weapon_z2 (loadFlashShape, swapped) and DropPod::loadShape |
| 0x498188 | 364 | Weapon::Weapon(int) | unwritten | | | | ctor, C30 |
| 0x4982f4 | 108 | Weapon::~Weapon | unwritten | | | | dtor, C30 (scan wrongly named herc_p1) |
| 0x498420 | 68 | Weapon::attachToReactor | draft_diff | 60.9 | 82.6 | weaponArray_p1 | blockers row: usesReactor inline test, recorded best 88.9 not in the file |
| 0x498464 | 48 | Weapon::detachFromReactor | draft_diff | 77.8 | 77.8 | weaponArray_p1 | same |
| 0x498c40 | 824 | weaponFireDirect | draft_diff | 96.4 | 96.8 | weaponArray_rg1 | stop rule (wf, 2026-12-03); _ug1 has no such symbol |
| 0x498f78 | 652 | weaponFireHoming | draft_diff | 83.9 | 90.5 | weaponArray_ug1 | one run |
| 0x499204 | 2312 | Weapon::sub_499204 (aimPoint, guess) | unwritten | | | | no body anywhere; only callers (vehicle, HudAimRet) |
| 0x499b0c | 1256 | unnamed (ESBeam/projectile side) | unwritten | | | | fresh |
| 0x49a310 | 736 | WeaponEffectList::update | draft_diff | 95.7 | REG-ONLY | Weapon_p27 | not swapped, no functional.csv row |
| 0x49a6b8 | 104 | static init (weaponEffectRng, TaggedClass tag) | unwritten | | | | wf_tagged: BSS ownership of 0x7204c4/0x7208c0 open |
| 0x49a720 | 28 | static exit | unwritten | | | | same |
| 0x49a73c | 120 | type descriptor data | not_code | | | | data in _TEXT |
| 0x49a7b4 | 88 | TaggedClass<WeaponArrayMountEvent> create | unwritten | | | | communal (wf_tagged); default ctor must be inline-visible |
| 0x49a80c | 28 | TaggedClass dump | unwritten | | | | communal |
| 0x49a828 | 8 | TaggedClass initPersistFields | unwritten | | | | communal |
| 0x49a830 | 196 | descriptors + deleting dtor of TaggedClass<WeaponArrayMountEvent> | not_code | | | | descriptor block (Weapon_p1 head); the dtor part is communal |

## Next units
1. fresh_write, 5,236 B: GuiVehCustController updatePanel 0x4efa34 + onMessage 0x4f10e0 (+ statics 28 B). Layout and declarations exist (vehCustController_p.h); nothing else is needed first. Largest unwritten pair.
2. fresh_write, 3,568 B: Weapon 0x499204 (2,312) and 0x499b0c (1,256). Callers known; no Tribes name checked here (run sources.py first).
3. spelling_round, 2,756 B: weaponFireDirect 0x498c40 (96.4), weaponFireHoming 0x498f78 (83.9), renderQuery 0x497b2c (93.9), WeaponEffectList::update 0x49a310 (REG-ONLY). Not the big DIFFs: those sit at stop rules.
4. swap_ready, 1,892 B: vehCustController_x3 (0x4ef0a4), _x4 (0x4ef28c, 0x4ef3ac, 0x4ef544), _x6 (0x4f0aac). Preflight PASS now with data 0x6d91b1, 0x6d9250, 0x6d92a7; needs the lead's swaps lines and one check_state (not run here). Drop _p4b (covered by _x4).
5. model_first, 1,696 B: calculateVehicleStats 0x4f0184 (86.6 / 96.0): needs a model of the register assignment of the first engine term (ebp holds `this`); five spellings done. Not listed: header_first Weapon ctor/loadShape/dtor 1,216 B (needs ESPluginInstance ctor in Weapon.h, C30).

## Stale records
- tables/blockers.csv row "vehCustController_p4b.cpp (loadVehicleFile 0x4ef28c)": says p8c blocks the part (data order). RESOLVED by r13_155 (PROGRESS_LOG ~6948: _p1 defines the 0x6d9098 template, q1-q3 swapped); x3/x4/x6 preflight PASS on 2026-12-05.
- tables/class_runs.csv row 35 ("0x4f0184 unwritten") and the head comment of vehCustController.cpp: calculateVehicleStats is written (vehCustController_q4.cpp, 86.6 strict).
- Weapon reports (wb_weaponarray: processQuery 96.0, command 90.7; wf_weapon_a: inspectRead 82.4) describe drafts in tools folders; recon/program/code/Weapon_p1.cpp itself measures 56.0 / 75.5 / 19.5 (the wb request "replace Weapon_p1.cpp" is not done).
- tables/blockers.csv row weaponArray_p1.cpp (attach/detachFromReactor): best spelling 88.9 / 91.7; the files measure 60.9 / 77.8.
- tables/functional.csv has no rows for the REGISTERS-ONLY functions (labUnsuitable, isLoaded, hasVehExtension, determineVehicleFileExtension, deleteCustomVehicle, WeaponEffectList::update).
- open_functions.py `state`/`files` is wrong for 0x4974a0-0x497584, 0x49766c-0x497760, 0x4978a4, 0x4982f4, 0x499204, 0x49a830 (text hits in comments, no body).
- Lead in the task text: fireGroup 0x49557c lies outside both windows (Weapon_p1a/b, swapped); not measured.

## Not covered
Weapon ctor/dtor/configure were not run through swap_preflight (whole-file draft, no part). The 0x4974a0-0x4975d0 communals were identified by shape only (Vector template members), not matched to a template. No Tribes search for 0x499204/0x499b0c.
