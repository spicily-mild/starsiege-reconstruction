# Matching-build track: handoff (2026-11-17, updated at the end of the session)

> **2026-11-18:** the current state is in `STATUS.md` and the current work in `WORK_PACKAGES.md`. In this file §1-§7 describe the
> state of 2026-11-17 (29 to 77 files; now 169) and are kept as background; **§8 (traps) is current** through trap 19, and the
> backport skill's `traps.md` is its short form.

Read after `CLAUDE.md` and `STATUS.md`. This is the curated summary of the work recorded step by step in `PROGRESS_LOG.md`.
Older analysis material (names, formats, recordings, AI) is in `HANDOFF.md`; it still applies but describes the previous Windows/claude.ai workflow.

## 1. Where we are
The goal is C++ that compiles with the original toolchain to a byte-identical retail 1.000 exe. In one sentence: **the toolchain is identified and verified, and the retail exe
relinks from delinked objects plus the original libraries, and 29 source files (25 Tribes files unchanged, 4 back-ported to 1999) already replace their
delinked bytes in one relink with the exe still identical. The work now is back-porting more Tribes files and writing 1999 headers; Starsiege-only code comes later.**
| milestone | state |
|---|---|
| M0 toolchain | **met**: BC5.02 flags, TASM 5.2, ILINK32 identified; 135/199 Tribes functions compile to identical bytes; 26 TASM segments identical |
| M1 split map | partly: `.text` 100% covered, but only 23.8% is evidence-backed (anchored files 21.9%, libs 1.9%); the rest are class groupings (`SPLIT_MAP.md`) |
| M2 shim rebuild | **met**: relink identical outside the 541-byte mask and `.reloc` order; **runs to the main menu under Wine** (2026-11-17) |
| M3 harness | partly: `tools/ssdiff`, `match_status.csv`, work queue `scripts/tu_report.py`, integration relink (`check_state --full`). No auto-fixer, no briefs |
| M4 | **met** 2026-11-17: TASM-built `m_matf` swapped in, exe identical outside the mask and `.reloc` order (`delink_retail.py --swap`, `STATUS.md`) |
| M5 | in progress: 65 of the 72 most-populated Tribes TUs compile; 29 files (`tools/swaps.txt` + `m_matf.asm`) swap in at once, identically: 3.90% of game code, 2.28% of game data from source |

