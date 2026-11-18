# Work packages (handoff of 2026-11-18, written for a session on a cheaper model)

Read `CLAUDE.md`, then `docs/STATUS.md`, then this file. Nothing else needs reading up front. Each package below is self-contained:
goal, steps, **gate** (the command output that proves it is done), and a **stop rule**. Do one package at a time, in the order of §3 (A1, A2, A3 and B1 are already done).
Strategy and reasons are in `MATCHING_BUILD_PLAN.md` §0a; you do not need them to do the work.

## 1. How to work (applies to every package)
1. **Start:** `tools/check_state --full > work/check_full.log 2>&1` in the background (3 min). It must end with `ALL CHECKS PASSED`,
   `PREP: 0 of 177 swaps fail` and `177 recon files swapped in at once ... , 0 of them outside .reloc` (with the comma). If not: stop,
   run `python3 -I scripts/relink_triage.py`, report. Do not start a package on a failing base.
2. **A claim needs its gate.** Paste the gate's output line in the report. Compiles, "EXACT" in a per-function diff, or "should work"
   are not a gate. If the gate fails, say so; a failed attempt recorded honestly is a good result.
3. **Stop rules are real.** When a package says stop, write what you tried, what still differs and the best state into
   `docs/PROGRESS_LOG.md` (one dated entry), leave the tree passing (`git checkout tools/swaps.txt` if needed), and move on.
4. **Escalate instead of guessing** (write the question at the top of `docs/STATUS.md` and stop that package) when: a shared header in
   the private include tree must change its class layout; `scripts/delink_retail.py` would need a change outside package D3; a file
   that is already swapped stops passing; you would have to run anything from `data/`; you are about to delete something you did not create.
5. **Never:** call anything "recovered source"; copy from `tribes/` or `recon/` into `docs/` or `tables/`; push; commit
   `tools/swaps.txt` unless `--full` passed with it; run an exe from `data/` (not even under Wine; `tools/bcc32`, `tools/ilink32`,
   `tools/tasm32` and Ghidra are the only programs you run); run the official patch programs; store a password anywhere.
6. **Cost habits:** long commands go to a log in `work/` in the background; show only the summary. Never read `tables/*.csv`,
   `data/ghidra_export*` or `work/*.log` whole: filter them with a short `python3 -I` or `grep`. While `check_state` runs, a hook
   blocks shell commands that name the private include path or the delinker and look like a write: wait for it to finish.
7. **End of a package:** the `handoff` skill, steps 2-6 (figures from `scripts/status_figures.py`, STATUS, PROGRESS_LOG, commit both
   repos locally). Commit after every package whose gate passed.

## 2. What is known now (facts; evidence in `PROGRESS_LOG.md`, last entries, and `BORLAND_QUIRKS.md`)
- **F1.** 177 files (176 C++ + `m_matf.asm`) relink to an exe identical outside `.reloc`: 590,678 B = 21.29% of game code,
  62,597 B = 14.95% of game data; 3,464 functions `matching` in `tables/match_status.csv` (synced from the relink by `check_state --full`).
- **F2.** A vtable is zero outside its fixups and cannot be located by its bytes. The delinker now checks relocation sites and
  cross-swap agreement (trap 19). Data shifts after a relink are diagnosed with `scripts/relink_triage.py` (it lists every step).
- **F3.** Shared-string `_DATA`: some files compile to an 8-byte `_DATA` holding a string from a shared header (`.sae`, `.dtb`), and
  retail has no such copy at the file's place. Cause unknown (quirk O3). Such files are parked, not fixed.
- **F4.** ILINK32 silently drops an object nothing references (quirk L3), for code and for data. Park the swap that isolates it.
- **F5.** Thirteen Dynamix **tool binaries built with assertions on** are in `data/archive` (`DynamixStarsiege/TexTable.exe`; vault
  `Starsiege Tools/ZEDs/bin/`: `mpMerger.exe` 1999-02-17, `zedLight.exe`, `zedBuild.exe`, `zedShape.exe`, `VT.EXE`, `VMerge.exe`,
  `Map2Zvl.exe`, `dBdgfx.dll`; `Textures/picaNew.exe`; `VX Tool/`). They name 73 `code\*.cpp` files with assert texts, including
  builds of streamio, stringTable, tagDictionary, ts_material, resManager, persist, bitstream, m_qsort, g_ddraw, the stream and itr* files.
  `TexTable.exe` shares 33 classes with retail, all of retail's size. Nothing has been compared function by function.
