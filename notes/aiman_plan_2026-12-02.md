# Plan: closing the AI pilot maneuver file (lead, 2026-12-02, 147th; the owner asked for it)

A plan, not an order of work: the order lives in `docs/STATUS.md` "Next" (item 3, S1). Nothing here is started.
Everything named is a reconstruction; every name is a guess with a confidence.

## What the file is and where it stands (measured today)
- Retail 1.000 0x425c98-0x42dafc, 32,356 B, 77 functions (`range_state.py 0x425c98 0x42dafc`). The object Vehicle+0x2f4 points to;
  our class name `Navigator` is a GUESS 0.3, `docs/AI_BAYES_NETS.md` calls it "the pilot". Queue label "Redbook" was wrong.
- In the relink: 37 functions, 3,864 B (11.9% of the file) in 18 parts (aiManeuver_p1..p10, p13, p14, p16, p19, p21..p23,
  helperSet_42da08). Four agent passes (aiman, aiman2, aiman3, aiman4: 68-82 requests and 7.2-8.8 M tokens read each).
- Left: 40 functions, 28,492 B. Every hole lies between two swapped parts, so an exact function can go in as a part at once.

| group | functions | bytes | state |
|---|---|---|---|
| small, no event (under 700 B) | 0x425c98 ctor, 0x426310, 0x426e54, 0x427d30, 0x42a30c, 0x42a574, 0x42d078, 0x42d698 | 3,520 | ctor 88% (nested structs), the rest never worked |
| event builders, small | 0x425f7c, 0x42923c, 0x429e54, 0x42b460 | 2,032 | never worked |
| float steering, large | 0x4270b8, 0x42752c, 0x427948, 0x427fb8, 0x428668, 0x428d34, 0x4294e8, 0x42d16c | 11,524 | never worked (x87) |
| maneuver state machines, large | 0x42a890, 0x42af98, 0x42b700, 0x42c480, 0x42cb64 | 9,492 | never worked; all five build an event |
| DIFF after a pass | 0x4260ec 50%, 0x4261d0 63%, 0x426ca4 98.9%, 0x42a1e0 67.5%, 0x42a77c 81% | 1,448 | drafts p15, p17, p18, p20 |
| functional | 0x42a728 (switch register, -S 100%) | 84 | no row in tables/functional.csv yet |
| file tail | 0x42d880+0x42d8b8 (p11, exact, pin setSize 0x4025e8), static pair 0x42d8c0/0x42d8e0, 0x42d8f0 (p12, +20 B), event block 0x42d904-0x42d9ec | 392 | whole-TU code |

Sum 28,492 B. 71% of it (20,160 B) is in twelve functions over 1 KB.

## What "finished" can mean
The project's close rule (CLAUDE.md): every function exact, `functional`, or at its stop rule. Not every byte in the relink.
Base rate, measured today over the 181 ranges of `tables/class_runs.csv` against `tables/match_status.csv` (bytes in the relink
by function size; never-worked functions count as left, so it is a floor for worked code, and this file is the residue of four
passes, which pulls the other way): under 128 B 70%, 128-511 B 55%, 512-1023 B 33%, 1-2 KB 22%, over 2 KB 9%.
Applied to the 28,492 B: about 5-7 KB more in the relink (the file from 11.9% to about 30%); the other 21 KB or so ends as
written, compiling, readable C++ with a verdict per function. That reading is the preservation value: what each maneuver does.

