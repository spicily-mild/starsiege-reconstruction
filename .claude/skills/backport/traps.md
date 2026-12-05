# Back-port traps (read when a relink fails or a file will not place)

Full history with dates and addresses: `docs/HANDOFF_MATCHING.md` §8. Start with `python3 -I scripts/relink_triage.py`; the
sections below are ordered the way its report is.

## Placement check fails (`PREP: N of M swaps fail`)
- `SWAP FAILED ... externals resolve to no or several retail addresses`: the `_TEXT`/`_DATA` address in `tools/swaps.txt` is wrong, or the
  object is not the file retail has there. Re-run `port_file.py NAME` for the swaps line.
- `... overlaps or precedes ...`: two swaps claim the same bytes; one placement is wrong (often an ambiguous `_DATA xN`).
- `keeps communal X, which Y (earlier in link order) defines too`: informational since 2026-11-18; the delinker drops X from Y
  (`scripts/omf_communal.py`). Trap 18.
- A `_DATA` address that is not dword-aligned, or whose bytes are a short string every file has (`.sae`, `.dtb`), is a hit inside
  another file's data: see "Unreferenced `_DATA`" below.
- `SWAP FAILED ... shared-string _DATA (BORLAND_QUIRKS O3)` (placement pass, since D3): the same case, caught before the relink. Park the file.

## Verdict `ILINK32 DROPPED gNN.obj` (trap 17)
The swap isolated a delinked block that nothing references (dead code or data), and ILINK32 leaves such objects out silently;
everything after it moves. **Solved 2026-11-21 (delink1):** `delink.py` gives every delinked part one self-relative keep reference
to each object after it (on 4 free bytes, bytes unchanged, no .reloc entry; `SS_NO_KEEPREFS=1` turns it off), so the chain from g00
keeps every object. If the verdict still appears, report it to the toolchain owner instead of parking.
**Segment form (2026-11-26):** the verdict can name one segment, `gNN.obj _TEXT (anc_ADDR)`: the object was kept for its data and lost
its unreferenced code (g00 before netStats_p1, 272 B of inline helpers nothing calls; fixed by a reference into g00). Before the guard
the sign was: every swap from the first on linked low by exactly the size of the delinked piece before it, `anc_ADDR` not in `x.map`.
A run report that says "gNN holds no text" means this, not a delinker cut: check `objdis.py work/<run>/relink/gNN.obj` and the map first.

## Nothing moved, but N bytes differ outside `.reloc` (triage section 2 lists them per file)
The file is at its address and a few bytes inside it differ: a constant or a fixup target, not layout.
- A dword that is a **class size** (in a type descriptor `@$xt$...`, just before the class name; or `push SIZE` before `operator new`):
  a class layout is not the 1999 one. The file can match function by function and still fail here, because descriptors are
  communals the function report does not cover (simGuiPersTags: `SimGui::MatrixCtrl` 620 in retail, 652 compiled; it waits on the
  1999 `SimGui::ScrollCtrl` layout). Park it with the class and both sizes.
- Otherwise read the instruction at that address in retail (`xref.py`, `funcdiff.py`): an external that resolved to another copy
  of an identical communal (trap 13) or a wrong data base.

- **Three bytes after a partial file's `_DATA` differ (2026-11-19).** A partial object whose `_DATA` is shorter than a dword (one
  `bool`) leaves linker padding after it, while retail has the 1999 compiler's zero padding before the next global of the same
  file. Not fixable without inventing a variable: keep such a function `functional` until the file is whole (`PlayerManager_wpmd.cpp`).

## Code moved (triage section 3)
- The file just before the first moved one **grew**: it lays out communals (inline/template functions) that retail has elsewhere.
  `.venv/bin/python -I scripts/find_pins.py OBJ` prints `tools/communal_pins.txt` lines for them. The linker lays a communal out with the
  FIRST object in link order that defines it (trap 18).
  Since 2026-11-20 a pin also works when retail's copy lies LATER in link order: `delink_retail.py` drops every pinned name from the
  swapped objects that define it but do not keep it in their own range. `find_pins.py` suggests the FIRST byte match, which may be
  the wrong copy: identical template functions (Vector<T> dtors of 4-byte T) have one retail copy per T, so pin the address
  retail's callers of THIS object really call (`xref.py`), and never pin a name that other swapped files use with another copy
  (a `Vector<unsigned int>` pin rebound six Tribes files). Two retail copies of one shape = two element types in 1999.
