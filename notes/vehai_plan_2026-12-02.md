# Plan: the Vehicle-side AI, Vehicle file B (lead, 2026-12-02, 147th; the "second plan" the owner approved)

A plan, not an order of work: the order lives in `docs/STATUS.md` "Next". Nothing here is started.
Everything named is a reconstruction; every name is a guess with a confidence. Written beside the closed
`recon/notes/aiman_plan_2026-12-02.md` (the Navigator file), whose "Progress" lessons are applied below.

## What the range is and where it stands (measured today, `range_state.py 0x47ae00 0x47f128`)
- Retail 1.000 0x47ae00-0x47f128, 17,192 B, **Vehicle file B** of the three Vehicle files (A sim/events, B AI/eye, C net/persist: starsiege-only
  skill). Evidence, all from veh2/veh3 (2026-11-21), re-read today: file A ends with type descriptors 0x47a3d8-0x47ad84, static pair
  0x47ad24/0x47ad84 and inline virtuals 0x47ada0-0x47adb8; file B opens with the Axis/Timer helper-set copy (0x47ae00-0x47b0a8, Timer::reset
  0x47b080, getElapsed 0x47b08c), its data pool is 0x6c6500-0x6c66bc (`.dtb .dtf .sae .bay`, the AI state names), and it ends with its type
  descriptors and the helper copy 0x47f110 before file C (0x47f128, `tables/class_runs.csv` "Vehicle file C"). The queue labels
  "SimGui::Event"/"SimMarker" on 0x47ae00-0x47b050 are wrong (inline helper copies: a SimMarker-derived destructor, `return 1000000`, float getters).
- 42 table entries, but **0x47f0c4 (76 B) is not a function**: `retdis` shows type-descriptor data ("Vehicle" strings, descriptor records) ahead of
  the helper copy 0x47f110, so the real count is 13 unstarted functions + 4 helper copies. Table "unstarted 14 / 9,528 B" is 9,452 B of code.
- In the relink: 8 swapped files overlap, about 7.9 KB (helperSet_47afb4, vehicle_p2ha: setPilotId + loadAIData, vehicle_p2hb: aiUpdateAim,
  vehicle_p2a: aiFire..loadRetreatAI + data 0x6c6500, p2c wrapAngle/setAimFromVector, p2d aiUpdateVisible, p2e aiEvaluateRetreat/aiOutOfAmmo,
  helperSet_47f110). Draft not swapped: `vehicle_p2h.cpp` (aiTick, aiAcquireNearby), `vehicle_p2z.cpp` (aiRangeScale, aiUpdateTarget, canSee).
