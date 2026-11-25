# Status (the file a new session reads first; under 60 lines and under 9,000 bytes; figures only through `python3 -I scripts/status_update.py`)
**State (2026-11-24, 43rd session: 646 files, 53.458% bytes matching, check_state --full ALL CHECKS PASSED; header work, no byte change).**
gOGLTx.h leads applied (macros gone); WeaponArray::fire order fixed (Borland pushes stack args left to right); ESShapeInstance has ONE
definition (esShapeInstance.h); W-013 upcasts removed. New records (owner): `tables/workarounds.csv` (WORK_PACKAGES §1 7c: 4 resolved, 10 open)
and `tables/placeholder_names.csv` (7d: old stand-in names and what they say; keep a `// was X` comment at every rename). W-008 done (44th session: hdr590 is Resource<TS::Shape>; stand-ins Shape/ShapeHdr/ShapeDef gone; no byte change). W-004 done (45th session: Sensor class, sub0a04 unbundled; no byte change), W-012 done (stand-in typedefs gone). Nothing in progress.
**Session start:** `tools/check_state --full > work/check_full.log 2>&1` in the background, then ONE command:
`python3 -I scripts/session_start.py`.
**Tokens, not time, are the limit; the context is the cost** (CLAUDE.md).
File-loss risks come before tokens.
`status_update.py` ends with the context size: when it says OVER (150k), tell the owner that a `/clear` pays and do the short handoff. One agent for a 30+ request job; never end a turn only to wait (`WORK_PACKAGES.md` §1.7).
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 647 active, 3 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-24 21:32, 648 swapped files): PASS, identical outside .reloc
- from source: 648 files: 1485170 B = 53.53% of game code, 210897 B = 50.35% of game data from source
- status table: functions: functional 68, lib 701, matching 8439, unstarted 5680
- status table: BYTES matching: 1486060 of 2774280 reconstructable (53.566%); libraries (linked from the original .lib) 54008 B excluded
- tu_report (table of 2026-11-20): EXACT 4026 (686810 B), CALLS 235 (53388 B), DIFF 272 (149533 B), UNPLACED 765 (217547 B)
- second tier, function-exact but NOT in the relink (second_tier.py, 2026-11-24): recon files 309 functions, 83088 B; twins (same shape) 60 functions, 2659 B
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 166, same order as retail: 162
<!-- figures:end -->
Milestones: M0, M2, M4, M5b met; M5 in progress. The headline counts only swapped files; never add the second tier to it.
**Role (owner, 2026-11-19):** the reconstruction agent only, one of four peers (scripting, archive, lab): do not plan or set rules for the others; answer their requests; who is asked what: `docs/COLLABORATION.md` §1.
**Hardware (owner deferred the test; raise it only on new corruption):** this PC flips bits now and then. Copies count only after a read-back from disk; if `check_state` fails without a code change, run it once more. After every commit the backup (it fails loudly on a corrupt object).

**Next (the only order of work; gate and stop rule of each id in `docs/WORK_PACKAGES.md` §3).**
**START HERE:** W-004 is DONE (45th session, no byte change): class `Sensor` (retail RTTI, 0x44 B; `recon/include/sensor.h`) used by vehicle_p.h and turret_p.h; sub0a04 unbundled into Vehicle members sensor/obj0aa8/part0ab0/part0ac0/toggle0ad0 (renames: placeholder_names.csv; Vector stand-in: workarounds W-015). Next: the open workarounds (`tables/workarounds.csv`: W-005..W-011, W-014, W-015) or item 1a (FearDynamicDataPlugin). A next multi-agent run only on the owner's words in that session.
New queue run (46th): "DatRegistry file" 0x551a44-0x553650, 7.2 KB, no RTTI class (`tables/file_runs.csv`); FearDynamicDataPlugin's last 776 B wait on readObject (blockers.csv). Beside them: simVolumetric (~15 KB, its front half 0x65d5a0-0x65f690 was BLIND), FearPlugin (~53 KB).
Lane A leftovers: vehCust p4b, glidesfc 0x626600 need the cut with P = L (_DATA out of code order); simCameraOrbit part moved +456 at 0x404dec. Lane D: 39 June-1999 name pairs to check and apply.
0. **X1 requests of the other three** (open ones: `session_start.py`). **R-050 open: the missing names, the archive's primary goal (owner, 2026-11-24): `docs/NAMES_WANTED.md`, `scripts/debug_scan.py`; answer each pick at once.**
   V12 tree: `fork_names.py --dir data/tribes2_engine/engine`.
   Open with the lab: R-018, R-020, R-029, R-031 (a), R-033, R-038 (4), R-039..R-047; its changed FINDINGS/RUNS/engine_facts are marked seen, NOT read. L-007 comes with
   the class runs. Ours: why a shortened Tank record is created and a shortened Herc record is not (§14). Askers to close: S-009, S-011, L-009..L-012, A-009..A-011. R-051 DONE (46th session): six SSPDEV binaries in `data/inbox_picks/r-051/` (sha256 = their note); 4GB exe = Action Pack 1.004 + LARGE_ADDRESS_AWARE; both mem.dll = memstar commits we hold (AFTER_RECONSTRUCTION §4); R-052 (archive: one A-007 pick hash differs). **S-021 drop (archive msg 2026-11-25 02:10 UTC), take in next (skill inbox-intake): 470 new A-007 picks; for us: ATR 2.1 Promotional's installer volumes (picks/a007/ATR 2.1 Promotional/STARSI_1.EXE_files/Starsiege/: scripts.vol = the ATR 2.1 form of N-011, gameObjects, shell, Editor, Missions), Players Council Aug 26 1998 Release.doc + Known_Issues.doc (dated developer text, R-050), 3Space exes (Earthsiege DBSIM/GO/ESCD, ES2DEMO ES.EXE, CSTORM.EXE), Tribes-disc glide builds; image_members.tsv 334,925 rows. R-052 done (bit flip on their copy).** Still: also answers.md 2026-11-25: catalogue of Dynamix 1998 docs (PressKit, Writers' Guide). To fix: iscab on TRIBES.zip DEMO/DATA1.CAB (zlib).