- The file is **short**: a function was cut off. UNPLACED is not "absent from retail": `work/out1000/functions.csv` merges short
  functions into a neighbour or its constant pool (a 1-byte empty function, a 7-byte one after a float constant). Read tu_report's
  `hint:` lines and the trailing bytes in `funcdiff` before deleting anything (ts_camera: all 6 "missing" functions were there). Trap 15.
- Communals with identical bytes (e.g. `Vector<T>::~Vector` for different T) can be swapped by the byte search; the delinker picks the
  one nearest in the object's own communal order (trap 13).

## Data moved (triage section 4: steps in the anchor shift)
A step of -N at an anchor: N bytes too few were laid out in the span before it; the swapped files in the span are named.
- **A vtable or descriptor located by its bytes** (it is zero outside its fixups) can match zero bytes or the start of another class's
  vtable. Since 2026-11-18 the delinker requires retail to relocate exactly the communal's fixup dwords and the fixup targets to agree
  with what other swaps' fixups establish (`KNOWN`). If a new case appears, compare the swap's data range in `work/m4/prep.log` with
  the file's own `_DATA` length: a range longer than `_DATA` plus the vtables its own code references is suspect.
- **Unreferenced `_DATA` (O3, the "shared-string" case)**: an object whose `_DATA` nothing references (no fixup from its code or communals, no public; `.venv/bin/python -I scripts/obj_data.py --literal-only work/m4/NAME.obj`) has no `_DATA` in retail. The delinker leaves that segment out by itself (`O3:` line in `work/m4/prep.log`). Its swaps line gives **the address of the file's own vtable** as the data address (a zero-length `_DATA`; the vtable and what follows are kept), never a matching string nearby (that belongs to a neighbour). With no data address the vtable stays in a delinked piece: the link then fails with `Unresolved external ...getClass()` or trap 17. A file with no vtable of its own (simGuiTestCtrl, grdHeight) needs no data address; if the placement pass then asks for one, give the next file's data address (BWEditNet). A file with no `_DATA` at all (not even an O3 literal) whose vtable is its only data and runs up to the next file's data: the own vtable as data address leaves a 0-byte delinked object that ILINK32 drops (trap 17); give the next file's data address (BayesChance, 0x71a0f0). `port_file.py NAME` prints the right swaps line for these. A neighbour parked as "its `_DATA` overlaps the previous file's" was usually hit by a wrongly placed O3 file: run `port_file.py` on it again (redbook, grdHRLM, simInteriorGrouping came in that way).
- **Vtable after another part's literals** (partial files): retail keeps a file's vtable block (RTTI pointer, two zero dwords, vtable)
  after ALL its literals. If the part with the constructor ends before another part's literals, its `@Class@3` is dropped and the link
  fails with `Unresolved external 'Class::'`: pin the block's start in `tools/communal_pins.txt` (FearDynamicDataPlugin, `@DynamicDataPlugin@3
  6e82e0`; DELINK.md "O3b trailing cut and a vtable pin").
- `_DATA` must occur whole in retail: differences are usually `__FILE__` (compile from the library folder; `recon_build.py` does),
  unused globals, or strings.

## BSS moved
BSS anchors all shift together when uninitialised data before the first anchor changes size. Look for the first swapped file with
a `bss [...)` range in `work/m4/all.log` and compare its `_BSS` length with retail's range.

- **Stub classes behind `dynamic_cast` emit type descriptors.** A stub (`class HercDefinition : public VehicleDefinition {}`) gives
  the object communal `@$xt$...` descriptors and implicit destructors that retail keeps in another file; the relink then grows or
  differs. Pin the descriptors to retail's addresses in `tools/communal_pins.txt` (address from `tables/rtti_classes_retail.csv`, column tpid).

## Compiler behaviour that looks like a bug in the port
- Borland reloads a reference/pointer local before every use. A temp that is stored but whose target is then written directly
  through `this` matched as `T &r = (T &)member; (T &)member = v;` (ts_camera getTOS). `try_variants.py` finds such spellings.
- Borland compiles code after a `return` (no dead-code removal): Tribes code made unreachable later still shows up as extra bytes.
- A Tribes original that needs a 1999 header change stops compiling against `recon/include`; the `recon/` copy is what builds (trap 14).
- New patterns go into `docs/BORLAND_QUIRKS.md`.

## Tooling traps
- **`port_file.py` verdict `DIFF ... length: candidate N B, retail M B` with M much larger** (e.g. 199 vs 3325): the retail size runs
  to the next PLACED function. Check with `funcdiff.py OBJ SYM ADDR N` before working on it; it is usually identical.
- **`match_status.csv` sizes can merge functions.** "0x41fa10, 1964 B" was three functions (a ghidra/blockmap boundary); look for
  `ret` + padding in `retdis.py` output and `xref.py` callers of the gaps before treating a block as one function.
- **An UNPLACED function** (no retail address in port_file) cannot be scored by `try_variants.py`: use `scripts/funcdiff_variants.py`.
- `Error processing module G00.OBJ` from ILINK32 with no other message: a record of 32,768 bytes or more (quirk L8). The delinker now splits EXTDEF and PUBDEF; if it comes back, look for another long record (`omf.records`).
- A VERDICT test must match `, 0 of them outside .reloc` with the comma (plain `0 of them` also matches `124130 of them`).
- `tables/rtti_classes.csv`, the Ghidra export and `verified_matches.csv` use **1.004** addresses (reference builds only; retail 1.000 is the only target). Retail 1.000: `work/out1000/`,
  `tables/rtti_classes_retail.csv`, `tables/function_names_retail.csv`, `data/ghidra_export_retail`.
- Regex searches over bytes: use a lookahead `(?=...)`; capstone stops at an undecodable byte (skip one and continue).
- ILINK32: always a response file; keep object file names short (`g00.obj`); the export name must equal the output file name.
- While `tools/check_state` runs, a hook blocks edits to `recon/include/` and `scripts/delink_retail.py` (lock `work/.check_state.lock`).
  It also blocks any shell command that names those paths and looks like a write; wait, or use a command that does not name them.
- CSV writers keep `lineterminator='\n'`; `verified_matches.csv` is generated (hand edits are overwritten).
- The function report (`tu_report.py`, `port_file.py`) places a differing function by order or name: check virtuals with
  `scripts/vtable_check.py NAME` before reading a diff against the wrong retail function. Names in
  `tables/function_names_retail.csv` carried from 1.004 can be wrong (0x56e168 was called `updateBoundingBox`).
- `funcdiff.py` shows a large function as mostly different when only the frame differs: use `-s`, then `--slots`.
- A comment added above an assert changes its `__LINE__`: re-run `port_file.py` after editing comments in a file with asserts.
- **`cannot place _BSS from the fixups`**: the object's BSS (a global) is referenced only by other files. Find its retail address from a caller (Ghidra export: `FUN_x(&DAT_y)`) and add `_BSS=HEX` to the swaps line (itrmetrics, `ITRMetrics` 0x75d9c0).

- **1.004 addresses in old tables.** Most analysis tables (console_commands, script_callbacks, command_handlers, event_dispatch,
  definition_*, persist_classes, mission_classes, ted_commands, tag_refs, code_analysis_names, ctor_dtor_candidates,
  missing_functions, verified_matches, crossbuild addr_A) hold 1.004 addresses. Use `tables/<name>_retail.csv`, written by
  `scripts/retail_tables.py`: each address column has a `<col>_retail` column beside it (empty where it could not be mapped and
  checked). `function_names_retail.csv`, `match_status.csv`, `tu_report.csv` and `split_verified.csv` are retail.
- **WHOLE beats per-function verdicts.** If `port_file.py` prints `WHOLE NAME _TEXT addr`, the object's code occurs whole in
  retail even when some rows say DIFF/UNPLACED (a tiny unpadded function shifts the report's placement, e.g. simInputDevice
  getName). `--apply` refuses then; add the line by hand and let `check_state --full` decide.
- **Compile errors on names from newer SDKs are 1999 differences.** Tribes moved to later SDKs: `DI8DEVTYPE_*` (retail: DirectInput 5
  `DIDEVTYPE_*`, values 2/3/4), a `WM_POWERBROADCAST` case (absent in retail gwBase), `sqrtf`/`fmin` (BC5 has none: `sqrt`, file-local
  inlines), OpenGL 1.1 calls (BC5's gl.h is 1.0: open, gOGLTx). Look in retail for the value or the code before choosing the fix.
- **`tables/compile_coverage_all.csv` compiles the Tribes originals against the 1999 headers**, so its failures include files that
  are already swapped in as recon copies. Rank failures by unstarted retail bytes and skip swapped names before reading it as a to-do list.
- **The function table misses starts.** One row of `tables/match_status.csv` can be two functions (0x422578 = 0x422578 + 0x422680).
  `scripts/blockmap.py` prints `MORE STARTS?` for such rows (about 780 rows, 1,580 candidate starts in the game code).
- **Starsiege-only code: scripts first.** Grep the 1999 `.cs` scripts (`data/extract/pick_nov13/data1_files/scripts`, `multiplayer`)
  for a function's strings before reading its code: they name the feature (scoreboard columns, `player::onAdd`), and the Tribes
  sibling then gives member names. For functions without a retail name use `funcdiff.py OBJ SYM 0xADDR SIZE` (and
  `scripts/variant_sim.py` for variants): `port_file` and `try_variants` only say UNPLACED there.
- **Callers:** `scripts/xref.py 0xADDR` finds relative calls since the tenth session (before, a function's callers were never found).
- **Tables are written with `\n` line endings.** Python's csv module defaults to `\r\n`: pass `lineterminator='\n'`, or a
  20-row change shows as the whole file in git.

- **Case order from the jump table.** In `funcdiff`'s `jumptable N entries abc...` line each letter is the position of that case's
  code; Borland lays cases out in source order, so differing letters mean a case sits elsewhere in the 1999 source (simInputPlugin:
  `unbind` right after `bind`). A pre-increment inside a call (`f(3, ++argv, &e)`) and a separate `argv++;` differ in where the
  `add` lands relative to the pushed stack arguments.
- **A missing static the file defines** shows in the relink as `addefeca` (0xcafedead) at the users' fixups plus a BSS shift:
  e.g. `SimGame::isContainerRender` (used by simContainer and MissionEditor) had to be defined in simGame.cpp.

- `absolute references with no symbol: N` in `all.log` with `relocation entries: same set False`: references from delinked code into a
  swapped object's BSS (fixed 2026-11-19 in `prep_swap`: BSS publics added after placement). If it reappears, find the target with
  the `miss at` lines and check that the owning swapped object makes that address a public.
- Parts of one file: their `_DATA` must lie in the same order as their code. Borland puts a file's initialised data (array templates such
  as `char text[81] = ""`) before its literal pool, so a later function's template can precede an earlier one's literals; then the
  placement check fails with `data at X overlaps or precedes Y` (vehCustController p8c 0x6d9098 vs p4b 0x6d9250, 2026-11-23): keep one.
- **A twin stand-in under a guessed class** (52nd, SimGuiMatrixCtrl): `Unresolved external 'Base::f'` from a new file whose thunk or
  vtable names a base-class virtual: look up the retail address (`retdis.py` on the thunk's jump) in `tools/swaps.txt`. If a twin file
  (`recon/twins/int/`) holds it under a stand-in name, move the function into the real class's file and retire the twin line; a
  communal pin does not help (the name is not exported from a swapped range).
- **Garbage instructions after `ret` in a diff = a literal-pool constant (2026-12-02, aiManeuver p44/p45):** `adc dword ptr [0x21fb5444]` against
  retail's `sbb byte ptr [...]` was pi written as `3.14159265358979` (double 0x400921FB54442D11) where retail holds 0x400921FB54442D18: write `M_PI`
  from <math.h>. Decode such bytes as a double or float before trying spellings of the code.
- A header copy placed beside a variant in `work/X/code/` is not used (bcc32 runs in the parent of `code/` and does not search the source folder; recon/include wins): name it differently, include it as `"code/Name.h"`, keep the include guard (172nd, canFire grid).
