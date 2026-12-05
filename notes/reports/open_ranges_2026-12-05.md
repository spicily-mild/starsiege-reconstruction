# Open ranges, 2026-12-05 (174th): what the unstarted bytes of the 18 largest groups really are

Runs: survey wf_30e6c81f-bf8 (18 surveyors; script `recon/notes/workflow_survey_2026-12-05.js`), verify wf_f1378624-5ed, wf_4830756e-30f and
wf_1cd62ece-a81 (19 verifiers told to refute; `workflow_survey_verify_2026-12-05.js`). 40 agents with the three record-repair agents, all
Sonnet 5.5 (named in the scripts), 9,154k cost units, at most 37 requests and 115k of context per agent. No bytes by design.
Per function: `open_ranges_2026-12-05.csv` (922 rows; column `verified`: y = a verifier's own measurement or file reading confirmed the row,
`was STATE` = the verifier's result replaced the survey's, `not verified` = it could not check it, empty = not sampled). One report per
group: `survey_<tag>_2026-12-05.md`. The join and its checks: `scripts/probes/survey_table.py`.

## Why
The plan review of 2026-12-05 found 697,292 B of the 780,800 unstarted bytes inside ranges of class runs already recorded, owned by no item
of the order of work, and no figure for what those bytes are. The owner accepted the proposal to rank the Next list by where the bytes are.

## Method
Each surveyor took the functions the status table calls `unstarted` in its window(s), read the records and the files, and ran strict
`try_func.py` (and `-S` on a difference) on every function with a body in an unswapped recon file. States: unwritten (no body anywhere),
draft_diff, draft_same_shape (strict SAME-SHAPE, not in the relink), not_code (type descriptors, end blocks), not_checked.
Checks on the result: (1) every returned row is a row of `tables/match_status.csv`, `unstarted`, with the table's size: 0 rows refused.
(2) Coverage: 922 of the 924 unstarted functions of the 27 windows came back (missing: one of 1,252 B labelled ESPluginInstance, one of
8 B). (3) A text scan (`scripts/probes/open_functions.py`) named an unswapped file for 101 functions (61,760 B) that surveyors called
unwritten. Verifiers read those files: every one was a "not written" list entry, a declaration, a caller's comment or a range bound; the
scan was wrong (its gate had missed: 34 of 89). (4) Verifiers re-measured the six largest drafts of each group, searched the five largest
"unwritten" rows by name and string, and checked the not_code rows: 307 rows (342,568 B, 73% of the surveyed bytes), 283 stand, 17 changed
state (1,232 B: two type-descriptor blocks taken for functions, 14 thunks, one 72 B draft), 7 could not be checked (2,652 B). One draft
figure fell: Tank 0x42ff44 is 86.2% strict, not 18.7% (the surveyor had measured another symbol). One verifier (flyer) returned another
group's rows and was run again.

## Result (469,756 B = 60.2% of all unstarted bytes)
| state | functions | bytes | share |
|---|---|---|---|
| unwritten: no body anywhere in recon | 461 | 178,436 | 38.0% |
| draft with a difference | 289 | 253,824 | 54.0% |
| strict SAME-SHAPE, not in the relink | 123 | 30,428 | 6.5% |
| not code (type descriptors, end blocks) | 39 | 6,740 | 1.4% |
| not checked, or a draft that no longer compiles | 10 | 328 | 0.1% |

- Of the unwritten bytes, 126,280 B are 58 functions of 1 KB or more (Debrief 0x543478 alone 14,764 B).
- Of the drafts with a difference: 58 functions (44,648 B) are at 95% strict or more; 14 (4,704 B) differ only in registers or slots
  (`-S` 100%). By the surveyors' class of the first difference: register 53,476 B, slot or frame 47,116 B, shape 65,152 B, order 7,676 B,
  not classed 79,440 B. Two drafts hold 48,112 B: DatPlugin consoleCallback 0x41092c (32,680 B, 74.6% strict, 98.1% under -S) and
  HercPlugin consoleCallback 0x4a5268 (15,432 B, 49.9%).
- Not surveyed: 311,044 B. Of it fearPlugin consoleCallback 47,668 B (156 of 159 cases exact, known), toolPlugin 13,904 B (`functional` by
  decision), PlayerManager processEvent 6,660 B, the class queue 20,448 B, 11,488 B in no list; the rest in about 230 groups under 9 KB.

## Per group, and the units the surveyors propose (their bytes; units of one group may overlap)
Kinds: fresh_write (never written: a matcher can write it now), spelling_round (a draft within reach), model_first, header_first,
swap_ready (exact, placement only), whole_only (counts only when a whole giant or file is exact), toolchain, park.

| survey | functions | bytes | unwritten | draft_diff | draft_same_shape | not_code | not_checked | draft_broken | functional |
|---|---|---|---|---|---|---|---|---|---|
| veh_b | 94 | 44368 | 13676 B (42) | 27740 B (39) | 1332 B (5) | 1620 B (8) |  |  |  |
| shape_cam | 60 | 35116 | 3652 B (6) | 25960 B (37) | 5392 B (16) | 112 B (1) |  |  |  |
| dat | 14 | 34088 | 1032 B (10) | 32680 B (1) |  | 376 B (3) |  |  |  |
| flyer | 52 | 31892 | 23416 B (35) | 7232 B (11) | 1144 B (4) |  | 100 B (2) |  |  |
| veh_a | 33 | 29736 | 24120 B (15) | 5616 B (18) |  |  |  |  |  |
| deleg | 68 | 29136 | 1360 B (21) | 21968 B (22) | 5320 B (22) | 388 B (2) |  | 100 B (1) |  |
| ai_nav | 30 | 27996 | 412 B (5) | 26876 B (22) | 372 B (2) | 336 B (1) |  |  |  |
| hudm_b | 92 | 25696 | 512 B (63) | 22664 B (14) | 2148 B (8) | 372 B (7) |  |  |  |
| tank | 55 | 25672 | 13904 B (30) | 11480 B (22) | 100 B (1) | 188 B (2) |  |  |  |
| herc | 65 | 24232 | 17248 B (37) | 5368 B (12) | 964 B (5) | 524 B (4) | 128 B (7) |  |  |
| vcust_weap | 61 | 23308 | 10984 B (22) | 9396 B (26) | 2344 B (8) | 584 B (5) |  |  |  |
| lists | 83 | 21540 | 7412 B (32) | 6316 B (9) | 7812 B (42) |  |  |  |  |
| hercf | 45 | 21308 | 21004 B (42) | 304 B (3) |  |  |  |  |  |
| hudb | 69 | 21144 | 10688 B (46) | 9016 B (17) | 1440 B (6) |  |  |  |  |
| hudm_a | 58 | 20964 | 868 B (34) | 18772 B (22) | 1324 B (2) |  |  |  |  |
| proj | 28 | 18272 | 11036 B (15) | 6932 B (12) |  | 304 B (1) |  |  |  |
| hercplug | 11 | 17992 | 552 B (4) | 15504 B (2) |  | 1936 B (5) |  |  |  |
| debrief | 4 | 17296 | 16560 B (2) |  | 736 B (2) |  |  |  |  |
| all | 922 | 469756 | 178436 B (461) | 253824 B (289) | 30428 B (123) | 6740 B (39) | 228 B (9) | 100 B (1) |  |