- Every hole lies between two swapped parts, so an exact function goes in as a part at once (aiFire's part p2a already ends at 0x47d2c8).

| function | addr | bytes | state | note |
|---|---|---|---|---|
| helper copies (4) | 0x47ae00, 0x47aecc, 0x47af20, 0x47af78 | 436 | never written | inline destructors/getters; the delinker keeps them from retail today |
| aiTick | 0x47b56c | 1,244 | functional (-S identical), NOT in functional.csv | C117 (SimEvent zeroing registers), the same quirk as the Navigator file; blockers.csv row 14 |
| aiAcquireNearby | 0x47ba48 | 712 | DIFF 90.7% (-S 96.4% after 9 spellings + 3 permuter rounds) | at its stop rule |
| aiSetMountInputs | 0x47d2c8 | 1,540 | NOT WRITTEN | x87, called only by aiFire; sibling of aiSetRange/aiSetReady/aiFire (exact) |
| aiRangeScale | 0x47d8cc | 112 | DIFF -S 91.9% | stop rule |
| aiUpdateTarget | 0x47d93c | 424 | DIFF -S 97.0% | stop rule (permuter: no gain) |
| aiChooseTarget | 0x47dae4 | 1,736 | NOT WRITTEN | x87, m_asm_dot3, m_sqrt_RealF; called by aiUpdateTarget |
| aiChooseTargetPart | 0x47e1ac | 904 | NOT WRITTEN | called by aiTick (0x47b892) |
| canSee | 0x47e648 | 252 | functional (-S), `cmp edi,edx` vs `cmp edx,edi` | NOT in functional.csv |
| aiChooseManeuver | 0x47e7a8 | 2,092 | NOT WRITTEN | the maneuver chooser, x87 |
| type-descriptor data | 0x47f0c4-0x47f110 | 76 | data, not code | whole-TU tail; a blockers row |

## Findings that shape the order
1. **This file barely touches the Navigator.** Counting `[reg+0x2f4]` in the six big functions: only aiTick (2 sites). The chooser reads the
   target at Vehicle+0x9c4 and the Bayes nets at +0x770 etc., never the pilot. So the Navigator layout (`aiManeuver_p.h`, ten structs) is NOT
   a prerequisite; the layout work is `vehicle_p.h` members, whose names the swapped parts and the data scripts already give. The sibling
   relation to the maneuver file is only the event (C117) and the x87 forms of its reports.
2. **Name correction for the brief.** The earlier plan says 0x47e7a8 is "`aiChooseManeuver`, called only from 0x4ad097". True, but 0x4ad060 is
   `Vehicle::maneuverEvaluation` (the Dec 1998 `ManeuverEvaluation %s:%i, maneuver %s` function, `function_names_retail.csv`, guess 0.6;
   `aiUpdateManeuver` is its replaced placeholder name, `placeholder_names.csv`). The scripting name `aiChooseManeuver` (1.004 0x4804f8, 70)
   is carried at confidence 0.4. No source holds either: `sources.py aiChooseManeuver ManeuverEvaluation chooseManeuver` finds only our own
   vehicleOrders.cpp:509; tribes, forks and the June 1999 debug build hold 0 lines. Tribes has no vehicle AI at all (`tribes_relatives.py`
   names nothing): **no Tribes source; the data side is the evidence**: the Bayes state-variable names registered by `loadFireAI`,
   `loadTargetPartAI`, `loadManeuverAI`, `loadRetreatAI` (all exact, 0x47c9d8-0x47d130: Range, Weapon Lock, Weapon Ready, Fire; Veteran,
   Rookie, armed, unarmed, Left, Right; TrgtYes, TrgtNo, TFYes, TFNo, Undetected, Detected; agrHi, agrLo, imArmed, imUnarmed, fitHi, fitLo)
   name the inputs the functions of this plan set, in order. `docs/AI_BAYES_NETS.md` (1.004 addresses) says how: every brief names it.
3. **Pairs.** 0x47d2c8 (sets the Fire-net inputs per mount) pairs with aiFire/aiSetRange/aiSetReady (exact, same `evaluateNetwork` and
   input-setter shapes: copy their spelling). 0x47dae4 (target choice) and 0x47e1ac (part choice) pair with loadTargetPartAI's inputs and
   aiUpdateTarget. 0x47e7a8 pairs with loadManeuverAI (924 B, exact): its input names (TrgtYes/TrgtNo, TFYes/TFNo, Undetected/Detected, ...)
   are what the chooser fills before the argmax over six maneuver ids; it also calls `Timer::getElapsed` 0x47b08c, `aiRangeScale` 0x47d8cc,
   `targetHealth` 0x4bd1e4, `targetWeapons` 0x4bd058, `getZoneClass` 0x4bd5bc, `WeaponArray::getMaxRange` 0x497310.
4. **C117 is the open point of aiTick** (same register choice of the inline SimEvent constructor as 0x429e54, 0x42af98, 0x42cb64). It stays
   functional: a row in `tables/functional.csv` (not there yet), no variants (aiman6, aiman12, two permuter runs, plus veh3's tries on aiTick).
   Any new function of this plan that builds an event writes the Navigator file's form and moves on.
5. **Lessons applied from the Navigator file** (its Progress): the `M_PI` literal trap (use `M_PI`, never `3.14159265358979`: it is a
   different double in the pool, visible as garbage after `ret`); the 25 x87 forms of the aiman7/aiman9 reports plus aiman10-13's go into every
   prompt (`recon/notes/reports/aiman{7,9,10,11,12,13}_2026-12-02.md`); the turn-rate inline (C113) appears in Navigator code, not here unless
   a function reads the definition's +0x78..+0x8c fields: then `veh->turnLimit()` and no variants; run sizing 2-4 functions and about 55
   requests; a draft at 50% is a start, not a stop: an agent works the later half hunk by hunk with a stop rule per region (aiman11: 50.9 to 95.0%).
6. The only data of file B is the pool 0x6c6500, already in p2a. A function that needs a literal pool of its own (x87 constants at 0x47e7de ff.:
   the "MORE STARTS" 0x47efa8-0x47efd4 and 0x47c634, 0x47e574 are float constants, quirk C5) takes it from its part.

## What "finished" can mean
The close rule (CLAUDE.md): every function exact, `functional`, or at its stop rule. Base rate by function size, measured on the Navigator
file's plan (bytes in the relink; never-worked functions count as left): 112-424 B 55-70%, 512-1023 B 33%, 1-2 KB 22%, over 2 KB 9%.
Applied to the never-written 6,272 B (0x47d2c8 1,540; 0x47dae4 1,736; 0x47e1ac 904; 0x47e7a8 2,092) plus the draft functions:
about 1.2-1.8 KB more in the relink; the rest ends written, compiling, readable, with a verdict. Where the bytes are in the relink
(7.9 of 17.2 KB, 46%) the file would go to about 52-56%. The preservation value is what the chooser, the target pick and the mount inputs
do: the Bayes evidence per decision, which is the developers' AI design in code.

## Runs (ONE sonnet `matcher` at a time, skill `starsiege-only`, a fresh agent per run, told to stop and report at about 55 requests or 120k of context)
Each run: its brief is the regenerated `make_brief.py` brief plus the reports named in finding 5 and the neighbours' spellings; the lead
accepts with `accept_run.py NAME --all`, then `record_run.py NAME`, STATUS, `commit_both.py --check`. No new tools ("no additions for now").
Parts are new files `vehicle_p2i.cpp` ff. placed by address (the holes of `range_state.py`); each new part brings its swaps line.

| run | functions | bytes | deliverable | base-rate forecast in |
|---|---|---|---|---|
| 0 lead | none | 0 | `make_brief.py Vehicle 0x47ae00 0x47f128` brief (check its "Tribes relatives" for false leads, as run 0 of the Navigator file); functional.csv rows for aiTick and canSee (-S identical; tried-list in the row); name rows (finding 2) with the Bayes input names for the new functions; the type-descriptor data 0x47f0c4 as a blockers row; one look at the four helper copies (are they exact from one shared form with Tank/Herc B? `class_history.py`, the Tank/Herc helper-set copies are already in the relink) | 0 |
| 1 pilot | 0x47d2c8 aiSetMountInputs, then 0x47d8cc aiRangeScale (one look, it is the callee 0x47e7a8 and 0x47dae4 call) | 1,652 | the first big x87 function of this file, copied from aiFire's spelling; part p2i (0x47d2c8-0x47d93c) | 0.4 KB |
| 2 targets | 0x47e1ac aiChooseTargetPart, then 0x47dae4 aiChooseTarget; if time, aiUpdateTarget 0x47d93c one more look (it needs 0x47dae4's signature) | 2,640 | written functions, a part when exact; names from the Bayes inputs | 0.8 KB |
| 3 chooser | 0x47e7a8 aiChooseManeuver alone (2,092 B, x87, six evidence groups, argmax) | 2,092 | a compiling draft with each evidence line named from loadManeuverAI's states; then hunks, stop rule per region; second agent on the later half if the first stops at 50% | 0.2 KB |
| 4 lead close | aiAcquireNearby (one permuter run with the Navigator file's quirk C117 and C110 notes), canSee (one more spelling of the `cmp`), helper copies if run 0 found a form, the part order of `vehicle_p2h.cpp` in address order, class_runs row "closed" | 1,400 | verdicts, rows | 0.3 KB |

**Checkpoint after run 1 (the pilot):** if 0x47d2c8 is not exact and not at 95% strict, runs 2 and 3 become reading runs (one compiling draft
per function with what it does, no variant rounds; about half the cost), and exactness for them is a blockers.csv matter. If 0x47d2c8 is exact,
run 2 and 3 stay matching runs as written.
Stop rule per function: two rounds of variants that do not move the first difference. Per run: about 55 requests or 120k of context.
Order reasons: 0x47d2c8 first because it has an exact twin spelling (aiFire next door) and a known caller; 0x47e7a8 last because it is
the largest (9% base rate), it reads the Bayes inputs the earlier runs will already have named, and calls 0x47d8cc.

## Cost forecast
From the Navigator file (7-9 M tokens read, about 50k written per agent run at 50-62 requests): runs 1-3 are about 22 M read; with the
checkpoint taken (reading runs) about 14 M; the lead's accept and record steps about ten requests per run, run 0 about 25 requests, run 4
about 30 requests. Total roughly 25 M read for the matching version. Yield forecast 1.2-1.8 KB in the relink, about 15% of the unstarted code.

## Not in this plan
Vehicle file C (0x47f128-0x481e10: unpackUpdate 5,668 B, class_runs row `veh1`) and file A's tail (0x477cc0-0x47ae00); the Tank, Herc, Flyer
and Drone AI hooks. The Navigator file's remaining stop-rule functions (p39, p41, p42, p48, p46) are the lead's and stay on the aiman plan.

## Owner's decisions
None open: the owner approved this plan as the second plan on 2026-12-02 ("All", answer 3 of the aiman plan).

## Progress
(empty)
- **Run 0, part 1 (lead, 2026-12-02, beside run 8b):** functional.csv rows for aiTick 0x47b56c (98.3% strict, -S 100%, C117) and canSee 0x47e648
  (98.5%, -S 100%, one compare's operand order). The draft `vehicle_p2h.cpp` did not compile (it still called the stand-in `pilotTable.find`,
  renamed in the swapped vehicle_p2ha.cpp to `gSaveGame.findPilot`): renamed there too, with `#include "SaveGame.h"`. Brief:
  `make_brief.py Vehicle 0x47ae00 0x47f128` -> work/briefs/Vehicle.md (42 functions, 98 KB). Its "Tribes relatives" name tribes/program/code/vehicle.cpp:
  Tribes' own Vehicle class (no AI), a false lead of the class name, as for the earlier Vehicle runs. Left of run 0: name rows (finding 2),
  the 0x47f0c4 blockers row, the look at the four helper copies 0x47ae00-0x47af78.
- **Run 0, part 2 (lead, 2026-12-02, beside run 1):** name rows in `tables/function_names_recon.csv` for 0x47d2c8, 0x47d8cc, 0x47d93c, 0x47dae4,
  0x47e1ac (scripting 1.004 0x47fefc, delta 0x1d50 as for 0x47e7a8), 0x47e648. 0x47f0c4 is the type descriptor of `Vehicle::OrderRetreat`
  (blockers.csv row: comes with the file's last part). **The four "helper copies" are not a shared Tank/Herc form** (Tank 0x430bd0 and Herc 0x49c4bc
  have no such group before their helper set): 0x47ae00 (204 B) an inline deleting destructor with two Resource unlocks (no code xref: a vtable slot);
  0x47aecc (84 B) is DATA, a type descriptor (pushed by SplashDelegate::onNewContent, OptionsDelegate x3, MainMenuDelegate::onMessage: a typeid/
  dynamic_cast argument); 0x47af20 (88 B) the deleting destructor of a SimCollideable-derived class (vtable 0x6c642c, SimCollisionImage at +0x140,
  Resource at +0x138); 0x47af78 `return 1000000` (6 B) and 0x47af80 a Resource<T> destructor (52 B). They are inline members of classes file B
  uses; each waits for its class's header (not this plan's work; run 4 may take 0x47af78/0x47af80 if a part reaches them).
- **Run 1 (agent vehai1, 2026-12-02, 48 requests, 4.6M read):** 0x47d2c8 aiSetMountInputs written, strict 91.1% (funcdiff -s 91.5, -S 95.5; Weapon Ready
  test register (`xor edx,edx / mov edx,1` vs `mov dl`), the target pointer computed before the eye copy, `useAmmo` kept in al); 0x47d8cc aiRangeScale strict
  58.7% (retail keeps this, o and both positions in edi/ebp). Both at the stop rule in the draft `vehicle_p2i.cpp` (not swapped). Header: ProjectileData
  +0x70 minRange (as AimProjectile in simGuiHudAimRet), MountAI +0x10 aim (layout unchanged, H-023). Permuter best -S 96.0 / raw 92.3.
  **Checkpoint (plan rule): not exact and under 95% strict, so runs 2 and 3 become READING runs** (one compiling draft per function with what it does,
  Bayes inputs named, no variant rounds); exactness for them goes to blockers.csv.
- **Run 2 (agent vehai2, reading run, 2026-12-02, 45 requests, 4.0M read):** draft `vehicle_p2j.cpp` (compiles, not swapped): 0x47dae4 aiChooseTarget
  68.9% strict (93.1% -S; retail keeps &sensor.contacts in a stack slot, every local shifts by 4), 0x47e1ac aiChooseTargetPart 60.9% (93.1/90.1 -S; frame
  8 B larger). Both readable: target score over the Sensor blips with the ten §13 terms, best score at +0x824; part choice Veteran/Rookie, armed/unarmed,
  Straight/Left/Right, then weapon(3) > left(0) > right(1) > random(4) > body(2) against the targetBody output. H-024 (Obj9c4 skill/activateDist/
  deactivateBuff, Vehicle targetScore, isFleeing), H-025 (Sensor::Blip x,y,z, dist, score) applied, layout-neutral. Stand-ins: (Vehicle*)o for isFleeing,
  (Obj604*)nav->target78 for getId (NavTarget has no id member; retail +0x3c). Next: run 3, the maneuver chooser 0x47e7a8, reading run.
- **Run 3 (agent vehai3, reading run, 2026-12-02, 39 requests, 3.2M read):** draft `vehicle_p2k.cpp` (compiles, not swapped): 0x47e7a8 aiChooseManeuver
  83.4% strict (frame 0x14 B smaller; the target velocity pointer loaded after getEyeTransform in the Frontal block). How it decides (report): taking fire
  1-0.1 t (0 after 10 s), skill and aggressiveness (Obj9c4 +0xf8, H-026) with complements, own ammo+charge, target armed/damage ramp (0.33/0.5/0.67)/zone
  class/Frontal-Behind, Trgt/Detected from who targets us; fitHi/fitLo written AFTER the evaluation (the net sees last tick's fitness); ram -1000 for a
  non-vehicle, snipe x3 or -1000 (beyond max range); argmax circle 6, flank 5, snipe 2, ram 3, straffe 4, straightstop 1 (wins without raising the best);
  no ammo forces ram, artillery forces snipe. **Every function of file B is now written.** Left: run 4 (lead close) per the plan.
