---
name: backport
description: Back-port one Tribes source file to its 1999 Starsiege version until it byte-matches retail and swaps into the relink, or bring a batch of files into the relink. Use when the task is to port, match or swap in a TU (ts_material, ircClient, simTreeView, gwCanvas, simBase, ...), to finish or extend a batch of swaps, or to diagnose a failed check_state.
---

# Back-port a file to the 1999 version

All commands run from the project root. Long ones go to a log in `work/`, run in the background; show only the summary.
A file is done when it is in `tools/swaps.txt` and `tools/check_state --full` prints `ALL CHECKS PASSED`.

## Which file next
`.venv/bin/python -I scripts/next_targets.py` ranks every file that is not in the relink by retail bytes per function still to
fix (live figures for files with a recon copy, the parked reason beside each). Take from the top; a parked file with 0 to fix
waits on data or the linker, not on code (its parked reason says which; traps.md).

## Loop for one file NAME
1. `.venv/bin/python -I scripts/port_file.py NAME --init` copies `tribes/darkstar/<Lib>/code/NAME.cpp` to `recon/<lib>/code/`
   (first time only), builds it to `work/m4/NAME.obj`, prints the functions that are not EXACT/CALLS with their first difference,
   the find_whole line, and the `tools/swaps.txt` line to add once everything matches. Later runs: drop `--init`.
   `--all` lists every function; `--disp` / `--disp-all` add the member-offset table (compiled vs retail).
1b. **Check placement and absence first** (thirteenth session; it found most of nine swapped files). A DIFF whose first difference
   is at +0 or says only "length", and every UNPLACED, may be a wrong placement or a function the 1999 file does not have:
   - `.venv/bin/python -I scripts/find_in_retail.py work/m4/NAME.obj [SYMBOL] [--near 0xADDR]`: where the compiled bytes really
     are in retail (100% = there). port_file's "prev/next/order" guesses were wrong three times in one session.
   - `.venv/bin/python -I scripts/absent_check.py work/m4/NAME.obj`: functions whose strings/command names are not in the 1.000 exe
     (ABSENT? = most likely added after 1.000: remove with a `// retail 1.000:` comment and a differences row; CHANGED? = a 1999 text,
     read the retail neighbours with `retdata.py ADDR 0x100 --strings`). Then read what retail has at the next address (`retdis.py`).
   - Member offsets 4 or 8 off over a whole run: `.venv/bin/python -I scripts/offset_pairs.py NAME` (where the shift starts),
     `scripts/class_layout.py HEADER CLASS --range ...` (our member at that offset), `scripts/class_history.py CLASS` (retail size
     per build). The member that moves is the one the 1999 class lacks or adds: a private header copy in `recon/include/`.
   - A literal line number in an assert (`push 0xfe` vs `0xfd`) is `__LINE__`: add or remove one line above it.
   - `__DATE__`/`__TIME__` in `_DATA`: write retail's text as literals (tedwindow: "Feb 20 1999", "17:09:39").