| survey | kind | bytes | what | addresses | needs | why |
|---|---|---|---|---|---|---|
| hercf | fresh_write | 14000 | Herc float code 0x49c5b0-0x4a0e8c unwritten functions (excluding blocked ones) |  |  | no bodies anywhere, no strings; Tank twins can lead; matcher can write now |
| flyer | fresh_write | 11768 | Write 0x43b290-0x43d904 (12 functions) from scratch | 0x43b290 0x43b53c 0x43bb64 0x43bc88 0x43bd18 0x43bfec 0x43c148 0x43c410 0x43c7d4 0x43cce8 0x43d068 0x43d904 | member names in flyer_ub.h and flyer_rc.h; split into 2-3 briefs | no body anywhere; tick and rc3 only call them by name |
| veh_b | fresh_write | 11464 | Write explode 0x4728fc, readPacketControlled 0x4766cc, sub_470894 and playOrderSound 0x4799f8 |  | nothing new; head comments of vehicle_m2.cpp, vehicle_p0.cpp and vehicle_p1.cpp hold the structure notes | no body anywhere, callees named; readPacketControlled is the reader twin of the swapped writer 0x47621c |
| hudm_b | fresh_write | 9664 | AimReticle drawNavPoint 0x51d428 + drawContacts 0x51ca50 + drawMarkers 0x51c474 + loadMode 0x51f69c |  | Keep the W-023 ESNavMarker stand-in. Use the fork names. | The drafts are first drafts that were never iterated, at 21.6%, 33.1%, 43.1% and 63.3% strict (drawNavPoint is a quarter written). A matcher can rewrite them from retail now, starting with sources.py. |
| lists | fresh_write | 6772 | GuiCompList 0x4e9b0c, 0x4e87c8, 0x4e8c84 |  |  | never written; layout in guiCompList_p.h |
| tank | fresh_write | 6684 | Hull-collision chain: write 0x42df20, 0x42df24, 0x42e070, 0x42e15c, 0x42e37c and 0x4316a4, and finish the 0x42dafc draft |  | nothing; tank_vj1 is the start | Mostly never written, floating-point code, one chain of callers. |
| veh_a | fresh_write | 6480 | 0x468078, 0x468950, 0x469938, 0x469fa0, 0x46a88c | 0x468078 0x468950 0x469938 0x469fa0 0x46a88c | nothing first | Never written. Literals 0x6c5c3c-0x6c5cb8 are mid-dword, so the part 0x468078-0x46a71c swaps only when all of it is exact. |
| veh_a | fresh_write | 6156 | inspectRead, inspectWrite, slot 27 | 0x46d6c4 0x46dad4 0x46e174 | vehicle_m3.h layout | Never written. inspectWrite's literals at 0x6c5e9b also block the swap of the exact 0x46fe20, 0x46fe98 and 0x46ff84. |
| herc | fresh_write | 5932 | Turret middle: 0x443778 onSimMessageEvent, 0x443814 onSimDamageEvent, 0x443bb4, 0x444dd8 tick, 0x4453d8, 0x445480, 0x4455e0, 0x445a58, 0x445c9c, 0x445fc8 loadFireAI, 0x4461e0 | 0x443778-0x4461e0 (11 functions) | nothing written yet; several touch the shared string/table pool, so a merged part or whole file; Tribes turret.cpp is a different class, structural hint only | never attempted, largest open block of the Turret window |
| veh_a | fresh_write | 5920 | baseMessageEvent and baseActionEvent | 0x46ab2c 0x46b6f8 | nothing first | Never written. Herc, Tank and Flyer files already call them. |
| veh_b | fresh_write | 5668 | Finish Vehicle::unpackUpdate 0x47fd5c |  | read the asm: Ghidra inverts the isFlagged nesting; slot-loop register order (vehcunpack) | only the first part is drafted (strict 30.6); it counts only when the whole function is exact |
| herc | fresh_write | 5612 | Herc initFromDefinition and unpackUpdate | 0x4a1c24, 0x4a3c1c | Tank/Flyer twin lookup by sources.py (definition_reads_retail.csv shows the shared fields; packUpdate draft 0x4a3920 is the pair) | never written; two big functions in a drafted file, twins exist in the siblings |
| proj | fresh_write | 5544 | move 0x449b70, tick 0x44a8c8, 0x44b1fc |  | merge projectile_ve.h members into projectile_p.h | never written; capped out of the earlier runs |
| vcust_weap | fresh_write | 5264 | GuiVehCustController updatePanel 0x4efa34 + onMessage 0x4f10e0 (+ statics 0x4f26b4/0x4f26c0) | 0x4efa34 0x4f10e0 0x4f26b4 0x4f26c0 | nothing; layout and declarations are in vehCustController_p.h | never written; largest unwritten block of the item; slot 51 message handler |
| flyer | fresh_write | 5048 | Write 0x43ec28 and unpackUpdate 0x440d30 | 0x43ec28 0x440d30 | nothing; packUpdate 0x4409dc is swapped | no body |
| hudb | fresh_write | 4896 | Render group 0x50ff94, 0x5101bc, 0x5102fc, 0x510840, 0x510df4, 0x510fb8 |  | HudMapView member declarations in hudBase_p.h | No draft anywhere; map maths with unknown fields, start from the header. |
| proj | fresh_write | 4452 | ssApplyRadiusDamage 0x44bfc8, spawnExplosion 0x44c83c, readInitialPacket 0x44e54c |  | readInitialPacket can follow the vf2 draft | never written; skipped for budget |
| hudb | fresh_write | 4072 | flushMapView 0x512b94, onMouseDown 0x5121bc, 0x512a88, centerInParent 0x50e35c, drawIconPlain 0x50d6b8, drawIconBitmap 0x50d9b8 |  | hudBase_p.h declarations | Never written anywhere. |
| hudm_b | fresh_write | 3952 | HudMtrWeapDisplay onRender 0x51fea8 + onPreRender 0x51fd94 |  | Nothing beyond the recorded cause for onPreRender. | Strict is 48.0% for onRender and 69.9% for onPreRender, with 83.8% and 80.8% under -S. onPreRender has a recorded cause: ebx held for target->systems, and the x extent computed into a stack temp before y. Finishing both lets the WeapDisplay whole file go in with its exact ctor 0x51fab4. |
| flyer | fresh_write | 3900 | Write 0x439c6c, 0x43a1a4, 0x43a9f0, 0x439c24 | 0x439c24 0x439c6c 0x43a1a4 0x43a9f0 | nothing | no body |
| vcust_weap | fresh_write | 3568 | Weapon 0x499204 and 0x499b0c | 0x499204 0x499b0c | sources.py check of Tribes names first | no body in any file; callers exist in vehicle and HudAimRet |
| shape_cam | fresh_write | 3408 | SimCameraEasy tickMode1 0x40a9c0 and tickMode23 0x40a51c |  |  | declared in simCameraEasy_p.h but no body anywhere; float heavy; tickMode0 and tickMode4 frame temporaries are the known risk |
| veh_a | fresh_write | 3220 | constructor, destructor, findVehicleDefinition | 0x4670c0 0x4670f8 0x4679ec | decision on the end-block template instances | Never written. The dtor uses Vector template instances from the file end block, so it is probably whole_only. |
| herc | fresh_write | 2936 | Turret inspectRead, inspectWrite, packUpdate, unpackUpdate | 0x444100, 0x444358, 0x444538, 0x444824 | Herc/Tank pack/unpack drafts as a model | never written; same pattern as the Herc net functions |
| tank | fresh_write | 2472 | unpackUpdate 0x435e5c |  | nothing | No body; packUpdate and readPacketControlled are near-exact guides. |
| veh_a | fresh_write | 2344 | setTarget and the fire-mask handler | 0x46f30c 0x4704a4 | nothing first | Never written. setTarget builds events inline and emits communals. |
| herc | fresh_write | 1284 | Turret merged part 0x442e20-0x4435dc: write 0x4431b0, fix findDef, then swap fnResolve/onAdd/onRemove (already exact) | 0x442e20, 0x443020, 0x4431b0, 0x44347c, 0x443510 | 0x4431b0 written (about 10 stand-ins) and findDef at 100 (now 61.9); processArguments 0x443054 is already swapped | 552 B are exact but blocked by the mid-dword string pool; the merged part unblocks them |
| hercplug | fresh_write | 916 | GWTreeView functions | 0x4a95e4 0x4a96dc 0x4a9724 | read gwTreeView_p.h and Tribes GWTreeView.h | header exists, Tribes twin, never written |
| hercf | fresh_write | 668 | Herc::reset 0x49ab04 |  |  | named, never written |
| ai_nav | fresh_write | 460 | Vector<Point2F> and Vector<SpecialPoint> template instances 0x4879e0-0x487b10 |  | check sibling Vector<T> instance spellings | never written, small |
| hercplug | fresh_write | 424 | SelectionSet dtor | 0x4a943c | SelectionSet layout | member offsets known from report; no body |
| hercplug | fresh_write | 128 | three small dtors/helper | 0x4a93f8 0x4a9414 0x4a9aa8 | TU placement decision | tiny, batch with SelectionSet |
| ai_nav | header_first | 11000 | Navigation 0x484464-0x487380 plus ctor/dtor (search, expandNode, expandCell, addLink, addNode, removeNode, build, makeNoise, ctor, dtor) |  | navigation.h requests (placeAtDropPoint SimSet, NavCostFn order, cellOf helper), then spelling rounds | ctor and dtor are same-shape but swap only with the exact addLink/addNode/removeNode run; most bodies are 20-70 percent strict |
| hudb | header_first | 1968 | Declare the label and icon free functions as HudMapView members, then spelling rounds |  | hudBase_p.h change request | labelOverlapOf, placeAllLabels, labelPlace, measureLabel, projectAndPlace, drawIcon, drawAllIcons are drafts at 89-99 percent under -S that sit in free-function form. |
| debrief | header_first | 1796 | Write buildScreen 0x542738 |  | Campaign members at +0x14,+0xd414,+0xe944,+0xed54,+0xfe7c in recon/include | behaviour is fully described in the draft comment; only the layout is missing |
| veh_b | header_first | 1680 | Header requests for sub_471854 (damage event handler) |  | the vehicle_p.h and esDamage changes listed in we_veh_b; the draft is a .txt outside code/ | strict 54.7, -S 87.1; the header requests block it |
| lists | header_first | 324 | Vector<Component*> instances, inline virtuals, thunks 0x4ea9f8-0x4eab34 |  | Vector<T> group part | template communals of file tail, comment only |
| dat | model_first | 32680 | consoleCallback: model of inline VehicleDefinition ctor store order and spill-slot order (newHerc/Tank/Drone/Flyer, newFormation, allowVehicle) | 0x41092c | a model of the compiler's inline-ctor store order and spill slot allocation | whole function counts only when all cases and frame match; one shared cause for four cases plus frame +36 B |
| tank | model_first | 5004 | Steering block 0x4338c8, 0x433d9c, 0x434bf0, 0x432e54 |  | Pin the Vehicle turn-rate inline (blockers.csv: aiManeuver_p35, p17, p29, Herc sites) first | The turn-rate inline blocks 0x43372c and 0x4338c8 and the Herc twins as well. |
| hudb | model_first | 4484 | iconFill 0x50d438 then collectIconsAll 0x50e8ec |  | iconFill as a real function | collectIconsAll is a 12.0 percent draft with free stand-ins; rewrite from the decompile after iconFill exists. |
| hercf | model_first | 3184 | Turn-rate inline sites 0x49d1fc, 0x49feb0, 0x4a11ec |  | model of the double +0x204 load | blockers.csv: 99 spellings, retail double load of Vehicle::def; needs a model of that compiler behaviour |
| ai_nav | model_first | 2184 | sub_426ca4, sub_426e54, sub_4270b8 (Vehicle turn-rate inline) |  | model of the second Vehicle::def load after the /speed/ test (21 sites) | three drafts at 98.3-99.7 percent share one difference; also unlocks Tank/Herc sites |
| hudm_b | model_first | 2096 | AimReticle targetBox 0x51e8b0 |  | A model of the spill through the Point3F temp. | Strict is 23.7% and -S is 78.2%. Retail spills the corner chain through a Point3F temp and keeps box/vtx in memory (frame 0x120 vs 0x154); blockers.csv records it as at the stop rule. |
| vcust_weap | model_first | 1696 | calculateVehicleStats register model | 0x4f0184 | model of how retail assigns ebp/edx to the first engine term and the stack temp | 86.6 strict / 96.0 lenient after five spellings, stop rule reached; a model is needed rather than more spellings |
| deleg | model_first | 1632 | HostDelegate exact group: ctor, getVisiblePageTab, showPage, focusEdit, loadMissionList, resetMissionCycling, fillGameTypeCombo, updatePreview, onMissionChanged, onNewContentControl, onAdd, saveServerPrefs |  | A data-ownership model of the page (prev_ buffer 0x6e234c vs literals 0x6e2aae, mid-dword ends) and compareNames 0x530f68 (parked, 100 B short) | Functions are exact; the parts do not swap because of data placement, not code. |
| proj | model_first | 1048 | ctors/dtor 0x448810 0x448918 0x448a18 0x448c58 and static ctor/dtor/tail 0x44f0ec 0x44f140 0x44f2b8 0x44f2d8 0x44f2f4 |  | C30 static/EH model and the ctor header request (hdr1b2) | no draft and EH/static shapes |
| ai_nav | park | 5920 | sub_4294e8, sub_428668, sub_42a890 |  | nothing | 95.0, 97.3, 97.2 strict at the recorded stop rule |
| hercplug | park | 1092 | type-descriptor data | 0x4a8fb4-0x4a93f8 | owning files in relink | not code |
| hercf | park | 304 | findDef, default ctor, ctor(int,int) 0x49aacc/0x49ada0/0x49adf4 |  |  | stop rule reached in herc_p1 head comment; measured 38.3, 97.6, 83.5 strict |
| deleg | spelling_round | 10160 | HostDelegate DIFF drafts: buildItemButtons 99.6%, validate 63.6%, loadSettings 77.7%, startServer, buildVehicleButtons 97.5%, updateControls 89.0%, buildWeaponButtons 69.2%, fillTransportCombo 68.8%, parseNumber, isNumber |  |  | All compile and sit near retail by the lenient figure; startServer is REGISTERS-ONLY, so a functional row costs nothing. |
| proj | spelling_round | 6648 | drafts 0x448e5c 0x449710 0x44998c 0x44a5d0 0x44b5b8 0x44b750 0x44bc58 0x44c5e4 0x44cc60 0x44deb0 0x44eee0 |  | nothing; closest are hitTarget, probeSphere, projCollide, vfunc55 | all DIFF, most -S 90 percent or better |
| dat | spelling_round | 6568 | consoleCallback SIZE= cases by register-ranking spelling rounds (hercRot, hercAnim, TankRot, FlyerRot, newTurret, newHardPoint, newHardPointExt, newEnergy, newReactor, allowComponent, allowWeapon) | 0x41092c cases | none, but still whole-function-only | same size as retail, differences are registers/literals |
| deleg | spelling_round | 6468 | ESCSDelegate DIFF drafts: onConnectionAccepted 53.5%, sendConnectInfo 97.7%, simConnect 68.6%, getPingInfo, gotMasterServer, banKick, activateTransport, dtor |  | Merge the 99.1% gotMasterServer variant from tools_wf into the file first | Drafts exist and compile. onConnectionAccepted, simConnect and banKick need a rework rather than a variant. |
| shape_cam | spelling_round | 5880 | StaticShape unpackUpdate 0x4553b0 and read 0x4563cc |  |  | unpackUpdate is strict 99.0 (records say 80.5, stale) and read 84.6; no header or model needed; the 4,124 B function is the largest swap left in the file |
| hudm_a | spelling_round | 5268 | Radar onRender 0x517874 + drawTicks 0x518650 |  |  | drawTicks is 99.0 lenient (57.0 strict): a register or frame spelling; onRender 87.9 lenient, 65.8 strict |
| tank | spelling_round | 5136 | Register-only drafts at 92-98% strict: 0x431064, 0x432790, 0x430330, 0x43080c, 0x42f884, 0x435b7c, 0x436914, 0x431480, 0x435478, 0x432cd8 |  | nothing | Each is within reach of variants; the lenient figures are 94-99%. |
| hudm_b | spelling_round | 5000 | HudMtrDamage::renderShape 0x521794 |  | Use the p1_vb1 file, not simGuiHudDamage.cpp (52.9% strict). | Strict is 99.4% and -S is REGISTERS-ONLY in simGuiHudDamage_p1_vb1.cpp. Only register choice differs, so variants or a permuter can finish it. The Damage ctor 0x520e40 is already exact. |
| hudm_a | spelling_round | 4944 | AimReticle onRender 0x51b0e0, centre 0x51b644, drawLead 0x51b85c |  | structure review of drawLead | centre 95.9 strict, onRender 59.9, drawLead 53.5: variants for centre, structure work first for the other two |
| deleg | spelling_round | 3784 | WaitRoomDelegate::buildLists 0x53cd00 |  |  | A draft at 51.2% strict (93.5% lenient), listed as not worked (cap): the single largest function here. |
| hudm_a | spelling_round | 3564 | Radar mid drawing drafts: drawSweep, drawRing, drawArc, drawBlip, drawBlips |  |  | strict 62-82, lenient 87-98: within reach of variants |
| ai_nav | spelling_round | 3456 | sub_42b700 Flank step |  | model of the case-4 pointer spill and 4-byte frame shift | 99.3 percent lenient, 78.3 strict |
| veh_b | spelling_round | 3170 | Add the nine functional.csv rows for the REGISTERS-ONLY drafts, then spelling rounds on the drafts with -S at or above 97 |  | nothing; the -S 97 drafts are 0x474d98, 0x471f70, 0x472724, 0x477b68, 0x477be0, 0x477d44, 0x47d2c8 | the differences are register choice or a few instructions; the nine REGISTERS-ONLY functions are 3,170 B |
| hudm_a | spelling_round | 3160 | Near-exact small drafts: makeRing, makeArc, makeBars, makeGauge, makeWedge, Radar onAdd, distance, hudSlot78, tickHighlight, drawLabels |  |  | makeWedge 99.5, makeBars 97.6, makeGauge 97.5, onAdd 99.3 lenient, hudSlot78 register-only |
| herc | spelling_round | 2884 | Herc draft spelling rounds: onSimActionEvent (regs-only 98.1), sub_4a298c 98.9, packUpdate 97.4, setMode 89.5, loadSoundAnimEvents 96.5, initShapeNodes (regs-only 82.4) | 0x49bae0, 0x4a298c, 0x4a3920, 0x4a27e0, 0x49c2e0, 0x4a33c0 | nothing; take the two register-only ones first; initShapeNodes and loadSoundAnimEvents also need their file literals placed | drafts within a few percent; most already at a stop rule so only new variants count |
| tank | spelling_round | 2872 | Ghost-step drafts 0x43337c, 0x43372c, 0x434788, 0x4349a8, 0x432328 |  | 0x43372c waits on the turn-rate model | Lenient figures are 90-99%; the strict gaps are stack-slot differences. |
| vcust_weap | spelling_round | 2756 | Weapon spelling round: weaponFireDirect, weaponFireHoming, renderQuery, WeaponEffectList::update | 0x498c40 0x498f78 0x497b2c 0x49a310 | nothing | drafts at 96.4, 83.9, 93.9 and 95.7 strict, within reach of variants |
| lists | spelling_round | 2160 | GuiCompList onRenderCell 0x4e9374 and buildComponentList 0x4e83ac |  | header param-name request for buildComponentList | drafts at 76.8 and 87.7 strict, one to two rounds |
| shape_cam | spelling_round | 2044 | StaticShape spawnExplosion 0x451aa8 |  |  | sx1 draft strict 63.6, -S 92.0, size 2016 vs 2040 B; owns the debris0 literal |
| hudm_b | spelling_round | 1952 | Register-only cluster: Timer onAdd 0x525d5c, Chat processEvent 0x525230, PopUp onAdd 0x525444 and hudSlot65 0x525940, IntDamage onAdd 0x523b24 and onRender 0x524008 |  | Each whole file must be taken together. clearDisplay 0x525e8c (60 B) is exact, but I did not check whether a part file could take it alone (literal data in the object). | All are within reach of variants (97.9%, 74.8%, 84.6%, 95.3%, 96.5%, 88.0% strict). They gate the Timer, Chat plus PopUp, and IntDamage whole files, which carry the ctors, dtors, thunks and end block (about 1,300 B more). Timer is closest: onAdd is its only DIFF. |
| flyer | spelling_round | 1736 | setVehicleType round, which unblocks the p4b_x1 tail part (processArguments, writeRecordedControls, readRecordedControls) | 0x4421d4 0x442618 0x4426d4 0x4427e8 | model of the no-ebp frame with spilled id and the five zero stores | measured 54.5%; the three tail functions are same-shape and wait on its literals |
| deleg | swap_ready | 2756 | WaitRoom exact group: fireMissionEnd, updateButtons, getVisibleTabMessage, showTab, appendRow 0x53dcf4, onDialogPush, onDialogPop |  | The first four need onMessage 0x53bc08 exact (99.5%, stop rule), because the literal pool is shared. The last three need part files cut and a preflight. | Strict SAME-SHAPE; only placement and data work is missing. |
| vcust_weap | swap_ready | 1892 | Swap vehCustController_x3, _x4, _x6 (drop _p4b) | 0x4ef0a4 0x4ef28c 0x4ef3ac 0x4ef544 0x4f0aac | lead adds swaps lines (data 0x6d91b1, 0x6d9250, 0x6d92a7) and runs check_state | SAME-SHAPE and swap_preflight PASS 2026-12-05; the p8c data blocker was resolved by r13_155 |
| veh_b | swap_ready | 1332 | Place the five SAME-SHAPE functions: findScriptFn, resolveScripts, findGhostPlayer, aiArtilleryFired, aiArtilleryFire |  | a part for 0x47953c-0x4799f8 that owns the literal block 0x6c6168-0x6c61a0 (setDisplayName 83.3 and countLiveComponents exact first); findScriptFn needs the next function in the same part (O3) | text is exact; only mid-dword literal placement blocks them |
| hudb | swap_ready | 932 | vd2 part (onWake, onRemove, resetView, getMouseCursorTag) and iconRange 0x50e500 |  | re-place the data widening of vd1 and ri3; recheck the vc1 parked reason with a real prep.log | All strict SAME-SHAPE; only placement blocks them. |
| flyer | swap_ready | 680 | Place rb4 (initialize, onAdd) against rb7 pad byte 0x6b9437 | 0x437f0c 0x438098 | data placement decision (merge rb4 and rb7 data or a pin) | same-shape, preflight fails only on the shared pad byte |
| debrief | swap_ready | 624 | Swap onAdd 0x542e3c via p3 with the part of 0x543478 as one run |  | 0x543478 written or a p3 literal-order fix | exact but p3 data is mid-dword and shares a literal dword with the next function |
| proj | swap_ready | 284 | 0x44c720 record as functional |  | functional.csv row | -S 100.0 percent REGISTERS-ONLY |
| lists | swap_ready | 168 | allowedTypes 0x4e85f0 place as part |  | placement in tools/swaps.txt | exact, preflight PASS recorded |
| debrief | swap_ready | 112 | Place ctor 0x5424e4 with vtable and thunk 0x546e24 |  | file tail (thunk, timer helpers) placement | exact, C30 emits the vtable |
| shape_cam | toolchain | 2488 | SimCameraEasy exact group 0x4089ac 0x4090ac 0x4091cc 0x409220 0x40a514 |  | whole file with its end block (type descriptor 0x40ba50, DECLARE_PERSISTENT of SimCameraEasyEvent) | strictly exact but blocked by C30 vtable emission, the camera.sae literal off a dword and the type descriptor inside the file end block |
| hercplug | whole_only | 15432 | consoleCallback per-case work to exactness | 0x4a5268 | model of prologue/local frame allocation | one switch; counts only when all 47 cases exact; 44 cases DIFF strict |
| debrief | whole_only | 14764 | Write slot 29 0x543478 (whole giant function) |  | Campaign layout header and callee models of the swapped helper set 0x5430ac | one function of 14,764 B counts only when all of it is exact; also unblocks onAdd's literal problem |
| lists | whole_only | 4156 | 7 open functions of simGuiFancyList.cpp |  | spelling rounds on findColumnHit, renderColumn, onRender first | 3 rounds done; 5.3 oracle shows none of the seven so source is wrong; file counts only whole |
| hudm_a | whole_only | 4028 | Whole-file closure: Radar ctor, Shields ctor, AimRet ctor (exact), makeLabels (exact), 0x5190ec, 0x51ad48, 27 thunks, Vector<int> instances, 0x514680, 0x514788 |  | thunk and template instance writing, whole-file exact | the exact ones wait on vtable/static-ctor/thunk blocks of the file ends; makeLabels waits on a 4 B data shift from an unswapped literal |
| shape_cam | whole_only | 3684 | SimCameraOrbit update 0x40565c with orbitMatrix 0x4060f4 |  | update exact first | orbitMatrix is exact but its literal lockOrbit is mid-dword and must join update, which is at 45.1 (bool compare form, SimCollisionInfo layout) |
| dat | whole_only | 1408 | Communals 0x418c7c-0x4191fc: TDs, Vector<T> instances, derived dtors | 0x418c7c-0x4191fc | consoleCallback exact in the same TU | emitted only by consoleCallback and ctor in same TU; not writable alone |