1a. **TOP MULTIPLIER (owner: do not underestimate): Dynamix's MSVC debug build of the engine, June 1999** (`data/tribes_initial_80988cf/`).
   `scripts/probes/msvc1999_check.py`: `locals OBJ WORD` BEFORE work on any engine function, `type PDB CLASS` before any engine header, `sizes`: 205 of 206 classes have a
   retail-size version (older headers: `dmterr.pdb`, the exporter's `vc50.pdb`). Tables checked. To do: apply 980 names; types into Ghidra.
   **Tribes files first** (owner, 2026-11-23). Skill `backport`; one `matcher` per file. Done (checked 46th session): FearDynamicDataPlugin (p1+p2), gOGLTx and soundFX whole. dlgIRCChat p1+p2 swapped (46th, +2,984 B; p3 1,952 B waits on a MIDDW tail fix in omf_communal.borrow_data_edges: blockers.csv; next cheap win). Open: MDFmem, FearPlugin (no recon copies; `port_file.py --init` finds only darkstar files: copy program/ files by hand). At a stop rule: `blockers.csv`.
   **Game headers:** a third party's re-creation (AlexHuck fork; `data/tribes_forks/`). **Use their NAMES (owner: "HIGHLY informed"):** `scripts/fork_names.py --survey`
   (19 retail classes of the same name, 209 KB unstarted: Vehicle, Tank, Projectile, Turret, StaticShape; 48 similar); the brief prints the class.
1. **S1 Starsiege-only main line** (skill `starsiege-only`, steps incl. 2a "Tribes relatives"; parallel: skill `parallel-run` §7, waves of five allowed).
   Done per file: `tables/class_runs.csv`; waiting: `tables/blockers.csv`.
   Order (owner, 2026-11-24): the corrected queue (`class_queue.py`); check the "Redbook" label first. GuiIRCListBox waits on onRender, ActionCoordinator's
   middle on a `VehicleCreateRequestEvent` ctor in `PlayerManager.h` (headers). Later or blocked: Herc float file 0x49c4c4-0x4a1bfc; TD block 0x4c5d4c-0x4cac64 (not code).
2. **PK blockers** by `tables/blockers.csv`. From the waves (hudManager p1-p6 done 2026-11-23): the navm renames in vehicle_m5 (`recon/notes/lead_after_wave2_2026-11-22.md` item 5), simGuiHud.h hudSlot64(bool). Vehicle manager reloads: find what puts
   an inline helper's argument in eax (blockers.csv row). register-only cases (SaveGame `loadSlotFile`, Weapon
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
**Decisions in force that `CLAUDE.md` does not hold (full words: exchange README rules 12-13, PROGRESS_LOG "STATUS paragraphs moved 2026-11-23"):** toolPlugin is `functional`, out of the relink; one writer per run table (the lab); exe questions are answered here from retail 1.000; multi-agent run: opted in 2026-11-24 (START); guard hooks (they protect the three other projects' folders) change only on his word (a read of a protected path: `.replace()` on the next line); Tribes files before the class order (1a); the class order otherwise stays; IDA Free shelved; third-party readers per tool (cicdec allowed).
**Owner reminders:** remove the old `starsiege-re-workflow` skill from the claude.ai account; **confirm R-050 to the archive yourself (you said you would)**; Borland `.tds`/`.map`: `github.com/earthsiege2/ghidra-borland-demangler`; a patched Borland C++ 5.02 is the only other compiler that could still matter for retail (`TOOLCHAIN.md`);