- **F6.** Runtime banner: retail, demo, Aug 3 and Oct 26 1998 builds say `Copyright 1996`; the other five pre-release builds and all
  the tools say `Copyright 1998`. So code in those may come from another compiler release: treat byte comparisons with them as
  unproven until package C1's calibration step says otherwise.
- **F7.** No source, map files, objects or debug-information files exist on either old machine. `ViconCombiningExporter.DLO` names a
  `.pdb` that is not in the archive. Developer trees seen in strings: `D:\Phoenix`, `C:\work\ds`.
- **F8.** `work/tuall.log` (regenerated in B1; `tables/tu_report.csv`): the 20 files with every function exact are done (B1: 8 swapped,
  12 parked). 4 files differ by 1-4 bytes in one function (`SimPlaceContainer`, `ts_partInstance`, `simdebris` with 25,738 B
  exact, `simGuiComboBox`). 65 Tribes files do not compile yet. About 53% of the code has no Tribes file at all.
- **F9.** Ghidra 12.2 (`ghidra/ghidra_12.2_PUBLIC`, zip hash equals the official release page) runs here with Java 25. The retail
  export `data/ghidra_export_retail` has 13,918 functions with retail addresses (A2, A3): 12,316 of the 13,376 rows of the project's
  function table; the other 1,060 are type descriptors (741), thunks (316) and 3 rows that are not function starts (`tables/export_gaps.csv`). The older export `data/ghidra_export` uses 1.004 addresses.
- **F10.** Inputs now local: `data/ida/` (IDA function list, two `.i64`, v3 `.idc`), `ghidra/proj` (1.004 project), `ghidra/ss_names.tsv`,
  `data/archive`, `data/pick`, `data/iso`, listings in `data/archive_lists/`, table `tables/evidence_builds.csv` (75 distinct exes/dlls).

## 3. Packages, in order
| id | package | who | needs | gate (short) |
|---|---|---|---|---|
| A1 | verify the share copy | **done** | - | 1,161 of 1,164 files, 3 explained |
| A2 | Ghidra retail export | **done** | - | 12,304 functions with retail addresses |
| A3 | functions the export lacks | **done** | - | (a) 741, (b) 1,924, (c) 0; `not function starts 0`; coverage 92.08% |
| B1 | swap in the all-exact files | **done** | - | `--full` passes with 177 files (was 169); 12 parked |
| B2 | near misses (<= 64 B to fix) | cheap | B1 | `--full` passes; each file swapped or recorded |
| C1 | second target: tool binaries | cheap, with the decision gate inside | - | calibration table; go/no-go recorded |
| C2 | unpack and triage pre-release installers | cheap | - | every archive has an inventory row |
| D1 | `check_state` compiles in parallel, cached | cheap | - | same verdict lines, time halved or better |
| D2 | hook precision | cheap | - | test list passes |
| D3 | placement-pass checks for F3 | cheap | - | the two parked files fail in `--prep-only` |
| B3 | larger back-ports | stronger model | B2 | per file |
| E1 | pilot: one Starsiege-only file | stronger model | - (A2 done) | plan §0a M5b |
| E2 | causes of F3 and F4 | stronger model | C1 helps | quirks O3, L3 closed |
| E3 | backup, push policy, running the official patches | owner | - | - |

### A1. Verify the share copy: DONE 2026-11-18
All copy steps finished (`work/share_copy.log`). Checked against `data/archive_lists/old_windows_share_2026-11-18.tsv` by size: of
1,164 expected files 1,161 are present with the listed size, 0 differ, 3 are missing: `Starsiege_1004.exe.id0/.id1/.nam` (IDA has that
database open on the old PC; the saved `.i64` is in `data/ida`). 185 files were left out on purpose (retail disc zips already in
`data/cd_images`, the vault `.7z`, the two `.i64`, `DynamixStarsiege` Movies/Music/Sounds). `data/archive`, `data/pick`, `data/iso` are
read-only. Nothing to do.

### A2. Ghidra retail export: DONE 2026-11-18
`tools/ghidra_export` imported and analysed the retail exe (project `ghidra/proj_retail`, under 2 min) and exported **12,304
functions (9 failed to decompile)** to `data/ghidra_export_retail/` (44 files, 15 MB) with **retail addresses**; a full export takes
3 min. Read one function with `python3 -I scripts/gfn.py data/ghidra_export_retail 0xADDR` (checked: `0x54b694` =
`Snowfall__processArguments`, `0x421550` = `MissionInfoEvent__unpack`). Names: 3,982 applied from `tables/function_names_retail.csv`;
every vtable slot target (`work/out1000/class_vtables.csv`) is listed as a function start, because Ghidra's analysis does not make
functions of code reached only through a vtable (that added 1,545). The docs and the backport skill now point at this export; the
older `data/ghidra_export` (1.004 addresses) stays for the 1.004 naming work.