## Stale records the surveyors found (not yet applied to the tables; each is the surveyor's word against a record, check before changing a row)

- hercplug: open_functions state for 0x4a8fb4/0x4a905c/0x4a9160 says draft/unwritten/named: they are type-descriptor data (not_code)
- hercplug: next_targets hercPlugin_p3 '14,808 B to fix': that is compiled size; retail 15,432 B; strict 49.9% now
- hercplug: hercplugin3 report 13,400 B / 56.0% funcdiff is older than current 14,808 B / 49.9% strict
- dat: tables/class_runs.csv row 318: 'frame +16 shift' is out of date; datcc_2026-12-04 reports frame 0x6c4 vs 0x6a0 (+36 B)
- dat: scripts/probes/open_functions.py text scan: 0x418e2c is tied to 017_newTurret.inc and 0x418da4/0x418dfc to standins/header files; none of these has a body
- dat: docs/STATUS cheap item 'DatPlugin switch_cases.py --frame --regs' is already done: score.sh runs it
- hercf: tables/class_runs.csv row 3 (Herc float file 0x49c4c4-0x4a1bfc): 'none, 0 of about 38' still true for the float code; the label 'blocked' in class_queue.py RELABEL is not a blocker, only 0x49d1fc/0x49feb0/0x4a11ec are blocked (blockers.csv turn-rate inline row).
- hercf: herc_p1.cpp head comment says reset 0x49ab04 is not written: true (measured: no body).
- proj: open_functions.py state for 0x44bc58 says unwritten but projectile_z1.cpp holds a 92.2% strict draft
- proj: open_functions.py state for 0x44c720 names esBeamRenderImage_p11.cpp as a draft but that file only calls it; the body is projectile_w2.cpp (REGISTERS-ONLY, no functional.csv row)
- debrief: scripts/probes/open_functions.py state: 'draft' for 0x543478 and 0x542738 is wrong; no body exists (comments only or an empty body)
- debrief: tables/class_runs.csv row 122: 'other agent' for 0x542738/0x543478 never delivered; both unwritten per debriefwrite/debrieffix 2026-12-03
- debrief: tables/second_tier.csv 0x5424e4 shows 109 B (code) against 112 B in the status table: 3 B padding, consistent
- veh_a: tables/class_runs.csv rows 267, 298, 313, 332 and the veh9 head: 0x46cdc0 'not worked'; vehicle_vm2.cpp holds a draft (strict 44.9%, -S 68.5%)
- veh_a: tables/class_runs.csv row 21 / veh10 report: 0x4692b0 and 0x4692dc called functional; tables/functional.csv has no row for them (REGISTERS-ONLY measured)
- veh_a: tables/blockers.csv row 16 (vehicle manager reloads): 5 of 7 resolved and swapped as m5e/m5f/m5g; only onDeleteNotify 0x46a71c is left (strict 88.8%, -S 98.1%)
- veh_a: scripts/probes/open_functions.py state: marks 15 never-written functions as draft (text hits are calls or comments)
- ai_nav: recon/program/code/aiManeuver_p17.cpp head comment: 94.0% strict; measured now 99.3%
- ai_nav: tables/blockers.csv navigation row (ctor..blockRect): says ctor not exact; ctor 0x485cec and dtor 0x486b04 measure SAME-SHAPE 100.0 strict
- ai_nav: aiManeuver_p39 head comment 88.7% funcdiff; try_func strict is 45.3, -S 93.7
- ai_nav: STATUS 1b lead Navigator::sub_42a0f4 third parameter float: 0x42a0f4 is already swapped (aiManeuver_p23), header says int x; not unstarted
- flyer: tables/class_runs.csv Flyer row: setVehicleType at 70%; measured 54.5% strict / 80.7% -S
- flyer: recon/notes/reports/flyerleft_2026-12-03.md: p4b_x1 readRecordedControls '3 of 3 EXACT'; try_func now shows DIFF 85.9% because the symbol runs into the end block, body matches to its return
- flyer: tables/class_runs.csv we_flyer_b / bf_flyer_c rows list 0x43ceb4-0x43ff3c as 13 open functions; only 0x43ceb4 (92.2% draft) and 0x43f4f4 (93.4%) are not swapped
- flyer: open_functions.py text scan marks 0x43901c, 0x4391dc, 0x4399b4, 0x43b290, 0x43b53c, 0x43bd18, 0x43cce8, 0x43d068, 0x43d904 as named: they have no body of their own
- hudm_a: tables/second_tier.csv 0x519350 HudMtrShields ctor listed as exact (645 B): strict try_func now DIFF 94.3
- hudm_a: recon/notes/reports/hudmtr_2026-11-25.md says 0x513e70 slot 78 functional: no row in tables/functional.csv; strict 81.3, -S REGISTERS-ONLY
- hudm_a: tables/blockers.csv HudMtrRadar ctor 'funcdiff -S 88%': measured -S 90.7, strict 78.0
- hudm_a: scripts/probes/open_functions.py scan: thunks, Vector<int> instances, 0x5190ec, 0x51ad48 shown as draft/blocker: no body in any draft
- hudm_a: tables/class_runs.csv simGuiHudAimRet.cpp row range 0x513e70-0x524008 covers Ctrl/Radar/Shields work too
- hudb: tables/class_runs.csv and the status table class label put 0x5137a4 (508 B) under HudComboBox: it is the HudMtrCtrl ctor, SAME-SHAPE in simGuiHudMtrCtrl.cpp.
- hudb: tools/swaps.txt line 1327 parked reason (vc1 mapCheat BSS overlaps guiActionList_p1): swap_preflight today prints PREFLIGHT PASS for 0x50e500 without a prep.log.
- hudb: Heads of simGuiHudBase_w2q_drawall.cpp (0x5112b4) and simGuiHudBase_m8q_helptag.cpp (0x5125d8) say functional, but tables/functional.csv has no row.
- hudb: Head of simGuiHudBase_x3.cpp names centerInParent 0x50e35c as written; only zoomStep exists.
- hudb: open_functions.py marks thunks 0x50c920 and 0x5132cc and 0x512a88 as draft from comment mentions; they are unwritten.
- tank: class_runs.csv row 6 (Tank file B): 0x431064 99.8%, initShapeNodes 93.9%, setMode 93.6%, 0x432790 97.4%; measured now 98.2, 92.6, 81.8, 97.8 strict
- tank: class_runs.csv row 7 (Tank file C): 0x432cd8 89%, 0x434788 46%, 0x4349a8 82.3%, packUpdate 96.8%; measured now 88.2, 79.1, 78.3, 95.8 strict
- tank: tankleft report / class_runs row 226: 0x431064 42.8%, 0x432790 10.1%, initialize 37.9%, getEyePosition 90.0% (now swapped as tank_ra1); measured 98.2, 97.8, 98.0
- tank: tank_p1.cpp head comment: lists 0x430330 and 0x42df24 as not written; 0x430330 has a draft in tank_ua1.cpp at 97.4%, and 0x42dafc has one in tank_vj1.cpp at 66.1%
- tank: tables/match_status.csv: Tank::~Tank 0x42ee70 shown unstarted although it is SAME-SHAPE 100% with no swaps line or blocker
- tank: open_functions text scan marks 0x42df24, 0x42e37c, 0x432e54 and 0x432cd8 as draft from address mentions; the first three have no body
- hudm_b: tables/blockers.csv simGuiHudTimer.cpp row lists onAdd and showText as blockers. showText 0x526310 is exact and swapped as simGuiHudTimer_p4 (hudtimer report); only onAdd is left (measured strict 97.9%, REGISTERS-ONLY).
- hudm_b: tables/blockers.csv WeapDisplay row says onPreRender -S 87.5%, and tables/class_runs.csv says 86.5%. I measured strict 69.9% and -S 80.8% on simGuiHudWeapDisp.cpp.
- hudm_b: tables/blockers.csv simGuiHudChat row lists addLine 0x524ef8 as a blocker. It is functional (strict 94.8%, REGISTERS-ONLY, row in functional.csv). The same row and recon/notes/reports/b_hudchat_2026-12-03.md treat SelectPopUp onAdd 0x525444 as not worked, but a draft exists (strict 84.6%, REGISTERS-ONLY, compiled 260 B vs retail 262 B).
- hudm_b: recon/notes/reports/bf_hudmtr_b_2026-12-03.md calls renderShape 0x521794 functional (strict 99.4%, REGISTERS-ONLY, confirmed), but tables/functional.csv has no row for it. The draft in simGuiHudDamage.cpp measures only 52.9% strict (99.0% -S); simGuiHudDamage_p1_vb1.cpp is the one at 99.4%.
- hudm_b: tables/class_runs.csv and blockers.csv say drawContacts 0x51ca50 is not worked. A first draft exists in simGuiHudAimRet.cpp (strict 33.1%, -S 63.5%, the same figure as blockers.csv).
- hudm_b: tables/blockers.csv recorded figures for AimReticle (loadMode 98.9, centre 96.2, and others) are -S figures. Strict for loadMode is 63.3%.
- hudm_b: recon/notes/reports/intdmg2_2026-12-03.md says the body of processEvent 0x525230 is 100% -S, with the 74.8% strict due to a static-init function the tool counts. I measured -S 84.6% and strict 74.8% on the 216 B function.
- hudm_b: scripts/probes/open_functions.py marks the thunk rows 'draft' because draft files mention their addresses in comments. Those rows have no body. The text scan is also wrong for simGuiHud.cpp onPreRender, which is a 55.0% older variant.
- veh_b: class_runs veh5: 0x4760ac says 85%; measured strict 45.8, -S 56.6
- veh_b: class_runs veh3: aiAcquireNearby 90.7% -S; measured strict 73.2, -S 95.9
- veh_b: class_runs veh7: 0x472394 78.7% -S; measured strict 56.2, -S 87.6
- veh_b: class_runs veh4: 0x478f90 and 0x479c2c listed unwritten, but drafts exist (vehicle_vm1.cpp 72.8/83.3; tools_wf_veh .draft.txt 72.1/93.0). The head comment of vehicle_p1.cpp says the same
- veh_b: class_runs veh1: unpackUpdate listed unwritten; a first-part draft exists (strict 30.6)
- veh_b: class_runs veh2 and rows vehicle_p2j/p2k: not swapped; both are active lines in tools/swaps.txt (1186, 1191)
- veh_b: class_runs vehicle_p2i: aiSetMountInputs 91.5 -> 92.7; measured strict 93.9, -S 96.5
- veh_b: tables/functional.csv has only 0x47b56c and 0x47e648 for Vehicle; nine REGISTERS-ONLY drafts in this window have no row (0x473f88, 0x474ec0, 0x477c54, 0x478054, 0x4786fc, 0x4788c4, 0x4789c8, 0x478bb0, 0x479da4)
- veh_b: vehcleft report: Vehicle::read port_file DIFF 12.8; try_func strict 35.1, -S 86.0
- veh_b: open_functions text-scan states: descriptors and Vector groups show as draft or blocker, but none has a body
- deleg: tables/class_runs.csv rows 24, 282, 295, 312 (ESCS): sendConnectInfo is 97.7% strict now (97.0% earlier). gotMasterServer is 73.0% in esCSDelegate.cpp; the 99.1% in wf_escs is a variant in tools_wf that was never merged. onConnectionAccepted is 53.5% and banKick 38.2%.
- deleg: tools/swaps.txt line 1243 (hostDelegate_z2 parked): says compareNames is 'unreferenced in its object'. try_func gives NO-SYMBOL for it in hostDelegate.cpp and in hostDelegate_z2.cpp, so the static function is not emitted at all.
- deleg: open_functions.py text scan: the Vector instances, Responder thunks, static ctor 0x460630 and RecPlayer ctor 0x53ea50 show as draft or named, but they have no body or only a declaration.
- deleg: tables/functional.csv has no rows for HostDelegate::startServer (97.9%, REGISTERS-ONLY) and WaitRoomDelegate::setButtonsEnabled (87.1%, REGISTERS-ONLY); both measure as functional candidates.
- shape_cam: blockers.csv row 11 and class_runs row 11 (sshape3): unpackUpdate -S 80.5%, read -S 88%; measured strict 99.0 / 84.6 (-S 99.7 / 89.9)
- shape_cam: class_runs rows 9-10 (sshape1/2): onTargeteurChangedEvent 97.7% permuter; strict now 86.4
- shape_cam: esDamage_p2.cpp head STATUS (2026-11-22) figures for damage/repair/applyHit/findPart are -S figures; strict now 63.2/57.1/42.4/59.2
- shape_cam: we_orbit report nextTarget 99.3 and sub_406504 40.1 are text variants outside the file; the .cpp measures 90.8 and 26.4
- shape_cam: simCameraOrbit_q3 head and we_orbit call sub_40682c functional but tables/functional.csv has no row for 0x40682c (REGISTERS-ONLY, strict 97.3)
- shape_cam: simCameraEasy.cpp head and wa_cameasy: processEvent called a draft, it is strict SAME-SHAPE (blocked by the type descriptor); tickMode4 draft 65% is now 27.8
- shape_cam: open_functions.py state column showed blocker/second_tier for 0x4553b0, 0x457518 and 0x454200; they are drafts or exact, not blockers in the sense of the column
- lists: tools/swaps.txt line 295: says 41 exact and lists onMouseUp and ScrollList onPreRender as open; both SAME-SHAPE now, open list is the 7 in blockers.csv
- lists: open_functions.py states: FancyList rows read unwritten/named but are drafts in the whole file; allowedTypes 0x4e85f0 reads draft but is exact in wa_complist_x1.cpp
- lists: guiCompList.cpp holds an older allowedTypes at strict 62.4; the exact one is wa_complist_x1.cpp
- vcust_weap: tables/blockers.csv row vehCustController_p4b.cpp (loadVehicleFile 0x4ef28c): says p8c data order blocks the part; resolved by r13_155 (PROGRESS_LOG ~6948); x3/x4/x6 preflight PASS 2026-12-05
- vcust_weap: tables/class_runs.csv row 35 and head comment of vehCustController.cpp: 0x4f0184 calculateVehicleStats called unwritten; it is written in vehCustController_q4.cpp at 86.6 strict
- vcust_weap: wb_weaponarray / wf_weapon_a reports: processQuery 96.0, command 90.7, inspectRead 82.4 are drafts in tools folders; Weapon_p1.cpp measures 56.0 / 75.5 / 19.5; the replace request is not done
- vcust_weap: tables/blockers.csv row weaponArray_p1.cpp: attach/detachFromReactor best 88.9/91.7, files measure 60.9/77.8
- vcust_weap: tables/functional.csv: no rows for REGISTERS-ONLY labUnsuitable, isLoaded, hasVehExtension, determineVehicleFileExtension, deleteCustomVehicle, WeaponEffectList::update
- vcust_weap: open_functions.py state/files wrong for 0x4974a0-0x497584, 0x49766c-0x497760, 0x4978a4, 0x4982f4, 0x499204, 0x49a830 (comment hits, no body)