1c. **Lessons of the fifteenth session (four files whole: gOGLSfc, gOGLFn, simLight, simObjectPersTags):**
   - Many members off by one constant from the first member on: the 1999 **base class** differs (SimLight: SimNetObject, not
     SimContainer; -44). `python3 -I scripts/class_vtable.py CLASS [OTHER]` lists the retail vtable beside the base's: the slots the
     1999 class overrides are the virtuals it has; slot addresses "inside" another listed function show where the function list
     (and Ghidra's index) is wrong: sizes in `function_names_retail.csv` can swallow a whole function (initPersistFields looked
     absent; it sat in unpackUpdate's span). A destructor that destroys only the base = the 1999 class has no members with destructors.
   - Retail frame larger by exactly N and the Tribes file has a commented-out local ("Altimor: Unused", a later maintainer):
     restore it; 1999 still declared it (gOGLFn: `float m0[3][3]`, `temp[3][3]`, `coords[2]`).
   - A function nothing calls can still be in the 1999 file: if leaving it out gives trap 17 (ILINK32 drops the delinked block
     before the file), disassemble that block: SimLight's two unused constructors.
   - A feature added after 1.000 shows across files at once (texture-cache frame keys: TextureCache layout, Draw3dEnd statistics,
     touchEntryIfNecessary). Fix the class first; the functions follow.
   - `_DATA` reported whole at one place can be an identical copy of another file's data (gOGLFn 0x716444); the swap then fails
     with `externals resolve to no or several retail addresses`: the code's own fixups give the real base.
   - Tribes keeps duplicate files (Dgfx `gbase.cpp` = Core `base.cpp`); a WHOLE result whose BSS overlaps a swapped file is one.
     Add it to `SAME_AS` in `scripts/next_targets.py`.
2. **Before trusting a function name**, `.venv/bin/python -I scripts/vtable_check.py NAME`: the report places a function that
   differs by order and name, and it has been wrong (simTerrain: retail's `onAdd` was shown as `onSimRegisterTextureEvent`; names
   carried from 1.004 are guesses). A vtable slot is fixed by the class: `MOVED` = wrong placement or another virtual in 1999,
   `NEW-1999` = an override the 1999 file has and Tribes does not, a differing slot count = a virtual added or removed. Every sub-table of a class with several
   bases is compared; the count is checked for the first table only.
3. For one differing function: `.venv/bin/python -I scripts/funcdiff.py work/m4/NAME.obj SYMBOL-SUBSTRING [-C N]`
   (aligned compiled | retail, only the differing hunks; a switch table is one `jumptable` line). Read the first difference:
   - **an engine file (Core, DNet, Dgfx, Ml, Terrain, Ts3, Window, console): ask Dynamix's own June 1999 debug build first**
     (`python3 -I scripts/probes/msvc1999_check.py locals data/tribes_initial_80988cf/darkstar/<Lib>/obj/.../FILE.obj FUNCTION`: the function's parameters and
     locals with types; `type <Lib>/dm*.pdb CLASS`: the class with member names and offsets; `names ROOT WORD`: the signature). A local the tree lacks or has
     commented out ("Altimor: unused") is the frame difference (persist `create`: `char mangledName[128]`); then read retail with those names.
   - `add esp, -N` differs, or only `[ebp - N]` operands: add `-s` (ignores stack slots, shows the real changes) and
     `--slots` (table of stack slots compiled vs retail: where the shift starts is where the 1999 function has one more,
     one fewer or a reordered local). `-S` also ignores which register is used.
   - one operand that is a member offset or an allocation size: a class layout, not a spelling (quirk C9). Run
     `port_file.py NAME --disp-all` over the whole file: the deltas change exactly where a member was added or removed
     (SimTerrain: -4, then -8, then -4 gave two removed pointers and one added). Then `scripts/xref.py --member 0xOFF --in
     NAME.cpp` (or `xref.py 0xADDR` for a static) lists every retail read and write of the unknown member: its users name it.
   - a pushed small constant before an assert call: `__LINE__`. Retail's value minus ours = lines the 1999 file had more
     above that point (volstrm: 124 vs 122); keep the count right when adding comments above it.
   - `push type descriptor; call typeid`: quirk C8, `typeid(*obj).name()`.
   - a global byte read into a local on entry, cleared, and written back before the return: a saved and restored flag.
     `xref.py 0xADDR` lists its other users; the statics beside it name its class (MissionEditor render: the byte after
     `SimGame::isPlayback`/`isRecording`). Declare it in a private header copy; its name is a guess unless a string names it.
   - a local loaded before a call and stored after it without being set first: the 1999 line passes the uninitialised
     variable (simTerrain `calcIntensity`). Look for a comment at that line in the Tribes file: the repository's later
     maintainers sometimes say what a line "used to" be, which is the 1999 spelling.
   - code whole but `_DATA NO`: `port_file.py` prints the base(s) the code implies and the first difference. A string that
     differs is a 1999 text (simPalette); two bases a few bytes apart are a global the 1999 file has more or fewer (simTerrain).
   - a switch whose bound (`cmp eax, N` before the jump table) differs: the 1999 file has another case. Decode retail's
     index table (`retdata.py`) to see which letters/ids map to the new target (SimGuiTextFormat: `<y#>`).
   - a console plugin (`addCommand`/`addVariable`) whose callback switch is shifted by one: list the retail ids and strings of
     `init` (`gfn.py` on it, or `retdis.py`) and drop or add the command (simGuiPlugin `isCursorOn`, gfxPlugin variables).
   - one dead `jmp` after an if-branch: quirk C11 (a case's locals need their own braces), found with `try_variants.py`.
   - `cannot place _BSS from the fixups`: a global only other files use; add `_BSS=HEX` to the swaps line (traps.md).
   - a 1999 function Tribes lacks shows as a long `ret` size: `awk` the Ghidra index (`data/ghidra_export_retail/index.tsv`)
     for function starts in the range; one Tribes function may be several in 1999 (simStarField init, baseShadowRenderImage).
   Raw retail code and data: `.venv/bin/python -I scripts/retdis.py ADDR [N]` (disassembly with names) and
   `python3 -I scripts/retdata.py ADDR [N] [--floats|--strings]` (constants, string pools, a file's data).
   Retail behaviour beyond that: `python3 -I scripts/gfn.py data/ghidra_export_retail 0xADDR` (retail addresses;
   `data/ghidra_export` is the older 1.004 export), `python3 -I scripts/func_summary.py 0xADDR` (calls and strings).
   The Dynamix tools hold debug builds of core stream and graphics files only (`tables/tool_index.csv`,
   `scripts/toolbin_index.py`): no terrain, GUI or editor code. For a file listed there:
   `.venv/bin/python -I scripts/tool_compare.py --compile SRC --out work/dbg`, then `scripts/tool_compare.py OBJ EXE...`.
4. Edit the recon file until the table is empty. **First** `python3 -I scripts/sources.py WORD` for the member, class or signature
   (owner, 2026-11-25: our sources are read before a decision): recon/include may already hold the retail form, other matched
   recon files may already use it. A class layout or declaration change goes into a **private header copy**:
   `cp tribes/darkstar/<Lib>/Inc/X.h recon/include/X.h` (searched before the Tribes headers), change it there, comment every
   retail 1.000 difference with its retail address, and check the size: `scripts/sizeof_probe.py X.h CLASS` against
   `grep ',CLASS,' tables/rtti_classes_retail.csv` (`--members CLASS` for offsets; a private nested class cannot be probed).
   A header change reaches every swapped file that includes it: only `check_state --full` clears it.
   Spelling questions (which cast, temporary, declaration or statement order reproduces a Borland pattern): put the
   candidates in a variants file and run `.venv/bin/python -I scripts/try_variants.py NAME FILE VARIANTS [--show REGEX]
   [--keep LABEL]`; a variant can change a header and the .cpp together (`@@@ recon/include/X.h` section).
   For one function (especially one port_file cannot place, or when the summary line does not move): the same variants file
   with `.venv/bin/python -I scripts/funcdiff_variants.py NAME FILE VARIANTS SYMBOL RETAIL_ADDR RETAIL_SIZE` (`FDS=1` for -S)
   prints the funcdiff similarity per variant. Forms that mattered on Starsiege-only code: quirks C16-C21 (named locals, ternary,
   own loop index, split conditions, declaration order, store-forwarding).
   A scratch compile outside the file: `calibrate.compile_at(src, outdir, calibrate.BASE)` and
   `.venv/bin/python -I scripts/objdis.py OBJ [SYMBOL]` (objdump cannot read these objects).
   **Stop rule:** when two rounds of variants do not move the first difference, park the file with its reason and take the
   next one (toolPlugin: quirk C10 cannot be reached from the source).
5. `port_file.py NAME --apply` writes the line into `tools/swaps.txt` (it replaces the file's parked line), then
   `tools/check_state --m4` (recon compile + one integration relink, about 2.5 min) while iterating and `tools/check_state --full`
   before committing. If it does not pass: `python3 -I scripts/relink_triage.py` (one report: compile and placement failures,
   the verdict, ILINK32's own errors, bytes that differ inside swapped files, the first moved file, every step in the data shift,
   a suggested next command), then `traps.md` in this folder for the section the report points at. With several new lines,
   `.venv/bin/python -I scripts/swap_bisect.py --auto` finds the one that breaks the relink (about 15 s per try, no compile), then
   `relink_triage.py --dir work/m4/bisect`.
   After a passing relink, `.venv/bin/python -I scripts/reloc_pages.py`: every page fully inside recon files must keep retail's `.reloc`
   order; one that differs means the file's fixup targets differ from the 1999 object even though its bytes match.
   A parked line needs the file's real first address (from `port_file.py NAME --all`), never a typed guess.
6. Record every retail 1.000 difference (against Tribes) (what retail shows, what you inferred, the address) in `docs/PROGRESS_LOG.md`, as a row of
   `tables/differences_1999.csv` (then `.venv/bin/python -I scripts/diff_1004.py` fills `in_1004`; descriptions only, no source text; a guessed name is marked as a guess) and in a comment in
   the recon file; a new compiler pattern in `docs/BORLAND_QUIRKS.md`. Then `python3 -I scripts/status_update.py` (figures
   block of STATUS) and the `handoff` skill's step 6 (commit both repos).

## A batch of files
1. Candidates: `.venv/bin/python -I scripts/compile_coverage.py --all` (which Tribes files compile; objects in `work/cov/all`),
   `.venv/bin/python -I scripts/tu_report.py work/cov/all > work/tuall.log` (both are regenerated: `work/` is not copied between machines), then `.venv/bin/python -I scripts/find_ready.py work/tuall.log [--apply]` (files whose every function is EXACT/CALLS and whose code and
   data occur whole; `--apply` appends their swaps lines).
   A file shown as `PART ... _DATA xN` with N in the thousands has a `_DATA` of zeros: give it a swaps line **without** a `_DATA`
   address and run `--prep-only`; the delinker prints `_DATA placed from its fixups at ...` (B1, 2026-11-18: 8 files). `_DATA x6`/`x8`
   or `NO` with a short `.sae`/`.dtb`/`.bay` string is the unreferenced-`_DATA` case (quirk O3): the delinker leaves that segment out;
   give the file's own vtable as the data address (traps.md). `_DATA NO` on a file with real data: compare it with retail at the base
   its code fixups imply; two bases 4 apart mean a global the 1999 file does not have (simTerrain, `gRenderSimTerrain`).
2. Keep the working list in `tools/swaps_batch_wip.txt`; `cp` it to `tools/swaps.txt` to test. **Never commit `tools/swaps.txt` unless
   `--full` passes with it**; otherwise `git checkout tools/swaps.txt` before committing.
3. `.venv/bin/python -I scripts/delink_retail.py --swaps work/m4/all.swaps --prep-only` (seconds) before a relink, `tools/check_state --m4`,
   then `relink_triage.py`. Each step in its section 4 is one cause; fix it or park the file it names:
   `# parked (REASON): <line>`. A parked line always states the reason. `scripts/batch_swap.py` automates parking for the simple
   cases but stops when a committed file grows.
4. When `--m4` passes: `--full`, `scripts/swap_coverage.py`, a PROGRESS_LOG entry, commit both repos.

## Rules
- Never call anything "recovered source"; `tribes/` is never pushed, `recon/` is public as branch `recon` (no listing of retail code in it); never run `work/bin/*.codeonly.exe`.
- Don't edit `recon/include/` or `scripts/delink_retail.py` while check_state runs (a hook blocks it).
- Communals (inline/template functions) are not in tu_report; the swap relink checks them.

**Partial files** (`docs/HARNESS.md`, section "Partial files"): when only some functions of a file match, swap the matching contiguous run as
`<file>_pN.cpp` with its own `_TEXT` address; the rest stays delinked. Cut at function starts.

**Names from reconstruction:** when a matched function's name is established (or guessed) by the work, add a row to
`tables/function_names_recon.csv` (`addr, name, confidence, evidence`) and run `python3 -I scripts/apply_recon_names.py`; a
regenerated `function_names_retail.csv` keeps them.
