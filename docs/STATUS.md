# Status (the file a new session reads first; under 60 lines and under 9,000 bytes; figures only through `python3 -I scripts/status_update.py`)
**State (2026-11-24, 37th session: A-011 readers fixed; R-050 picks reviewed, no names; 613 files).**
Machine: WSL2 Ubuntu 24.04 (`docs/WSL2_SETUP.md`); XMP off. Verified:
`tools/check_state --full`: ALL CHECKS PASSED, 613 files (2026-11-24 15:15), identical to retail outside `.reloc`. Both repos committed, bundled.
This session (PROGRESS_LOG): A-011 answered (iso_bin UCS-2 names, iscab header-only cabs; exported); 355 R-050 picks + beta discs reviewed: nothing for names (DirectX: SDK headers in the Tribes tree name COM slots only; not a names lead).
**Session start:** `tools/check_state --full > work/check_full.log 2>&1` in the background, then ONE command:
`python3 -I scripts/session_start.py` (figures, last check, parked files, exchange, queues, owner questions, the last session's token line).
**Tokens, not time, are the limit; the context is the cost** (CLAUDE.md).
`status_update.py` ends with the context size: when it says OVER (150k), tell the owner that a `/clear` pays and do the short handoff. One agent for a 30+ request job; never end a turn only to wait (`WORK_PACKAGES.md` §1.7).
File-loss risks come before tokens.
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 612 active, 3 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-24 10:09, 613 swapped files): PASS, identical outside .reloc
- from source: 613 files: 1385003 B = 49.92% of game code, 195141 B = 46.59% of game data from source
- status table: functions: functional 68, lib 701, matching 8074, unstarted 6021
- status table: BYTES matching: 1385852 of 2774280 reconstructable (49.954%); libraries (linked from the original .lib) 54008 B excluded
- tu_report (table of 2026-11-20): EXACT 4026 (686810 B), CALLS 235 (53388 B), DIFF 272 (149533 B), UNPLACED 765 (217547 B)
- second tier, function-exact but NOT in the relink (second_tier.py, 2026-11-24): recon files 295 functions, 82276 B; twins (same shape) 72 functions, 3636 B
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 152, same order as retail: 149
<!-- figures:end -->
Milestones: M0, M2, M4, M5b met; M5 in progress. The headline counts only swapped files; never add the second tier to it.
**Role (owner, 2026-11-19):** the reconstruction agent only, one of four peers (scripting, archive, lab): do not plan or set rules for the others; answer their requests; who is asked what: `docs/COLLABORATION.md` §1.
**Hardware (owner deferred the test; raise it only on new corruption):** this PC flips bits now and then. Copies count only after a read-back from disk; if `check_state` fails without a code change, run it once more. After every commit the backup (it fails loudly on a corrupt object).

**Next (the only order of work; gate and stop rule of each id in `docs/WORK_PACKAGES.md` §3).**
0. **X1 requests of the other three** (open ones: `session_start.py`). **R-050 open: the missing names, the archive's primary goal (owner, 2026-11-24): `docs/NAMES_WANTED.md`, `scripts/debug_scan.py`; answer each pick at once.**
   R-049 done. R-050 progress 1-4 and the 355 picks read (no names, every beta exe held; PROGRESS_LOG); progress 1-2 (N-008): V12 tree `data/tribes2_engine/engine` (empty pdb stub; names: `fork_names.py --dir TREE CLASS --body`).
   Open with the lab: R-018, R-020, R-029, R-031 (a), R-033, R-038 (4), R-039..R-047; its changed FINDINGS/RUNS/engine_facts are marked seen, NOT read. L-007 comes with
   the class runs. Ours: why a shortened Tank record is created and a shortened Herc record is not (§14). Askers to close: S-009, S-011, L-009..L-012, A-009, A-010, A-011 (answered 2026-11-24: readers fixed; TRIBES.zip is a case bug in their image-picks.py).
