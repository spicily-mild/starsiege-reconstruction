# Matching-build track: handoff (2026-11-17)

Read after `CLAUDE.md` and `STATUS.md`. This is the curated summary of the work recorded step by step in `PROGRESS_LOG.md`.
Older analysis material (names, formats, recordings, AI) is in `HANDOFF.md`; it still applies but describes the previous Windows/claude.ai workflow.

## 1. Where we are
The goal is C++ that compiles with the original toolchain to a byte-identical retail 1.000 exe. In one sentence: **the toolchain is identified and verified, and the retail exe
relinks from a delinked game object plus the original libraries; what is missing is the split into per-file objects and then the reconstruction itself.**
| milestone | state |
|---|---|
| M0 toolchain | **met**: BC5.02 flags, TASM 5.2, ILINK32 identified; 135/199 Tribes functions compile to identical bytes; 26 TASM segments identical |
| M1 split map | partly: `.text` 100% covered, but only 23.8% is evidence-backed (anchored files 21.9%, libs 1.9%); the rest are class groupings (`SPLIT_MAP.md`) |
| M2 shim rebuild | **core proven** (giant object). Per-file objects (stage 4) not done. "It runs" not checked (needs a retail install and the owner's go-ahead) |
| M3 harness | first version: `tools/ssdiff`, `tables/match_status.csv`. No auto-fixer, no work queue, no integration build |
| M4+ | not started. `recon/` is empty. Nothing has been reconstructed yet |

## 2. Environment (all verified working)
- Repo `~/claude/transfer/linux_kit/starsiege` (git; nothing is pushed; `recon/` and `tribes/` must never go to a public remote). `data/`, `work/`, `tribes/`, `recon/` are git-ignored.
- **Wine prefix `~/.wine-bc5`**: Borland C++ 5.02 in `C:\BC5` (CFGs point at `C:\BC5`), TASM32 5.2 in `C:\TASM` (extracted from the owner's third-party MSI; the installer was never run).
- **`.venv`** (`.venv/bin/python`) has `capstone` and `pefile`; the delink scripts need it. Everything else is stdlib (`python3 -I` for scripts that read game data).
- **Verify everything:** `tools/check_state` (30 s) or `tools/check_state --full` (adds the retail relink, about 1 minute). Must print `ALL CHECKS PASSED`.
| tool | use | trap |
|---|---|---|
| `tools/bcc32` | compile (`-c`) | give it Tribes flags (`scripts/calibrate.py` `SETS['base']`); shim `-Dpowf(a,b)=((float)pow(a,b))` |
| `tools/ilink32` | link | **use a response file** (`@x.rsp`, one item per line, as `BORLAND.MAK`): on the command line the object after `c0w32.obj+` is silently dropped |
| `tools/tasm32` | assemble | `/` starts a switch, so use backslash paths; **crashes with more than ~13 `/i`**; `Core/inc/types.inc` needs a 1-line shim (`EXTERNDEF` is a keyword in 5.2) |
| `tools/ssdiff` | per-function byte diff vs retail, `match_status.csv` | addresses in `verified_matches.csv` are **1.004** addresses; ssdiff translates to retail through `crossbuild_1004_1000.csv` |
| `tools/check_target`, `tools/check_state` | environment / state checks | |

## 3. What exists
**Scripts (repo `scripts/`)**
- Toolchain: `calibrate.py` (compile Tribes TUs under 16 flag sets, diff vs retail, OMF parser), `near_miss.py`, `calibrate_asm.py` + `apply_asm_ranges.py` (assemble Tribes `.asm`, find in retail, carve `exact` ranges), `fix_dtor_names.py`.
- Retail analysis: `run_retail_passes.sh` (naming pipeline on the retail exe into `work/out1000/`), `carry_names_retail.py`, `make_retail_function_list.py`, `class_diff_retail.py`, `retail_recon.py`.
- Split map: `split_text.py` (stage A: libs + anchored files), `split_gaps.py` (stage B: class runs, `--eval`), `split_data.py` (data cores), `scan_lib.py`.
- Delink: `omf.py` (OMF reader/writer, byte-faithful for bcc32's records), `omf_smoketest.py`, `delink.py` (one TU out of a PE), `libsyms.py` (BC5 library modules placed in an exe, symbols, communals), `delink_retail.py` (the giant-object relink), `rsrc_to_res.py`, `delink_test/` (two-file test program with known ground truth).
**Tables (`tables/`)**: `function_names_retail.csv` (13,376 retail functions, 4,329 carried names), `split_map.csv` / `link_order.txt` (code), `split_map_data.csv`, `match_status.csv`, `asm_scan_retail.csv`, `rtl_scan_retail.csv`, `class_diff_retail_1004.csv`, `ctor_dtor_renames.csv`.
**Docs**: `TOOLCHAIN.md` (flags, linker, assembler, uninitialised bytes), `SPLIT_MAP.md`, `DELINK.md` (design + every stage's result + all traps), `HARNESS.md`, `MATCHING_BUILD_PLAN.md` (the plan; §2 and §3 have been corrected where the experiments disagreed).

## 4. Verified facts (do not re-derive)
**Toolchain**
- Compiler flags (Tribes `BORLAND.MAK`, without `-v`): `-5 -O2 -a4 -f- -ff -k- -x- -pr -Jg -V -P -tWE -DBORLAND -DSTRICT -DEXPORT= -DWIN32`. `-pr` is essential (0 matches without), `-v` makes it worse.
- Linker: **ILINK32** `-c -w-dup -V4.0 -s -m -v -Tpe -aa c0w32.obj+ <objs>, <exe>, <map>, import32.lib cw32mt.lib, <def>, <res>`. Retail used the **static multithreaded RTL `CW32MT.LIB`** (186+ modules byte-exact) and was linked as **`xrBStarsiege.exe`** (the export directory stores the output name).
- Assembler TASM 5.2: 26 Tribes `.asm` segments (52,552 B) are byte-identical to retail (whole modules `m_matf`, `rn_persp` code+data, `p_rastdc`, `b_blit`, `ts_fast`, ...); 12 other `.asm` files are not in retail at all; `rn_filln.asm` matches 48% (changed).
- **ILINK32 leaves some bytes uninitialised** (leaked memory): PE timestamp, section-header pointer fields (12 B each), import-descriptor timestamp/forwarder and name pad bytes, resource-directory timestamps, thunk padding, 8 bytes after the startup tables, `LEDATA` gaps in library modules. 540 bytes in the whole exe. A relink is "identical" outside that set (`delink.PE.uninitialised_fields`, `delink_retail.py` verdict).
**Retail exe layout** (VAs): c0w32 startup code 0x401000-0x401108; **game code 0x401108-0x6a6684** (ends with the last file's type descriptors); RTL 0x6a6684-0x6b301c; import thunks 0x6b301c-0x6b376a (310, linker-generated). `.data` 0x6b4000: startup table (316 records, INIT group then EXIT group, game then RTL entries in each; **the linker adds 2 to exit priorities**: object 32, exe 34) to 0x6b4768, c0ntw data 0x6b4770, **game data 0x6b47e4-0x71abfc**, RTL data to 0x71d394; **game BSS 0x71d394-0x845f5c** (BSS starts right after the last initialised data, inside the file-backed zero padding), RTL BSS, c0w32 BSS last. 310 imports / 11 DLLs, 8 exports (3 game: `_m_Point3F_len/lenf/normalizef` from `m_matf.asm`), 31 resources, 73,434 relocations.
**Borland link mechanics** (details in `DELINK.md`): objects are placed in link order, each segment contribution dword-aligned; within an object `_DATA` = variables then string pool; **type descriptors (`__tpdsc__`) are in the code segment after a file's functions, vtables in data after `_DATA`** (both are communals that the first defining object keeps); import thunks are generated by the linker from `IMPORT32.LIB` definitions (internal names); the game **defines its own `_malloc/_free/_calloc/_realloc/operator new[]/delete/delete[]`** and `WinMain`, which library modules reference; `.reloc` lists, per page, the fixups **in processing order** (objects as they were processed, library modules when pulled).
**Tribes vs Starsiege**: the Tribes source is right for many TUs but not all (`~Dictionary`, `~DataChunker` bodies differ; `StringTable::resize` is 149 B in retail vs 180 B compiled; `m_qsort` is register-convention in retail; `SimGui::Control` gained 2 virtuals in 1.004). 1.004 is a superset of retail (31 classes only in 1.004).

## 5. Reproduce the main results
```
tools/check_state --full                      # everything below in one go
.venv/bin/python scripts/calibrate.py         # 16 flag sets; base: 135 exact / 199 (157 with call targets)
python3 -I scripts/calibrate_asm.py           # 26 asm segments identical to retail
.venv/bin/python scripts/delink_test/run_stage2.py   # PASS: delinked TU relinks identically (after sh scripts/delink_test/build.sh)
.venv/bin/python scripts/delink_retail.py     # VERDICT: size equal; 0 bytes outside mask and .reloc; same 73,434 relocation entries
```

## 6. Next: stage 4, per-file objects (the plan)
**Why:** only separate objects let a file be swapped for compiled code (M4) and make the split map verifiable.
**The oracle:** any partition of the game range into objects relinks to the same *bytes* (the layout is unchanged), so byte identity alone cannot validate boundaries. What does change with the
partition is (a) the **order of `.reloc` entries within pages**, (b) the startup-table order, (c) communal placement/alignment padding. Retail's `.reloc` order is the target:
it is the concatenation, per page, of each object's fixups in processing order. **Step 1: read object runs out of `.reloc`** (entries inside library ranges are the library modules; the rest group by object;
write a script that prints, per page, the sequence of address runs and compare with `split_map.csv`). That alone may give true file boundaries and link order for much of the code.
**Step 2: per-file delink.** Generalise `delink_retail.py`: one `delink.delink_tu` call per file with its `_TEXT` range (from the best split-map tier), its `_DATA` range (`split_map_data.csv`; vtables and
communals belong to the first file that defines them), its BSS slice (no bytes in the exe: partition the game BSS by first references in link order), and synthetic `_INIT_`/`_EXIT_` segments holding only the entries
whose function lies in that file (entries order = link order). Cross-file references need names: use `sub_<addr>` / `data_<addr>` (or master-table names), and give every address that another file references a public symbol;
**symbols that library modules reference must keep their real names** (`WinMain`, `_malloc` family, the communals). Type descriptors inside a file's code range need `Seg.nodis`; the sweep only fixes up
calls to *known* symbols, so it never invents a reference. Reuse `libsyms.py` unchanged for the library side. **Step 3: relink** all files in the derived link order with `c0w32.obj` and the libs and compare with the same
verdict as `delink_retail.py`; success now includes **same `.reloc` order**. **Step 4: iterate by bisection**: start with the giant object cut in two at a boundary taken from step 1, relink, check; subdivide.
Failures usually show up as a changed `.reloc`/startup-table order or a shifted communal, not as byte differences. Output: a verified tier in `split_map.csv` (boundaries confirmed by the `.reloc` order).
**Definition of done for stage 4:** the full relink is identical to retail outside the 540-byte mask **including `.reloc` order**, built from per-file objects; the script is rerunnable (`tools/check_state --full`).
**Then M4 (first swap):** replace the delinked object of one exact file (`m_matf.asm`: 1,333 B, no relocations, 3 exports) by the TASM-assembled object (`work/asm/m_matf.obj`, uses `_m_Point3F_*` names) and show the exe is still identical; then a small C++ TU compiled by `bcc32`
(candidates: Tribes-identical files from `calibrate.py` with many exact functions, e.g. `Core/code/stringTable.cpp` is NOT one: use files whose functions are all `EXACT`).

## 7. Other open work (independent of stage 4)
- M3: auto-fixer for mechanical compile errors, size-sorted work queue, brief generator, integration build; per-TU flag sets; distance/slot verdicts in ssdiff.
- Compile coverage: only 12 of the 72 most-populated Tribes files compile with BC5.02 (generated `*.strings.h` live under `tribes/.../data`, DirectX headers under `tribes/darkstar/DirectX/inc`; add include paths, shim missing Win32 symbols).
- Split map: the 76% that was class-based (about 2x over-split) should be replaced by `.reloc`-order boundaries; finish data sections (BSS, `.rdata`); name TUs.
- Naming: 846 verified 1.004 names have no crossbuild pair; 3 communals (`@$xt$p8typeinfo`, `@$xt$10Bad_typeid`, `@$xt$8Bad_cast`) have no game copy found (harmless so far); 6 library segments are still ambiguous (e.g. `cvtentry.ASM`/`cvtentyw.ASM`).
- Reconstruction (M5-M7): `recon/` private repo, headers from RTTI sizes (`class_diff_retail_1004.csv`: use RETAIL layouts), Starsiege-only code (about 43% of `.text`) has no source.
- Not yet done: running the relinked exe (needs retail install under `data/`, owner's permission).

## 8. Traps already hit (each cost time)
1. ILINK32 on the command line drops the object after `c0w32.obj+`: always a response file. The relinked exe's export name must equal the output file name.
2. `verified_matches.csv` / Ghidra export / names are **1.004** addresses; the calibration prints retail addresses. Only 7,117 functions are paired (`crossbuild_1004_1000.csv`).
3. `re.finditer` returns non-overlapping matches: in zero-filled regions it hides true hits. Use a lookahead `(?=pattern)`.
4. capstone `disasm` stops at the first undecodable byte (skip one byte and continue). Disassembly of data as code is harmless if you only fix up calls to known symbols.
5. Short library segments match game code by chance: accept a library module only if its code is in the library block. Ambiguous modules: disambiguate with external addresses, free space, reference counts.
6. `ILINK32` output has uninitialised bytes (mask) and processes fixups in object order (`.reloc` order): compare with the mask, not byte for byte; a control relink of the original objects is the way to learn what is noise.
7. TASM crashes with many `/i`; `types.inc` needs its shim; `rm -rf` with a relative glob after `cd` is blocked by the safety check (use absolute paths, or just don't delete).
8. CSV writers: keep `lineterminator='\n'` (the tables are LF); `verified_matches.csv` is generated by `verify_matches.py`, so hand edits are overwritten on a rebuild; `fix_dtor_names.py` keeps its rename log if re-run with nothing to do.
9. Never run `work/bin/*.codeonly.exe`. Running a relinked game exe needs the owner's go-ahead. Everything derived from Tribes stays out of anything that could be published.

## 9. Pending owner decisions
Run the relinked exe under Wine (needs retail install files)? Edit `verified_matches.csv` further? Commit/push policy (nothing pushed). Start the private `recon/` repo?