## 2. Environment (all verified working)
- Repo `~/claude/transfer/linux_kit/starsiege` (git; public since 2026-12-03: `main` and `recon/` as branch `recon`, rule in CLAUDE.md; `tribes/` is never pushed). `data/`, `work/`, `tribes/`, `recon/` are git-ignored.
- **Wine prefix `~/.wine-bc5`**: Borland C++ 5.02 in `C:\BC5` (CFGs point at `C:\BC5`), TASM32 5.2 in `C:\TASM` (extracted from the owner's third-party MSI; the installer was never run).
- **`.venv`** (`.venv/bin/python`) has `capstone` and `pefile`; the delink scripts need it. Everything else is stdlib (`python3 -I` for scripts that read game data).
- **Verify everything:** `tools/check_state` (30 s) or `tools/check_state --full` (adds the retail relink and the integration relink of every `recon/` file, about 3 minutes; `--full --each` also swaps each file alone). Must print `ALL CHECKS PASSED`.
| tool | use | trap |
|---|---|---|
| `tools/bcc32` | compile (`-c`) | use `scripts/recon_build.py` / `calibrate.compile_at`: flags `SETS['base']`, includes `glob_inc()` (`tools/shim_inc` for `powf`, `recon/include`, `work/gen_inc`), compiled from the library folder as `code\\<file>.cpp` |
| `tools/ilink32` | link | **use a response file** (`@x.rsp`, one item per line, as `BORLAND.MAK`): on the command line the object after `c0w32.obj+` is silently dropped |
| `tools/tasm32` | assemble | `/` starts a switch, so use backslash paths; **crashes with more than ~13 `/i`**; `Core/inc/types.inc` needs a 1-line shim (`EXTERNDEF` is a keyword in 5.2) |
| `tools/ssdiff` | per-function byte diff vs retail, `match_status.csv` | addresses in `verified_matches.csv` are **1.004** addresses; ssdiff translates to retail through `crossbuild_1004_1000.csv` |
| `tools/check_target`, `tools/check_state` | environment / state checks | |

## 3. What exists
**Scripts (repo `scripts/`)**
- Toolchain: `calibrate.py` (compile Tribes TUs under 16 flag sets, diff vs retail, OMF parser), `near_miss.py`, `calibrate_asm.py` + `apply_asm_ranges.py` (assemble Tribes `.asm`, find in retail, carve `exact` ranges), `fix_dtor_names.py`.
- Retail analysis: `run_retail_passes.sh` (naming pipeline on the retail exe into `work/out1000/`), `carry_names_retail.py`, `make_retail_function_list.py`, `class_diff_retail.py`, `retail_recon.py`.
- Split map: `split_text.py` (stage A: libs + anchored files), `split_gaps.py` (stage B: class runs, `--eval`), `split_data.py` (data cores), `scan_lib.py`.
- Swapping/reconstruction (2026-11-17): `delink_retail.py --swap OBJ _TEXT=.. [_DATA=..]` (repeatable) or `--swaps FILE` (any number of compiled objects at
  once; places their data, BSS, communals and startup records), `obj_externs.py` (an object's externals/communals resolved from retail), `recon_build.py`
  (compile a `recon/` file), `compile_coverage.py` (which Tribes TUs compile, `tables/compile_coverage.csv`), `find_whole.py` (objects whose code+data occur whole
  in retail), `tu_report.py` (per-file work queue, `tables/tu_report.csv`), `gen_strings_h.py` (regenerates the `tag2bin` headers into `work/gen_inc`).
- Delink: `omf.py` (OMF reader/writer, byte-faithful for bcc32's records), `omf_smoketest.py`, `delink.py` (one TU out of a PE), `libsyms.py` (BC5 library modules placed in an exe, symbols, communals), `delink_retail.py` (the giant-object relink), `rsrc_to_res.py`, `delink_test/` (two-file test program with known ground truth).
**Tables (`tables/`)**: `compile_coverage.csv`, `tu_report.csv` (2026-11-17), `function_names_retail.csv` (13,376 retail functions, 4,329 carried names), `split_map.csv` / `link_order.txt` (code), `split_map_data.csv`, `match_status.csv`, `asm_scan_retail.csv`, `rtl_scan_retail.csv`, `class_diff_retail_1004.csv`, `ctor_dtor_renames.csv`.
**Docs**: `TOOLCHAIN.md` (flags, linker, assembler, uninitialised bytes), `SPLIT_MAP.md`, `DELINK.md` (design + every stage's result + all traps), `HARNESS.md`, `MATCHING_BUILD_PLAN.md` (the plan; §2 and §3 have been corrected where the experiments disagreed).

## 4. Verified facts (do not re-derive)
**Toolchain**
- Compiler flags (Tribes `BORLAND.MAK`, without `-v`): `-5 -O2 -a4 -f- -ff -k- -x- -pr -Jg -V -P -tWE -DBORLAND -DSTRICT -DEXPORT= -DWIN32`. `-pr` is essential (0 matches without), `-v` makes it worse.
- Linker: **ILINK32** `-c -w-dup -V4.0 -s -m -v -Tpe -aa c0w32.obj+ <objs>, <exe>, <map>, import32.lib cw32mt.lib, <def>, <res>`. Retail used the **static multithreaded RTL `CW32MT.LIB`** (186+ modules byte-exact) and was linked as **`xrBStarsiege.exe`** (the export directory stores the output name).
- Assembler TASM 5.2: 26 Tribes `.asm` segments (52,552 B) are byte-identical to retail (whole modules `m_matf`, `rn_persp` code+data, `p_rastdc`, `b_blit`, `ts_fast`, ...); 12 other `.asm` files are not in retail at all; `rn_filln.asm` matches 48% (changed).
- **ILINK32 leaves some bytes uninitialised** (leaked memory): PE timestamp, section-header pointer fields (12 B each), import-descriptor timestamp/forwarder and name pad bytes, resource-directory timestamps, thunk padding, 8 bytes after the startup tables, `LEDATA` gaps in library modules. 540 bytes in the whole exe. A relink is "identical" outside that set (`delink.PE.uninitialised_fields`, `delink_retail.py` verdict).
**Retail exe layout** (VAs): c0w32 startup code 0x401000-0x401108; **game code 0x401108-0x6a6684** (ends with the last file's type descriptors); RTL 0x6a6684-0x6b301c; import thunks 0x6b301c-0x6b376a (310, linker-generated). `.data` 0x6b4000: startup table (316 records, INIT group then EXIT group, game then RTL entries in each; **the linker adds 2 to exit priorities**: object 32, exe 34) to 0x6b4768, c0ntw data 0x6b4770, **game data 0x6b47e4-0x71abfc**, RTL data to 0x71d394; **game BSS 0x71d394-0x845f5c** (BSS starts right after the last initialised data, inside the file-backed zero padding), RTL BSS, c0w32 BSS last. 310 imports / 11 DLLs, 8 exports (3 game: `_m_Point3F_len/lenf/normalizef` from `m_matf.asm`), 31 resources, 73,434 relocations.
**Borland link mechanics** (details in `DELINK.md`): objects are placed in link order, each segment contribution dword-aligned; within an object `_DATA` = variables then string pool; **type descriptors (`__tpdsc__`) are in the code segment after a file's functions, vtables in data after `_DATA`** (both are communals that the first defining object keeps); import thunks are generated by the linker from `IMPORT32.LIB` definitions (internal names); the game **defines its own `_malloc/_free/_calloc/_realloc/operator new[]/delete/delete[]`** and `WinMain`, which library modules reference; `.reloc` holds the same entries as retail, but its order within a page follows a rule not yet understood (not simply object order, see §6).
**Tribes vs Starsiege**: the Tribes source is right for many TUs but not all (`~Dictionary`, `~DataChunker` bodies differ; `m_qsort` is register-convention in retail; `SimGui::Control` gained 2 virtuals in 1.004). 1.004 is a superset of retail (31 classes only in 1.004).

## 5. Reproduce the main results
```
tools/check_state --full                      # everything below in one go
.venv/bin/python scripts/calibrate.py         # 16 flag sets; base: 135 exact / 199 (157 with call targets)
python3 -I scripts/calibrate_asm.py           # 26 asm segments identical to retail
.venv/bin/python scripts/delink_test/run_stage2.py   # PASS: delinked TU relinks identically (after sh scripts/delink_test/build.sh)
.venv/bin/python scripts/delink_retail.py     # VERDICT: size equal; 0 bytes outside mask and .reloc; same 73,434 relocation entries
```

## 6. Next (2026-11-17)
**Shortcut (2026-11-17):** `scripts/port_file.py NAME [--init]` does copy + build + report + find_whole in one call and prints the swaps.txt line; `scripts/funcdiff.py OBJ SYM` diffs one function against retail; `tools/check_state --m4` (~70 s) while iterating; skill `.claude/skills/backport`.
**How a file is done:** copy the Tribes file to `recon/<library>/code/<file>.cpp` -> `.venv/bin/python scripts/recon_build.py <it>` (object in `work/m4/`) ->
`.venv/bin/python scripts/tu_report.py work/m4 --file <name>` (first difference per function) -> edit until every function is EXACT -> `find_whole.py work/m4`
(code AND data must occur whole; data differences are often `__FILE__`, unused globals or strings) -> add `recon/... <_TEXT> [<_DATA>]` to `tools/swaps.txt`
-> `tools/check_state --full`. A shared-header change goes to `recon/include/` (searched before the Tribes headers) and is re-verified by the integration relink.
**Queue (fourth session):** `ts_camera`, `ts_PointArray`, `itrinstance`, `ts_CelAnimMesh` done; re-run coverage/tu_report, then (itrinstance, ts_PointArray, ts_CelAnimMesh),
then gsdevice, gOGLSfc, netCSDelegate, simStarField, MissionEditor, simPlanet. Widen `compile_coverage.py` beyond 72 TUs for more files.
**Camera (done):** one TOC stack at +0x10c, TOW +0xa4 recomputed per call, TOS +0xd8 cached under flag +0x132, no fCC (getCC open). Tools: `tu_report.py --disp/--disp-all` (offset table), `sizeof_probe.py
[--members]`, `objdis.py`, `swap_coverage.py`. Parked: `simGuiTextWrap` (no `_DATA` in retail, see PROGRESS_LOG), `streamio`.
**1999 differences found so far** (developer history; details and addresses in `PROGRESS_LOG.md`): `m_matf.asm` no `FLOAT_2PI`;
`gwDeviceManager` no `gfxDll`; `m_qsort` and `convertClassName` not `__cdecl`; `~DataChunker`/`~StringTable` no heap check; `writeString`
without `maxLen`; `fxRenderImage` +1 float; `TS::Material` two renderer pointers; `SimGui::Canvas` 3 update rects + 2 members;
`SimGui::Control` two scroll virtuals; `GridBlock` no cover bitmap; `GWCanvas::surfaceChanged` out of line; behaviour changes in
`resManager`, `consoleInternal`, `simVolume`, `simGuiCtrl`, `UDPNet`, `simPath`, `netPacketStream`, `simCanvas`.
**Old stage-4 idea** (a verified per-file split before swapping) is superseded: boundaries are verified by the files that swap in; the `.reloc` order rule is still open.

## 7. Other open work
- M3: auto-fixer for mechanical compile errors, brief generator; distance/slot verdicts in ssdiff; `tu_report.py` does not cover communals (inline/template functions) yet.
- The 7 Tribes TUs that do not compile use DirectInput 8 / later Win32 (post-1999 code).
- `.reloc` order: **real objects reproduce it** (all 17 pages fully inside recon files match retail; `scripts/reloc_pages.py`, `DELINK.md`). It converges as files swap in; for the delinked rest, a documented post-link `.reloc` rewrite. Run `reloc_pages.py` after each relink: a fully covered page that differs flags wrong fixup targets in a recon file.
- Naming: 846 verified 1.004 names have no crossbuild pair; 3 communals (`@$xt$p8typeinfo`, `@$xt$10Bad_typeid`, `@$xt$8Bad_cast`) have no game copy found; 6 library segments still ambiguous.
- Starsiege-only code (about 43% of `.text`) has no source: plan §9a tier V3 (readable, behaviour-checked C++ for the understood systems).

- **Tooling for the back-port loop (2026-11-17, to cut tool calls and tokens per file; 1-5 done, tested on WinTools and simTreeView):**
  1. `scripts/port_file.py NAME`: one command for the inner loop (build, `tu_report --file`, `find_whole` on that object), one compact table.
  2. `scripts/funcdiff.py OBJ SYM [ADDR]`: compiled vs retail disassembly of one function, aligned, only the differing hunks.
  3. Project skill `.claude/skills/backport/` holding the §6 recipe and the §8 traps, loaded on demand instead of re-reading this file.
  4. A hook that blocks edits to `recon/include/` and `scripts/delink_retail.py` while `check_state` runs (lock file).
  5. `tools/check_state --m4`: only the recon compile + integration relink, for iterating; `--full` stays the gate before a commit.
  6. `/fewer-permission-prompts` to allowlist the common read-only commands.
  7. (2026-11-17, after ts_camera) `scripts/try_variants.py NAME FILE VARIANTS`: rebuild once per spelling of a snippet, one summary
     line each, file restored; `tu_report.py --file` prints `hint:` lines when a DIFF function's retail extent is longer than compiled
     and the next functions in source order are UNPLACED (they are probably inside it), and for UNPLACED functions before the
     first placed one. `port_file.py` places an ambiguous `_DATA` (`xN`) by neighbours and pointers (place_data).

## 8. Traps already hit (each cost time)
1. ILINK32 on the command line drops the object after `c0w32.obj+`: always a response file. The relinked exe's export name must equal the output file name.
2. `verified_matches.csv` / Ghidra export / names are **1.004** addresses; the calibration prints retail addresses. Only 7,117 functions are paired (`crossbuild_1004_1000.csv`).
3. `re.finditer` returns non-overlapping matches: in zero-filled regions it hides true hits. Use a lookahead `(?=pattern)`.
4. capstone `disasm` stops at the first undecodable byte (skip one byte and continue). Disassembly of data as code is harmless if you only fix up calls to known symbols.
5. Short library segments match game code by chance: accept a library module only if its code is in the library block. Ambiguous modules: disambiguate with external addresses, free space, reference counts.
6. `ILINK32` output has uninitialised bytes (mask) and processes fixups in object order (`.reloc` order): compare with the mask, not byte for byte; a control relink of the original objects is the way to learn what is noise.
7. TASM crashes with many `/i`; `types.inc` needs its shim; `rm -rf` with a relative glob after `cd` is blocked by the safety check (use absolute paths, or just don't delete).
8. CSV writers: keep `lineterminator='\n'` (the tables are LF); `verified_matches.csv` is generated by `verify_matches.py`, so hand edits are overwritten on a rebuild; `fix_dtor_names.py` keeps its rename log if re-run with nothing to do.
9. ILINK32 misorders objects when their file names add up past a limit (seen at 57 objects named `swap_<name>.obj`/`game_NN.obj`): keep object file names short (`delink_retail.py` uses `g00.obj`/`s00.obj`).
10. Compile from the library folder as `code\\<file>.cpp` (`calibrate.compile_at`): `__FILE__` strings are part of `_DATA`.
11. Never run `work/bin/*.codeonly.exe`. Running a relinked game exe needs the owner's go-ahead. Everything derived from Tribes stays out of anything that could be published.
12. A VERDICT test must match `, 0 of them outside .reloc` (with the comma): plain `0 of them` also matches `124130 of them` (cost one false
    PASS). When a relink fails, run `scripts/anchor_shift.py` (first misplaced `anc_<addr>`): the shift points at the culprit.
13. Communals with identical bytes (e.g. `Vector<T>::~Vector` for different T) can be swapped by the byte-fill; the linker then drops a
    copy defined earlier and everything after moves. `delink_retail.py` now picks the one nearest in the object's own communal order.
14. Tribes originals that need a 1999 header change stop compiling against `recon/include` (streamio, simGuiCtrl): compile coverage counts
    Tribes originals, the `recon/` copies are what build.
15. UNPLACED does not mean "not in retail": `work/out1000/functions.csv` folds short functions into a neighbour or its constant pool. Deleting
    them from ts_camera cost three rebuild rounds; all 6 were in retail. Read the `hint:` lines and the trailing bytes first.
16. `tables/rtti_classes.csv` is 1.004 data (its vtable addresses point at filler in retail). Retail 1.000: `work/out1000/classes.csv`.
17. **ILINK32 silently leaves out a listed object that nothing references** (2026-11-17). Swapping shellOpenPlugin cut the delinked
    simWinConsolePlugin code (0x598e64-0x5995c0, dead in Starsiege: no fixup anywhere points into it) into its own object `gNN`; ILINK32
    printed nothing, left it out, and everything after moved by -1,884 B (then `delink_retail.py` crashed on the size difference).
    Not a name/count/order limit, not stale `.il?` state; an `EXTDEF` or a fixup in a debug segment does not pull it in. How the 1999
    link kept that code is open. `delink_retail.py` now checks that every listed object has a public in the map and prints
    `VERDICT: ILINK32 DROPPED ...` naming it. Fix: park the swap that isolates the dead block (shellOpenPlugin is parked in swaps.txt).
    **Segment form (2026-11-26, netStats_p1):** an object kept for its data can still lose an unreferenced _TEXT; the check above does
    not see it (the data anchor is in the map). g00 (retail 0x401108-0x401218, unreferenced inline helpers) was dropped this way, code
    -272; `delink_retail.py` now makes the next delinked part reference g00's code anchor. Other gNN get the chain reference already.
    Guard (same day): after the link every delinked part's anchors are looked up in the map per segment; a missing one ends the run
    with `VERDICT: ILINK32 DROPPED ... gNN.obj _TEXT (anc_ADDR)`. `SS_NO_G0REF=1` reproduces the g00 case. Sign without the guard:
    every swap from the first on is low by exactly the size of the delinked piece before it, and its `anc_` name is not in `x.map`.
18. **The linker lays out a communal with the FIRST object in link order that defines it** (2026-11-18). If retail has communal X in a
    later swap's range (that swap "keeps" it) but an earlier swap also defines X, the earlier one gets it: the earlier object grows, everything
    after shifts (simGuiConsolePlugin +52 B with simLightGrp's `Vector<SimSetIterator::Entry>`). While X's range stays delinked, the delinked
    part exports X by name and nothing grows, so the conflict only appears once both files are swapped. `delink_retail.py --prep-only` reports
    it ("keeps communal ... but X (earlier in link order) defines it too"). Since 2026-11-18 the delinker drops X from the earlier objects
    itself (`scripts/omf_communal.py`; an EXTDEF between the COMDEFs crashes ILINK32, so the entry stays as a zero-length placeholder).
    Variant: X referenced only indirectly (a type descriptor naming its base's) with retail's copy in a delinked block: nothing exports
    the name, so the first definer lays it out. Pin it in `tools/communal_pins.txt` (`scripts/find_pins.py OBJ` finds the address).
    **A pin's address is not proven by the relink when only a dropped communal refers to it** (2026-12-02, aiManeuver_p32): a destructor
    or inline virtual is named only by its class's vtable, the part's copy of that vtable is dropped for retail's, and sibling classes'
    inline destructors are byte-identical (0x42d96c and 0x42d9ec), so a search by bytes finds the first. Take such an address from the
    retail vtable's slot (`retdata.py BLOCK`, block = vtable - 0xc: descriptor, 0, 0, slots). For the same reason a wrong virtual list in
    the class declaration passes strict compare, preflight and the relink (a `DECLARE_PERSISTENT` retail does not have): before a
    vtable pin goes in, `.venv/bin/python -I scripts/vtable_check.py PART` must print `0 disagree`.
19. **A vtable cannot be located by its bytes** (2026-11-18). Outside its fixups a vtable communal is all zero, so the delinker's
    byte search for communals an object keeps but never references matched `@TS@RenderItem@3` (20 B) on 20 zero bytes after
    terrainPlugin's and interiorPlugin's data, and on the first 20 B of `SimCollideable`'s 192 B vtable after esfObjectPersTags (the other
    172 B then formed an unreferenced block that ILINK32 dropped: trap 17 for data). Result: data shifts of -20, -20 and -192 B with every
    swapped file still at its retail code address. `delink_retail.py` now requires retail relocations at exactly the communal's fixup
    dwords (`reloc_ok`) and agreement with what all swaps' fixups establish (`KNOWN`, `consistent`). Diagnose such shifts with
    `python3 -I scripts/relink_triage.py`: it lists every step in the anchor shift with the swapped files in the span before it.
20. **A code communal can be matched by its bytes onto a neighbour's thunk** (2026-11-26, simGuiHudBase_m7). The object's unreferenced
    communal `VectorPtr<void*>::front` is `call begin; ret` (8 B, the call a fixup wildcard); the byte search matched it onto retail's
    8 B thunks right after the swapped code (HudMapView::inspectRead/Write = `call Control::inspect*; ret`) and the relink shifted +8 far
    away (first step at 0x404cc0). Sign: the SWAP line's text range is longer than the object's code, and "communals this object defines
    first" names one that the file has no use for. Fix used: write the neighbour functions into the part (they were real code anyway);
    a tool guard (reject a match whose fixup lands on a named non-communal function) is not built.

21. **A missing override in a local class declaration renames a retail function** (2026-11-26, fearGuiIRCActiveFormat). A TU that
    re-declares a base class locally (here GuiTextFormat, whose code is in another file) emits that class's vtable communal; every slot
    it does not override points at the base's function, and the delinker then exports the BASE's name at retail's override address, so
    an unswapped caller of the base (`call TextFormat::onRender`) is linked to the override: a 4-byte call fixup differs in code that is
    not ours. Sign: a few bytes outside .reloc in an unswapped block, at `call` operands. Fix: compare the class's retail vtable with its
    base's slot by slot (rtti_classes_retail.csv gives both) and declare every overridden slot (here read, write, inspectRead,
    inspectWrite, onRender, getHeight).
22. **A library function called under its other name pulls a module retail does not hold** (2026-11-27, SaveGameRest_p1). The part
    called `mkdir("savedGames")`; retail's call (0x555cf2) goes to 0x6ac3d0, CW32MT.LIB module MKDIR.C, public `__mkdir`, the C name
    `_mkdir` (BC5 `DIR.H` declares both; `mkdir`, public `_mkdir`, is a separate 8-byte stub module). A call target is a fixup, so every
    per-function tool said EXACT and the placement check passed; the linker then took the stub from the library and the library tail
    from 0x6ac838 lay 8 B late. Sign: `relink_triage.py` lists swapped files "differing" by 1-15 bytes that are all call operands, 8 B
    (or another small constant) off, with targets above 0x6a6684 (RTL code) or 0x6b301c (import thunks); "0 steps" in text, data and
    bss anchors. It is NOT a data shift, though the operands look like data addresses (they are rel32 displacements: add the site).
    Find it: compare the publics of `$SS_WORK/relink/x.map` with `work/retail_relink/x.map` above 0x6a6684 (the first shifted name;
    the public only the failing map holds just before it). Before a relink: `.venv/bin/python -I scripts/probes/lib_extern_check.py
    --obj OBJ _TEXT=ADDR [_DATA=ADDR]` (or an `all.swaps`): it flags an external that reaches RTL code under a name the passing relink
    does not hold there. Other pairs of this kind in the Borland headers: `rmdir/_rmdir`, `chdir/_chdir`, `getcwd/_getcwd`,
    `unlink/_unlink`, `access/_access`, `open/_open`, `strdup/_strdup`, `stricmp/_stricmp` (not measured: each is a candidate only).
- **`delete` vs `delete[]` passes the per-function compare (2026-11-29, vehicle_m5g):** `port_file.py` says EXACT (call targets are not compared), but the
  placement step stops with `externals resolve to ... several retail addresses: ['@$bdele$qpv']` (operator delete 0x448508 and delete[] 0x44854c). Run
  `.venv/bin/python -I scripts/probes/multi_resolve.py OBJ _TEXT=ADDR _DATA=ADDR`: the fixup that reads 0x44854c is a `delete []` in the source.
- **`try_func.py -S` is a LENIENT compare (2026-11-29, hudChat addLine 0x524ef8):** `-S` ignores register names (`-s` stack slots). A match
  there printed SAME-SHAPE and was taken for exact: the relink failed with 14 bytes inside the function (ebp vs eax), and before that on an
  unresolved `SimGui::teamIndex`. Since 2026-11-30 a lenient match prints `REGISTERS-ONLY` / `SLOTS-ONLY` with the strict figure (record
  `functional`, do not swap) and a DIFF line under a flag gives both figures. Judge a round of spellings with plain `try_func.py`
  (`variant_sim.py`, `multi_variants.py` run a round); before a part goes into `tools/swaps.txt`: `scripts/swap_preflight.py`.
## 9. Pending owner decisions
Commit/push policy (since 2026-12-03 `main` and `recon` are public and pushed after every commit; `tribes/`, the exe, game data, retail bytes and listings never). Settled 2026-11-17: the relinked exe may be run (it was, to the main menu);
`recon/` exists as its own local git repo (no remote).