## What the surveyors did not cover

- hercplug: Swapped parts in the window not re-measured; owner of 0x4a9aa8 not determined; hercPlugin2/parseOrder outside window.
- dat: The 0x419018 boundary (484 B per the status table) against the inline start/endFrame up to 0x41922c was not checked. The small communals were not compiled, because they have no body anywhere.
- hercf: Tank/Flyer twin leads per function not researched; ownership of 0x49a8f4/0x49a95c (Weapon tail vs Herc) not re-verified. Rows besides the five measured not run through try_func since no body exists.
- proj: Nothing in the window skipped. Twins for the 0x44f2b8/0x44f2d8 tail not researched. 0x44f188 not_code is from the header comment.
- debrief: 0x5423e8 (8 B, SaveLoadDelegate row) and the tail 0x546e24-0x546f20 are outside the DebriefDelegate rows. No -S run was needed: all measured figures are 100.0.
- veh_a: Tribes and sibling twins for the 15 unwritten functions were not searched with sources.py. The matching (already swapped) functions in the window were not re-measured.
- ai_nav: No per-function diff reading; no sibling-twin search for the Vector template instances; PROGRESS_LOG not grepped; Navigator::sub_42a0f4 lead not re-examined (it is swapped, not unstarted).
- flyer: Tribes leads and per-function Tank twin matching not searched. The five end-block functions at 0x44289c-0x44297c are not measured (try_func has no selectable symbol for them).
- hudm_a: No -s run; register vs shape classes inferred from the strict/-S gap. Whole-file swap placement and the vtable/end-block blockers not re-tested. Thunk and template rows are unwritten by inspection of the draft objects, not by Tribes search.
- hudb: Other-than-unstarted neighbours in the window (already swapped) were not looked at. The unwritten rows were not measured. Differences were classed from the head comments and the -S figures, not analysed.
- tank: No swap_preflight run on 0x42ee70, so the reason it is not placed is not established. The content of 0x430a44, 0x430ad0 and 0x430b30 (HudManager labels) was not examined. 0x432ae0 and 0x432af0 have no body, so there are no figures for them.
- hudm_b: The 53 thunk and stub rows were not compiled, because they have no body in any file. They are set to unwritten, with measured=false. Their exactness can only be seen in a whole-class relink. The 7 end-block rows are not_code on the evidence of tables/not_class_runs.csv and the hudtimer report. The 148 exact neighbours that are already in the relink were not touched. addLine 0x524ef8 is functional and was only re-measured (strict 94.8%, REGISTERS-ONLY). No variant rounds were run.
- herc: Static ctor/dtor 0x49c3ec, 0x49c3fc, 0x4a2d5c and inline virtuals 0x49c46c-0x49c490 (not emitted as symbols by the objects, not checkable per function). Vector helpers 0x4470e8-0x447260 and 0x4474ac were not examined one by one. Diff classes other than REGISTERS-ONLY were not analysed in detail (given as unknown). The ESPluginInstance rows of window 1 belong to another surveyor.
- veh_b: The "navm renames in vehicle_m5" lead is outside this window. The holder, communal dtor and Vector rows in 0x47a3d8-0x47af78 were classed from head comments, not checked one by one. The 0x471854 figures are from a record (the draft is a .txt that does not compile from a scratch copy). 0x479c2c was measured from a scratch copy of its .txt draft. 0x47e500 (52 B) was not looked at. packUpdate 0x47f4b0 was measured but is not an unstarted row.
- deleg: Compiler-made functions (static ctor/dtor 0x460630/0x460684, Vector instances, Responder thunks 0x530e6c/0x53ea48) have no symbol try_func can reach, so they are not measured; their notes come from the escs and waitdel reports. Part files were only spot-checked (hostDelegate_x1d, zc, x1e and esCSDelegate_p2 give the same shape as the whole file); other variants in recon/program/tools_* were not run. diff_class is 'unknown' for DIFF rows where I did not read the hunks. Several swapped functions with 'draft' hints in the window files (swapped parts) are outside the unstarted list and not covered.
- shape_cam: 0x457518 and 0x457570 (compiler-emitted static init of staticShape_q2, no symbol to compare; figures from we_static, measured=false). 0x4049e0 drawHud and 0x406a6c groundHeight (only text drafts under recon/program/tools_wf_orbit, not compiled; figures from wf_orbit). esDamage_p2.new.cpp and the tools_bf_damage text drafts not measured (esDamage_p2.cpp only). No twin search (Tank/Flyer/Herc) for the unwritten Easy tick modes. The reason 0x40a514 has no swap line is inferred, not recorded. rounds is set only where a record states a number.
- lists: Communals/thunks 0x4fa788-0x4fa8bc (14 rows) not addressable by try_func.py; .new.cpp variant; sibling/Tribes twin searches for unwritten CompList functions.
- vcust_weap: Weapon ctor/dtor/configure not run through swap_preflight (no part file). Communals 0x4974a0-0x4975d0 identified by shape only. No Tribes search for 0x499204/0x499b0c. fireGroup 0x49557c is outside both windows. Static init/exit 0x4f26b4/0x4f26c0 not measurable by try_func.