### A3. Functions the export lacked: DONE 2026-11-18 (sixth session)
`python3 -I scripts/export_gaps.py` classified the 2,665 missing rows: (a) 741 type-descriptor records, (b) 1,924 call or `.data`-pointer
targets, (c) 0. `tools/ghidra_export` now lists class (b) as function starts; re-run: `functions created 1605, not function starts 0,
inside an existing function 3`; the export has 13,918 functions (9 failed, as before) and covers 12,316 of 13,376 table rows = 92.08%.
Not exported and not to be: 741 descriptors, 316 thunks (the export skips thunks), 3 table rows inside another function (0x45323e,
0x56eb61, 0x68fbe2: not function starts). Table `tables/export_gaps.csv`; details in PROGRESS_LOG. Nothing to do.

### B1. Swap in the files whose functions are all exact: DONE 2026-11-18 (sixth session)
Reports regenerated (`work/covall.log`: 307 of 372 compile; `work/tuall.log`: 294 files, 5,298 functions, 4,260 exact or calls-only).
`find_ready.py` listed the 20 candidates: 2 WHOLE (both shared-string cases), 18 PART (`_DATA` not placed). Result:
- **8 swapped in** (RVecAlloc, g_surfac, gdmanag, gwDialog, gwtool, inspect, p_edge, ts_light): their `_DATA` is zeros or tiny, so it
  has more than 100,000 byte hits; with **no `_DATA` address on the swaps line** the delinker places it from the object's own fixups.
  Gate: `PREP: 0 of 177 swaps fail`, `177 recon files swapped in at once ... , 0 of them outside .reloc`, `ALL CHECKS PASSED`;
  `swap_coverage.py`: `177 files: 590678 B = 21.29% of game code, 62597 B = 14.95% of game data from source`.
- **11 parked as shared-string `_DATA` (F3)**: SimGuiHelpCtrl, simDropPoint, simGuiProgressCtrl, simGuiTimerCtrl, simSmoke (8 B `.sae`,
  no copy between the neighbours' data), shadowRenderImage (16 B `.dtb/.dtf/.sae`), simGuiSlider and simGuiTextWrap (one copy, 0x6f98f0,
  between the neighbours, claimed by both), BWEditNet and BayesNode (8 B `.bay`, never zero-padded to 8 in retail), simMovingInterior
  (its own 9 B string is at 0x715270 without the `.sae` that follows it in the object). These are cases for E2 and test data for D3.
- **1 parked for a text difference**: simPalette (a 131-character message at `_DATA`+6 is not in retail; its other strings are).
  It needs the 1999 text: B2/B3 list.
Each parked line in `tools/swaps.txt` states its reason. Nothing to do.