## Findings that shape the order
1. **One construct blocks 11.5 KB.** Nine functions (0x425f7c, 0x42923c, 0x429e54, 0x42a890, 0x42af98, 0x42b460, 0x42b700,
   0x42c480, 0x42cb64) load the same global (`blockmap.py`); in 0x425f7c it is `new` plus three vtable stores (0x6b51bc, 0x6b51e0,
   0x6b5544) and a virtual call +0x54: an inline event constructor. Its class and its way into the relink (quirk C49: the part
   defines the event's vtable, descriptor and destructor as communals) are decided ONCE, on the smallest function.
2. **The constructor's ten clears** (sizes 0x38, 0x34, 0x28, 0x44, 0x70, 0x1c, 0xc, 0x18, 4, 2) are ten member structs with inline
   constructors (pass 1's reading). Deciding them first gives every later run its member names.
3. **Names that are nearly free.** The two RTTI events are `LocalNavigationArrivedEvent` / `LocalNavigationTimedOutEvent`, and
   Vehicle handles `onLocalNavigationArrived`: `LocalNavigation` is a candidate 1999 name for the class we call Navigator (GUESS,
   no source holds either: `sources.py Navigator`, `sources.py LocalNavigation`). maneuverName 0x42d078 (No Maneuver, StraightIn,
   Snipe, Ram, Strafe, Flank, Circle, Formation = ids 0-7 at +0xe4) names the six step functions through the switch 0x42a728. The
   dump 0x42d698 ("%s, throttle:%f, target Speed:", "%s: %s, state=%c"; Low/Medium/High/Custom/Absolute) names members.
   `docs/AI_BAYES_NETS.md` (1.004 addresses) already describes the per-tick loop and how a maneuver is chosen: every brief names it.
4. **Siblings.** 0x4270b8, 0x42752c, 0x427948 are consecutive, 0.9-1.1 KB each, all on m_asm_dot3: write one, derive two.
5. No large x87 function without a Tribes source has matched in this file yet (largest exact: 0x42686c, 488 B; BORLAND_QUIRKS
   plan line "x87 stack order ... no cases solved yet"). Run 3 is therefore the pilot for that kind of work.

## Runs (ONE sonnet `matcher` at a time, skill `starsiege-only`, a fresh agent per run, told to stop and report at about 60 requests)
Each run: its brief is the regenerated `make_brief.py` brief plus the earlier reports; the lead accepts with
`accept_run.py NAME --all`, then `record_run.py NAME`, STATUS, `commit_both.py --check`. No new tools ("no additions for now").

| run | functions | bytes | deliverable | base-rate forecast in |
|---|---|---|---|---|
| 0 lead | none | 0 | new brief; the event class behind 0x6b5544 (`sources.py`, class tables); name rows (finding 3); a functional.csv row for 0x42a728 | 0 |
| 1 layout + small | ctor, 0x42d078, 0x42d698, 0x426310, 0x426e54, 0x427d30, 0x42a30c, 0x42a574 | 3,520 | nested member structs in aiManeuver_p.h (gate: ctor exact); the eight functions | 1.5 KB |
| 2 event construct | 0x425f7c, 0x42923c, 0x429e54, 0x42b460 | 2,032 | the event class and its inline constructor; the integration path for C49 (one blockers.csv row for the nine, not nine) | 0.8 KB |
| 3 steering triplet (pilot) | 0x4270b8, 0x42752c, 0x427948 | 3,048 | the three siblings; the x87 forms that decided them, for BORLAND_QUIRKS | 0.8 KB |
| 4 steering large | 0x427fb8, 0x428668, 0x428d34 | 4,740 | written, verdicts | 1.0 KB |
| 5 steering largest | 0x4294e8, 0x42d16c | 3,736 | written, verdicts | 0.5 KB |
| 6 state machines | 0x42a890, 0x42af98, 0x42cb64 | 4,272 | written, verdicts; step names from maneuverName | 0.9 KB |
| 7 state machines | 0x42b700, 0x42c480 | 5,220 | written, verdicts | 0.7 KB |
| 8 lead close | 0x4260ec, 0x4261d0, 0x426ca4, 0x42a1e0, 0x42a77c; the tail | 1,840 | ONE look each, most bytes first (`funcdiff -s`, `--slots`, `cpp_permuter.py`: not yet run on 0x4260ec); the tail as blockers rows; aiManeuver.cpp put in retail address order; class_runs row "closed" | 0.3 KB |

Stop rule per function: two rounds of variants that do not move the first difference. Per run: about 60 requests or 120k of context.
**Checkpoint after run 3:** if none of the three siblings is exact or at 95% strict, runs 4-7 become two reading runs (4+5, 6+7:
one compiling draft per function with what it does, no variant rounds), about half the cost; exactness for them is then a
blockers.csv matter.
Cost, from the four passes: 7-9 M tokens read and about 50k written per run, so about 55 M read for runs 1-7, about 35 M with
the checkpoint taken; the lead's accept and record steps are about ten requests a run.

## Not in this plan
The Vehicle side of the AI (file B, 0x47ae00-0x47f128: 14 functions, 9,528 B left: aiTick, acquire, fire, target, retreat; x87 too;
`recon/notes/reports/veh2_2026-11-21.md`, `veh3_2026-11-21.md`). It reads this file's members, so it comes after and gets its own plan.

## Owner's decisions (asked 2026-12-02; answered the same day: "All" = yes to the three recommendations)
1. Runs 0-2 now as the S1 line, before SmkCinDelegate? Recommended: yes.
2. The checkpoint after run 3 as written (reading runs if the large float code does not match)? Recommended: yes.
3. The Vehicle-side AI functions as a second plan after this file closes? Recommended: yes.

## Progress
- Run 0 (lead, 2026-12-02): brief regenerated (`make_brief.py Redbook 0x425c98 0x42dafc` -> work/briefs/Redbook.md, 77 functions; its
  "Tribes relatives" names redbook.cpp, a false lead of the old label). **The event of finding 1 is Tribes' `SimMessageEvent`**
  (`tables/rtti_classes_retail.csv`: 0x6b51bc Persistent::Base, 0x6b51e0 SimEvent, 0x6b5544 SimMessageEvent, 36 B): an engine class with
  its inline constructor in the Tribes header, already built inline by swapped files (PlayerManager_wpm*.cpp, Weapon_c.cpp,
  simShape.cpp): run 2 copies their form, there is no class to decide. The "same global" blockmap printed (`\OV`) is the first slot of
  such a vtable (0x564f5c) read as a string, so it marks any SimEvent-derived event built inline, not one class.
- Run 1 (agent `aiman5`, accepted 2026-12-02): in the relink p25 (0x42d698 + 0x42d6c8), p26 (0x426310), p27 (0x42a30c), p28 (0x42a574), 1,872 B.
  p24 (0x42d078) exact, waits on a shared dword. Constructor NOT solved by the agent; 0x426e54 98.3%; 0x427d30 not worked.
- Lead looks (run 8's work, done early, 2026-12-02): 0x4260ec, 0x4261d0 (p20), 0x42a1e0 (p15), 0x42a728, 0x42a77c (p18) exact and in the
  relink. Left of run 8's five: 0x426ca4 98.9%, which shares its open point with 0x426e54: retail loads Vehicle::def twice in a row (eax for
  f7c, ecx for f8c and f88). Not tried yet: two inline members of Vehicle, one returning |speed| / def->f7c, one taking that float by value.
- **The constructor is exact as a clone** (`recon/program/tools_aiman5/code/ctor_nested.cpp`): ten named member structs, one memset each.
  **Run 1b (new, before run 2): ONE agent, ONE deliverable:** `aiManeuver_p.h` with the ten structs (names guessed from what each holds:
  +0x0c vehicle and limits, +0x44 the goal, +0x78 target and zone, +0xa0 obstacle avoidance, +0xe4 maneuver state, +0x100, +0x170, +0x17c,
  +0x194 four bools, +0x198 two bools), every aiManeuver*.cpp respelled, the constructor as a part; gate: all swapped parts of the file
  still exact (`tools/check_state --full`). Unknown: whether Borland 5.02 gives the same code for `group.member` as for the flat member in
  every part (same offsets; expected, not measured).
- **Run 1b DONE (lead, 2026-12-02, no agent):** `aiManeuver_p.h` holds the ten structs (`self`, `goal`, `tgt`, `avoid`, `man`, `st100`, `st170`,
  `st17c`, `fl194`, `fl198`), all parts respelled by `recon/program/tools_aiman5/flat_to_structs.py`, 24 swapped parts unchanged in bytes, the
  constructor in as p30; `group.member` = the flat member in every part. Types from retail: +0x100 BitSet32, +0x180/+0x188 Point2F, +0xd8
  Point3F. New code spells members with their group (`goal.unk54`, `tgt.target`, `self.vehicle`). p17 measures 94.0%, not 98.9%.
- **Run 2 DONE (agent `aiman6`, accepted 2026-12-02; report `recon/notes/reports/aiman6_2026-12-02.md`):** p31 setManeuver 0x425f7c in the
  relink (335 B). p32 0x42923c and p34 0x42b460 exact, waiting on communal pins for `LocalNavigationArrivedEvent` (vtable 0x6b9090,
  descriptor 0x42d988, destructor 0x42d96c): THE integration path of finding 1 is "pins", one blockers row, 1,244 B; the five state
  machines of runs 6-7 build the same events and will wait on the same pins, so the pins come before run 3. p33 0x429e54 functional.
  0x427d30 not worked. Events in `recon/include/aiManeuverEv_p.h`. `sub_426ca4` is `(bool, float)`; p17 is 99.3%.
- **The event pins DONE (lead, 2026-12-02, fourth /clear): p32 0x42923c and p34 0x42b460 in the relink (1,244 B), 1139 files, 65.039%.**
  `tools/communal_pins.txt`: `@$xt$27LocalNavigationArrivedEvent 42d988`, `@LocalNavigationArrivedEvent@3 6b9084` (vtable 0x6b9090 - 0xc),
  `@LocalNavigationArrivedEvent@$bdtr$qqrv 42d9ec`. Corrections to run 2: the Arrived destructor is 0x42d9ec (slot 9 of its vtable; 0x42d96c
  is the TimedOut event's, same bytes), and the events have no DECLARE_PERSISTENT (their vtables hold Persistent::Base's own slot 5). The
  TimedOut lines (`@$xt$28LocalNavigationTimedOutEvent 42d904`, block 6b9050, destructor 42d96c) are a comment there. A part of runs 6-7
  that builds either event needs nothing more for Arrived; for TimedOut the lead uncomments the three lines.
- Hints for the prompts of the next runs (measured today): quirk C110 (indexed source behind retail's pointers; unnamed `getType() & N`;
  a temporary built inside the call; `VectorPtr`), no named pointers to a transform's p, `acos()` directly. Run 2: 0x425f7c stores the
  maneuver (edx) at +0xe4, forces 2 when the definition's byte +0x110 is set, and once posts `SimMessageEvent` 0x13 to the vehicle
  (`new SimMessageEvent; ev->message = ..; ev->address.set(vehicle); manager->postCurrentEvent(ev)`, the form of PlayerManager_wpmm.cpp);
  0x42923c and 0x429e54 call `sub_42a728(true)` / `(false)`; 0x42b460 is the Ram step and takes the bool. Run 3: 0x4270b8 and 0x42752c
  are siblings, 0x427948 is NOT (finding 4 corrected). Runs 6-7: the steps by id are 1 StraightIn 0x42af98, 2 Snipe 0x42af78 -> 0x42a890
  (150, 350), 3 Ram 0x42b460, 4 Strafe 0x42c480, 5 Flank 0x42b700, 6 Circle 0x42cb64, each with a bool argument.
- **Run 3 DONE (agent `aiman7`, accepted 2026-12-02; report `recon/notes/reports/aiman7_2026-12-02.md`): p36 0x42752c exact and in the relink
  (1,052 B), 1140 files, 65.077%. CHECKPOINT PASSED** (one exact, p35 0x4270b8 at 99.7%): runs 4-7 stay matching runs. p37 0x427948 93.7% strict,
  99.6% -S (registers of the two parameters). The report's thirteen x87 forms go into every later prompt (its section "x87 forms").
- **The turn-rate inline (lead, 2026-12-02): one blocker for p35, p17 and p29 (2,182 B)**, 21 retail sites over the AI, Tank and Herc files;
  at its stop rule (66 spellings; `tables/blockers.csv`, quirk C113, `recon/program/tools_aiman5/turnlimit/`). A later run that meets the
  expression writes `veh->turnLimit()` with the pointer-variable form of p17/p35 and moves on: no variants on it. The definition's fields
  +0x78..+0x8c carry their data-script names (minPosVel, maxForPosVel, maxRevPosVel, minRotVel, maxRVSlow, maxRVDelta).
- Run 4 takes 0x427d30 (648 B, not worked; the two 0x70-byte records) first, then 0x428d34 (`bool sub_428d34(float t)`, called by p35/p36),
  0x427fb8, 0x428668.
- **Run 4 DONE (agent `aiman8`, 57 requests, 5.4M read; accepted 2026-12-02; report `recon/notes/reports/aiman8_2026-12-02.md`): p38 0x427d30 exact and
  in the relink (648 B: the probe fan, left and right rays 10 degrees apart, up to 17 pairs), 1141 files, 65.101%.** p39 0x427fb8 (a free function
  `(Vehicle *, Vehicle *)`, called only by 0x428668) 88.7%, at its stop rule: retail copies a returned Point2F once into m_hyp's by-value parameters,
  ours twice. 0x428d34 and 0x428668 NOT WORKED: **run 4b, agent `aiman9`** (p40, p41). Header: structs NavHit, NavProbe, Obj80, Obj44View; quirk C114.
- **The Dec 1998 `ManeuverEvaluation` is retail 0x4ad060 (lead, 2026-12-02, beside run 4b):** instruction for instruction, retail without the
  debug print (PROGRESS_LOG, sixth context). For the second plan (Vehicle-side AI): 0x47e7a8 (2,092 B) is the maneuver chooser, called only from
  0x4ad097 (`Vehicle::aiChooseManeuver`, the scripting project's name, guess 0.4); 0x4ad060 is also called from 0x47b8d9. For this file: nothing
  new (setManeuver 0x425f7c and maneuverName 0x42d078 pair with 0249 0x422430 and 0x428a00; the pilot's target is +0x74 there, maneuver +0xd0).
- **Run 4b DONE (agent `aiman9`, about 62 requests; accepted 2026-12-02; report `recon/notes/reports/aiman9_2026-12-02.md`): p40 0x428d34 exact
  and in the relink (1,288 B: the look-ahead, is the way blocked), 1142 files, 65.147%.** p41 0x428668 (the line-of-sight probe, 1,740 B) 97.3%
  strict, 99.0% -S, at its stop rule (10 spellings): retail keeps &hit->pos and the vehicle position in esi/edi, loaded after the m_mul call.
  Header: NavHit = { SimContainer *obj; Point3F normal; float t; Point3F pos; }, State100 holds three hit records (+0x108, +0x128, +0x148).
  The report's twelve forms (quirk C115) go into the prompts of runs 5-7 beside aiman7's thirteen. Next: run 5 (0x4294e8, 0x42d16c).
- **Run 5 started: agent `aiman10`** (sonnet matcher, 2026-12-02 14:12; 0x42d16c -> p43 first, then 0x4294e8 -> p42; its prompt named the brief
  sections, this Progress section, the 25 forms of the aiman7 and aiman9 reports, p36/p38/p40 as spelling models, the fixed signatures of
  0x428d34, 0x428668 and 0x426ca4, the turn-rate rule, the event pins, a stop at about 55 requests; report `recon/notes/reports/aiman10_2026-12-02.md`).
- **Run 5 DONE (agent `aiman10`; accepted 2026-12-02; report `recon/notes/reports/aiman10_2026-12-02.md`): p43 0x42d16c exact and in the relink
  (1,324 B: the ZigZag side steering, a guess), 1143 files, 65.195%.** p42 0x4294e8 (2,412 B, the follow-object step, a guess) is a draft at 50.9%
  strict (ours 2,620 B): only its first 0x300 bytes were iterated, the later half is NOT WORKED, so it is not at its stop rule: **run 5b, a fresh
  agent on 0x4294e8 alone** (first difference: retail spills the vt->p reference to [ebp-0x48] and keeps edi = &goal.pos44), before runs 6-7.
- **Run 5b started: agent `aiman11`** (sonnet matcher, 2026-12-02, after the /clear; 0x4294e8 -> p42 alone; prompt: the draft's state, work the later
  half hunk by hunk with the stop rule per region, the aiman7/9/10 forms, p43/p36/p38/p40 as models, the turn-rate rule, stop at about 55 requests;
  report `recon/notes/reports/aiman11_2026-12-02.md`).
- **Run 5b DONE (agent `aiman11`, 60 requests, 5.1M read; recorded 2026-12-02; report `recon/notes/reports/aiman11_2026-12-02.md`): p42 0x4294e8 raised
  from 50.9% to 95.0% strict (lead re-ran try_func.py: DIFF 95.0%, 2,408 B vs 2,412 B), NOT swapped, at its stop rule in three small regions:
  0x42970c-0x429770 (retail keeps edi = &goal.pos44 and spills the vt->p reference to [ebp-0x48]; 12 spellings), 0x429790-0x4297a7 (the BitSet32
  test through a pointer slot and a value slot, `test dh,2`; `type` is protected), 0x4297df (tgt.f4f4 loaded straight from the target pointer). From
  0x429bbf to the end exact but for the 4-byte pad. Header: `ttg(const float &)` only (p43 re-checked SAME-SHAPE 100%). Next: runs 6-7.
- **Run 6 started: agent `aiman12`** (sonnet matcher, 2026-12-02): 0x42af98 -> p44, 0x42cb64 -> p45, 0x42a890 -> p46, in that order. All three build
  `LocalNavigationArrivedEvent` (vtable 0x6b9090 stored at 0x42b338, 0x42ce9d, 0x42ac69/0x42aeb9: the pins in place); none builds the TimedOut event
  (no xref of 0x6b905c in the file); 0x42a890 also `new`s a SimMessageEvent (0x42aa78). Runs 7's two (0x42b700, 0x42c480) build Arrived too.
- **Run 6 DONE (agent `aiman12`, 50 requests, 5.2M read; recorded 2026-12-02; report `recon/notes/reports/aiman12_2026-12-02.md`): none exact.** p44
  0x42af98 68.3 -> 98.0, p45 0x42cb64 94.7 -> 97.9, p46 0x42a890 93.8 -> 97.2 strict. **Lead fix:** p44/p45 wrote pi as `3.14159265358979`, a
  different double in the literal pool (0x...2D11 against retail's 0x400921FB54442D18; it shows as garbage instructions after `ret`): `M_PI` from
  <math.h> (as p17) -> p44 98.4%, p45 98.5% strict, both 100% -S = registers only, the inline event constructor's zero registers (quirk C117).
  Permuter run on both by the lead (logs work/perm_p44.log, perm_p45.log -> recon/notes/permuter/). Header: Maneuver padf0 split (unkF4, unkF8),
  sub_42a890(bool, float lo, float hi); SimMovement +0xc8 = getInvTransform().
- **Run 7 started: agent `aiman13`** (0x42c480 -> p47, 0x42b700 -> p48; told: M_PI, C117 = no variants, functional when it is the only difference).
- Lead, after run 6: the permuter (3 rounds, about 300 candidates each) moved neither p44 nor p45: both `functional` (tables/functional.csv), the
  second and third function after p33 0x429e54 with C117 alone. C117 now holds 0x429e54, 0x42af98, 0x42cb64 (about 3.3 KB): the one open point
  of the state machines.
- **Run 7 DONE (agent `aiman13`; accepted 2026-12-02; report `recon/notes/reports/aiman13_2026-12-02.md`): p47 0x42c480 (Strafe step) exact and in the
  relink, 1144 files, 65.258%.** p48 0x42b700 (Flank step) 51.8 -> 78.3% strict (99.3% -S), at its stop rule: in case 4 retail spills only the vehicle
  position pointer to [esp+0xd4] and keeps the target's in eax (ours both or neither; maybe an inline helper with a by-reference parameter), a
  4-byte frame shift below 0x1c4 follows. Header: Maneuver padf0[4] -> int unkF0 (guess). **All agent runs of the plan are done;** left: run 8 (lead).
- **Run 8, lead look 1 (2026-12-02): p46 0x42a890 at its stop rule (97.2% strict, 97.0% -S):** both differing blocks (0x42ac08, 0x42ae58: states 1
  and 3 stop, then the Arrived event) are C117 in its wider form: retail emits the zero xors early and interleaved with the stores, ours just before
  each store (BORLAND_QUIRKS C117). No variants: C117 has had aiman6's, aiman12's and two permuter runs.
- **Run 8, lead look 2 (2026-12-02): the tail 0x42d880-0x42d904 (132 B) is the file's statics, a part of its own (run 8b):** 0x42d880 (56 B) the
  ignore-list add (`aiObjList.push_back(obj)` as a function, eax = the object; called twice by HercPlugin::consoleCallback 0x4a8bb0/0x4a8db5, the
  localNavIgnoreObject command), 0x42d8b8 (8 B) its clear (count = 0; called by Vehicle::onRemove 0x46a63f), 0x42d8c0 the static constructor
  (`Random aiRandom(0x8377)` at 0x71e078 via 0x645878, then the list 0x71e474 via 0x402558), 0x42d8e0 its static destructor (0x402528), 0x42d8f0 a
  communal `find` instance (also called by Flyer 0x43fe00 and SimTreeView 0x575d38/0x575ee4: placed here as the first instance). Today both
  statics are `extern` in p15/p47 (retail addresses). Then 0x42d904/0x42d96c (TimedOut descriptor and destructor, 132 B) come with p33 (C117,
  functional) and stay blockers. p24 (0x42d078, exact, shared dword) and `aiManeuver.cpp` in order: still open.
- **Run 8, lead 3 (2026-12-02): p24's condition is met (0x42d16c exact as p43): p24+p14+p43+p25 merged into `aiManeuver_p50.cpp` (0x42d078-0x42d7ec,
  data 0x6b8fa8): 5 of 5 functions SAME-SHAPE, swap_preflight PASS but the overlaps with the three parts it replaces, 168 B of data equal.** Swap
  waits for run 8b's relink check (one command: lines p14/p43/p25 out, `recon/program/code/aiManeuver_p50.cpp 42d078 6b8fa8` in, then check_full);
  +104 B (maneuverName). Second plan (Vehicle-side AI 0x47ae00-0x47f128) being written by agent `aiplan2` -> `recon/notes/vehai_plan_2026-12-02.md`.
- **Run 8b DONE (agent `aiman14`; accepted 2026-12-02; report `recon/notes/reports/aiman14_2026-12-02.md`): p49 0x42d880-0x42d904 (132 B: the
  ignore-list add/clear sub_42d880/sub_42d8b8, the static ctor/dtor of `Random aiRandom;` and `aiObjList`, the communal `find` by explicit
  instantiation) exact and in the relink.** `Random aiRandom(0x8377)` went to _DATA and failed placement; the default ctor (seed 0x8377) is BSS.
  Draft p11 is superseded by p49. **With it the p50 swap (lead): p14/p25/p43 lines out, p50 in; p14/p24/p25/p43 sources removed (in git); the
  blockers row of p24 resolved. 1145 files, 65.267%.** Left in the file: p33-p45-p44-p46 (C117), the drafts at their stop rule, the TimedOut
  descriptor/destructor 0x42d904/0x42d96c (with p33), `aiManeuver.cpp` in address order and the class_runs row "closed".
- **AI file close (lead, 2026-12-02, 148th, no agent): the plan is closed.** `aiManeuver.cpp`'s head now lists the file in retail address order (each
  function, its part or draft, its state; p29 0x426e54 measured 98.3% strict today); the 2026-11-27 head lines marked as that date's state; p11/p12
  marked superseded by p49. class_runs row "AI pilot maneuver file (Navigator) closed". Left as blockers: the C117 functions (p33, p44, p45, p46)
  and the TimedOut descriptor block 0x42d904-0x42da08 (with p33).