1a. **TOP MULTIPLIER (owner: do not underestimate): Dynamix's MSVC debug build of the engine, June 1999** (`data/tribes_initial_80988cf/`).
   `scripts/probes/msvc1999_check.py`: `locals OBJ WORD` BEFORE work on any engine function, `type PDB CLASS` before any engine header, `sizes`: 205 of 206 classes have a
   retail-size version (older headers: `dmterr.pdb`, the exporter's `vc50.pdb`). Tables checked. To do: apply 980 names; types into Ghidra.
   **Tribes files first** (owner, 2026-11-23). Skill `backport`; ONE `matcher` agent per file (fresh context). Recon copies exist, state by `port_file.py NAME`:
   persist DONE 2026-11-24 (35/35, swapped; lookupClass takes 3 args in retail, getClassName has no body); netCSDelegate p1 swapped (27/27), p2 12/12 exact but not swappable (two-piece _DATA: harness, blockers.csv), processLists at stop rule, glidesfc 19 parts + glidetx 4 parts swapped (1.000 texture cache in recon/include/glidetx.h); left: 5 glidetx + 2 glidesfc at stop rule (blockers.csv), 
   simGuiScrollCtrl p1-p4 swapped (3 header requests: blockers.csv). Not compiling yet: grdRender (GridBlock cover bitmap), gOGLTx (1999 texture cache; gl.h pick). snowfall p1 swapped (renderSnow 4 B off blocks the rest). Then dlgIRCChat/fearGuiIRC*, soundFX, MDFmem (PROGRESS_LOG thirty-fifth).
   **Game headers:** a third party's re-creation (AlexHuck fork; `data/tribes_forks/`). **Use their NAMES (owner: "HIGHLY informed"):** `scripts/fork_names.py --survey`
   (19 retail classes of the same name, 209 KB unstarted: Vehicle, Tank, Projectile, Turret, StaticShape; 48 similar); the brief prints the class. By bytes (`tribes_program_sweep.py --fork`) only 1.4 KB matches.
1. **S1 Starsiege-only main line** (skill `starsiege-only`, steps incl. 2a "Tribes relatives"; parallel: skill `parallel-run` §7, waves of five allowed).
   Done per file: `tables/class_runs.csv`; waiting: `tables/blockers.csv`.
   NEXT GuiHeadAnimate 0x501e34-0x502db0 (derives from SmackerCtrl; no Tribes relative), then the queue. GuiIRCListBox waits on onRender, ActionCoordinator's
   middle on a `VehicleCreateRequestEvent` ctor in `PlayerManager.h` (headers). Later or blocked: Herc float file 0x49c4c4-0x4a1bfc; TD block 0x4c5d4c-0x4cac64 (not code).
2. **PK blockers** by `tables/blockers.csv`. From the waves (hudManager p1-p6 done 2026-11-23): the navm renames in vehicle_m5 (`recon/notes/lead_after_wave2_2026-11-22.md` item 5), simGuiHud.h hudSlot64(bool). Vehicle manager reloads: find what puts
   an inline helper's argument in eax (blockers.csv row). Literal alignment (Herc camera, StaticShape/Vehicle literal owners), register-only cases (SaveGame `loadSlotFile`, Weapon
   `applyList`), simVolumetric and simGuiFancyList (source matters by `scripts/probes/source_check.py`: test every spelling against retail AND the 5.3 pre-releases). A stuck function: skill "When a function is stuck".
3. **TW twin integration:** paused as separate runs (28 B per class-A run); twins go in through class runs (brief "Twin code").
4. **E1b PlayerManager whole file** (about 36 KB): processEvent needs a model of quirk C25 first; missionStart open.
5. **Cheap list §4a** (WORK_PACKAGES): items marked blocker or multiplier as soon as the value work needs them. Multipliers now:
   type-descriptor pins straight from the RTTI table (find_pins finds them by bytes only).
6. **Z1 end state** when the owner says so.

**Parked:** `python3 -I scripts/swaps.py list` (reasons in `tools/swaps.txt`). Untracked Tribes copies in recon: dnet NullNet, gfx glidesfc and glidetx, terrain grdRender, simgui simGuiScrollCtrl.
**Where things are** (all git-ignored): `data/builds`, `data/cd_images` and `data/extract` (read-only), `data/patches`, `data/archive`, `data/pick`, `data/iso`, `data/inbox_*`, `data/inbox_picks/`, `work/bitflip_evidence/`; `ghidra/proj_retail` (retail, use this). `work/` is NOT backed up.
The other three projects: `/home/olli/claude/starsiege-scripting/starsiege`, `/home/olli/claude/starsiege-preservation`, `/home/olli/claude/starsiege-lab` (never written by this project; guard hook). Old machines: Linux PC 192.168.1.127, Windows PC `\\192.168.1.107\claude` (owner types the password; never store it).
**Exchange:** four members; `session_start.py` prints the open requests both ways (no list is kept here). Exes may be requested (owner). **Pending owner questions:** none open.
**Decisions in force that `CLAUDE.md` does not hold (full words: exchange README rules 12-13, PROGRESS_LOG "STATUS paragraphs moved 2026-11-23"):** toolPlugin is `functional`, out of the relink; one writer per run table (the lab); exe questions are answered here from retail 1.000; **the parallel run waits, do not raise it**; guard hooks (they protect the three other projects' folders) change only on his word (a read of a protected path: `.replace()` on the next line); Tribes files before the class order (1a); the class order otherwise stays; IDA Free shelved; third-party readers per tool (cicdec allowed).
**Owner reminders:** remove the old `starsiege-re-workflow` skill from the claude.ai account; **confirm R-050 to the archive yourself (you said you would)**; for a Borland `.tds`/`.map` find: `github.com/earthsiege2/ghidra-borland-demangler`; a patched Borland C++ 5.02 is the only other compiler that could still matter for retail (`TOOLCHAIN.md`);