### B2. Near misses
List: `python3 -I` over `tables/tu_report.csv`: files not in `tools/swaps.txt` with DIFF functions whose missing bytes
(`size * (1 - similarity/100)`, summed) plus UNPLACED bytes are at most 64. At handoff: SimPlaceContainer (1), ts_partInstance (2),
simdebris (3), simGuiComboBox (4), then the next in the list. Per file, the backport skill's "Loop for one file": `port_file.py NAME
--init`, `funcdiff.py` on the differing function, then spellings with `try_variants.py`. Read `traps.md` "Compiler behaviour" and
`BORLAND_QUIRKS.md` §1 first: most 1-4 byte differences are a cast, a temporary, a statement order, or a calling convention.
**Budget per function:** 3 `try_variants` files (up to 8 variants each) or 12 builds, whichever comes first. **Gate per file:**
`port_file.py` prints the swaps line and `check_state --m4` passes with it; at the end `--full`. **Stop:** budget used -> record
(function, retail address, the differing instructions on both sides, variants tried) in PROGRESS_LOG and go to the next file. A
difference that needs a class-layout change is an escalation (rule 4). Every solved case: one row in `BORLAND_QUIRKS.md` §1 and
a comment in the recon file saying what retail shows.

### C1. Second target: compare back-ported files with the tool binaries (decision gate inside)
Idea (F5): the tools hold another 1999 build of shared engine files, with assertions on. If our compiler reproduces those bytes,
parked files (streamio, stringTable, tagDictionary) can be verified there, and assert texts check the 1999 source text.
1. Write `scripts/tool_compare.py OBJ EXE...`: for each public function of the OMF object (`calibrate.parse_omf`, as `find_whole.py`
   does), search its bytes with fixups as wildcards in each EXE's first section; print one line per function and exe: found once /
   several times / not found, and a summary `N of M functions found whole`. Read exes with `python3 -I`, never run them.
2. Build with assertions on: Tribes turns them on with `DEBUG` (`tribes/darkstar/Core/inc/base.h`). Compile a recon file with the
   calibrated flags plus `-DDEBUG` into `work/dbg/` (`calibrate.compile_at(src, out, c.BASE + ' -DDEBUG')`; do not touch `work/m4`).
3. **Calibration (the decision gate):** take three files that already match retail and that the tools name: `filrstrm`, `blkstrm`,
   `g_pal`. Run step 2 and `tool_compare.py` against `mpMerger.exe`, `TexTable.exe`, `zedLight.exe`, `VT.EXE`.
   - If at least half of their functions are found whole in at least one tool: **go.** Record the table; then run the parked files
     (streamio, stringTable, tagDictionary) and the B2 files the tools name; report which functions match there.
   - If almost nothing is found: try once without `-DDEBUG` and once with `-DDEBUG -v`; if still nothing, **no-go**: record
     "the tools' code generation does not match our compiler and flags (F6)" with the table, and stop C1. That is a valid result.
**Gate:** the calibration table and the go/no-go line are in PROGRESS_LOG. **Stop:** as above; do not start changing compiler flags
beyond the two variants.

### C2. Unpack and triage the pre-release installers
Use the `evidence-intake` skill. Targets: `data/archive/ATR 1 (Jan 21 1998).exe`, `ATR 1 (Feb 6 1998).exe`, `ATR 2 (July 31 1998).exe`,
`Players Council Aug 26 1998.zip`, `ATR 2.1 Promotional.zip`, and the cabs in `data/pick/*/data1.cab`. Unpack each into
`data/extract/<name>/` with `7z x -o...` (or `scripts/iscab.py` / `scripts/iso_bin.py`); never run an installer. Then
`python3 -I scripts/pe_triage.py data/extract --csv work/triage/extract.csv`. A game exe not yet in `data/builds` (compare sha256 with
`tables/evidence_builds.csv`) is copied there as `Starsiege_<protocol digits>_<yyyymmdd>.exe`; then regenerate
`tables/evidence_builds.csv` (command in the skill) and add inventory rows to `docs/RELEASE_BUILDS.md`.
**Gate:** every archive in `data/archive` has a row in RELEASE_BUILDS saying examined or why not. **Stop and report at once** if any
file shows `dbg` other than `-` with a Borland toolchain, or a `.tds`, `.map`, `.obj`, `.lib`, `.cpp` or `.h` file appears in an
extract: that changes the plan (rule 4).

### D1. `check_state`: compile in parallel, skip unchanged files
Today the loop in `tools/check_state` compiles 168 files one after another on every run. Change: (a) a key file `work/m4/NAME.key`
= sha256 of the source, of every file under the private include tree and `tools/shim_inc`, and of `scripts/calibrate.py`; skip the
compile when the key is unchanged and the object exists; (b) run the remaining compiles 4 at a time (`scripts/compile_coverage.py`
already runs bcc32 under Wine with `-j 4`). Keep the order of `work/m4/all.swaps` exactly as now (it is link-relevant) and keep
`COMPILE FAILED` reporting. **Gate:** two `--full` runs (cold, then warm) print the same VERDICT and PREP lines as before the change;
report the three wall times. **Stop:** any difference in a verdict line -> revert the change (`git checkout tools/check_state`).

### D2. Guard hook: block only real writes
`.claude/hooks/guard_check_state.sh` blocks any shell command that mentions a protected path and contains words like `cp` or `rm`
anywhere, so writing a doc that names the path is refused while a relink runs. Make it block only when the protected path is the
**target**: a redirection (`>`, `>>`, `tee`) into it, `sed -i`/`cp`/`mv`/`rm`/`git checkout|restore` with it as an argument, or
`open('<protected path>...', 'w'|'a')`. Write `work/hook_test.sh` that feeds the hook 10 JSON inputs with the lock held by a live PID
(5 that must be blocked, 5 that must pass, among them a heredoc into `docs/` whose text names the path). **Gate:** the test prints
10 of 10. **Stop:** if a must-block case passes, keep the old hook.

### D3. Placement checks for shared-string `_DATA` (F3)
In the delinker's `--prep-only` pass add two failures, so these cases cost seconds instead of a relink: a `_DATA` address that is
not a multiple of 4; a `_DATA` of at most 16 bytes whose bytes occur more than once in retail's data and that has no fixup pointing
into it from the object's own code. Message: `SWAP FAILED <obj>: shared-string _DATA (BORLAND_QUIRKS O3)`. Test with a scratch swaps
file (copy of `work/m4/all.swaps` plus the two parked lines for grdHeight and simGuiTestCtrl). **Gate:** both fail in `--prep-only`,
and `check_state --full` still passes with the committed list. **Stop:** if any of the 177 committed swaps fails the new check,
remove the check and record which file tripped it (that is information about F3).

### B3, E1, E2 (not for the cheaper model; listed so they are not lost)
- **B3** larger back-ports, in this order: gsdevice, simGuiTextEdit, esfTrail, gOGLSfc, gfxPlugin, simGuiPlugin, netCSDelegate,
  simVolumetric, simWorld (ctor at 0x58bf50). They need 1999 class layouts; `getCC()` is computed inline from fTOC in retail.
- **E1** pilot (plan §0a, M5b): candidates are the event classes with a pack/unpack pair between 0x420fa8 and 0x422764
  (`MissionInfoEvent`, `ServerPriorityMessageEvent`, `PlayerReadyEvent`, ...); probably one source file. Their decompiled code is
  in `data/ghidra_export_retail` (A2).
- **E2** why some files have no shared-string copy (precompiled headers? a 1999 header difference?) and what kept unreferenced
  code in the 1999 link. C1's tool binaries may show whether those strings exist in other 1999 builds of the same files.

## 4. Proposed in the 2026-11-18 reviews, agreed or noted, NOT done and not packaged above (so they are not lost)
| item | what | when |
|---|---|---|
| Agent definitions | `.claude/agents/matcher.md` and `verifier.md` still describe the old loop (done = `tools/ssdiff`); they should name the backport skill, `port_file.py` and `check_state --full`. `splitter.md` and `toolchain.md` describe finished work: merge into one owner of the delinker and linker rules. | before agent teams are next used (owner agreed to defer) |
| Parallel agents | `work/m4` is hard-coded in 8 scripts and `check_state` has one lock file: two matchers at once would overwrite each other. Needs a work-folder parameter and `flock`. | with the item above |
| Table of 1999 differences | The differences between retail and Tribes (no `FLOAT_2PI`, `writeString` without `maxLen`, `TS::Material` two renderer pointers, ...) are prose in `HANDOFF_MATCHING.md` §6 and `PROGRESS_LOG.md`. A table `tables/differences_1999.csv` (file, symbol, retail address, what retail shows, evidence) would serve the owner's preservation goal. Descriptions only, no source text. | any time; cheap model can do it from the two docs |
| Communals in `tu_report.py` | Inline and template functions are checked only by the relink, not per function. | when a relink failure points at one (stronger model) |
| Brief generator, work queue, auto-fixer, `docs/LARGE_FUNCTIONS.md` | Plan §6a/§6b machinery for code without a Tribes file. | decide after the pilot (E1) |
| Handoff docs | Six overlap: `HANDOFF.md`, `HANDOFF_MATCHING.md`, `HANDOFF_REVIEW.md`, `HANDOFF_UPDATE_2026-11-16b.md`, `STATUS.md`, `NEXT_SESSION_PROMPT.md`. Fold the two small ones into `PROGRESS_LOG.md`; keep `HANDOFF.md` for the naming pipeline and `HANDOFF_MATCHING.md` for the matching track. | owner's call |
| Runtime banner (F6) | Which compiler release the 1998-banner builds came from is not investigated; C1's calibration is the first test. | after C1 |
| Backup | Nothing is pushed and `recon/` has no remote: all work is on one disk. `tools/make_transfer_bundle.sh` exists. | owner's decision (E3) |

Already applied this session (nothing left to do): the allowlist rule in `.claude/settings.json`, the done-rule and pointers in
`CLAUDE.md`, the status table synced from the relink, plan §0a with milestones M5a/M5b, `BORLAND_QUIRKS.md`, the three new scripts,
the two new skills and the backport skill's `traps.md`.

## 5. What to report at the end of a session
The figures block from `python3 -I scripts/status_figures.py`; per package: gate output, or the stop reason; any escalation
question; the two commit hashes. Nothing else is needed.
