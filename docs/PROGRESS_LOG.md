# Progress log (matching-build track)

Chronological record moved out of `STATUS.md` on 2026-11-17 (it keeps only the current state). Newest entries last. Each entry names the script or doc
with the details; `HANDOFF_MATCHING.md` is the curated summary.

- **Milestone:** M0 met; M1 partly (stage A+B); M2 core proven (giant-object relink). Plan: `MATCHING_BUILD_PLAN.md`.
- **Target:** retail 1.000 (`data/builds/Starsiege_1000_retail.exe`, sha256 `42569d34…`).
- **Last result (2026-11-16):** project moved from claude.ai to this repo; IDA v3 names applied on the
  Windows PC; plan updated with f3decomp methods.
- **Setup (2026-11-16):** BC5.02 (bcc32 5.2, tlink32 2.0.68) installed in `~/.wine-bc5/drive_c/BC5` (copied from the ISO's `BC5/`; CFGs repointed D:→C:); compile+link+run of a hello-world works. `tools/check_target` verifies exe hash, tribes commit and bcc32.
- **Calibration (2026-11-16):** `scripts/calibrate.py` (writes `work/cal/`). Tribes makefile flags give
  94/172 exact vs retail, best of 16 sets; M0 exit test met. Details and caveats: `docs/TOOLCHAIN.md`.
- **Near misses studied (2026-11-16):** `docs/TOOLCHAIN.md` "Near-miss study". 117/172 match counting
  intra-TU call targets; no sign of a wrong flag set. Found: ctor/dtor mislabels in `verified_matches.csv`
  (2nd address of a duplicated ctor name is likely the dtor), `m_qsort` register convention in retail.
- **Ctor/dtor names:** 18 rows of `verified_matches.csv` renamed `X::~X` (`scripts/fix_dtor_names.py`,
  `tables/ctor_dtor_renames.csv`); base now 96 exact / 119 with call targets. `function_names_master.csv` not yet synced.
- **Retail-native analysis started (2026-11-16):** `work/out1000/` (analyze_binary + extract_rtti on the retail
  exe: 13,376 functions, 926 classes with vtables). `scripts/carry_names_retail.py` -> `tables/function_names_retail.csv`
  (4,329 carried names). Calibration with retail extents: base 135/199 exact (157 with call targets).
- **Retail passes done (2026-11-16):** `sh scripts/run_retail_passes.sh` runs the full naming pipeline on the retail exe
  (`work/out1000/`). 1.004 is a superset of retail: `SimGui::Control` gained 2 virtuals (145 subclasses shift), 22 classes grew,
  31 classes are 1.004-only (`tables/class_diff_retail_1004.csv`). Details: `docs/TOOLCHAIN.md`.
- **Split map stages A+B (2026-11-16):** `tables/split_map.csv` (1,675 ranges), `tables/link_order.txt`, `docs/SPLIT_MAP.md`
  (`split_text.py`, `split_gaps.py`, `split_gaps.py --eval`). `.text` 100% covered, no overlap; unknown 9.6%. Evidence tiers:
  anchored 21.9%, class-run 38.8%, class-merged 27.9%, libs 1.9%. Class-based ranges scored on anchored files: 94% pure,
  86% of file switches on a cut, 13% of files split (1.35 segments/file). They are class groupings, not file boundaries.
  Exit test (every range labelled with a TU or library) NOT met in the strict sense.
- **Data split stage A (2026-11-16):** `scripts/split_data.py` -> `tables/split_map_data.csv`: 416 per-file data cores = 61.2% of the
  initialised `.data` (zones 36.3%); layout model checked against compiled objects (7 of 8 within 30%). BSS, `.rdata`, vtables, RTL data open.
- **Harness M3 first version (2026-11-16):** `tools/ssdiff diff|status`, `tables/match_status.csv` (13,376 functions), `docs/HARNESS.md`.
  Headline now: 188 of 2,774,280 reconstructable bytes matching (0.007%, baseline Tribes `stringTable.cpp`); no recon code yet.
  Master table dtor names synced (`fix_dtor_names.py --sync-master`).
- **Linker identified (2026-11-16):** it is **ILINK32** (`tools/ilink32`), not TLINK32; the retail section names, `.idata` flags
  and TLS directory size match only ILINK32 (`TOOLCHAIN.md`). Timestamp is the only non-deterministic byte. `docs/DELINK.md` has
  the measured facts (310 imports/11 DLLs, 8 exports, 73,822 relocs) and the staged plan; no delinker yet.
- **Delink stage 1 passed (2026-11-16):** `scripts/omf.py` (OMF reader/writer, re-encodes bcc32's records byte for byte) and
  `scripts/omf_smoketest.py` (hand-written objects, incl. a 128 KB segment in the 32-bit forms, link with ILINK32 and check the PE:
  13 checks pass). Startup `_INIT_`/`_EXIT_` tables sit at the start of `.data` (`DELINK.md`).
- **TASM32 5.2 installed (2026-11-16, from the owner's MSI):** `tools/tasm32`; 38 Tribes `.asm` files assemble; **26 segments (52,552 B) are
  byte-identical to retail**, incl. whole modules `m_matf`, `rn_persp` (code+data), `p_rastdc`, `b_blit`, `ts_fast`. 22 code ranges
  (34,665 B = 1.25% of `.text`) are now `exact` rows in `split_map.csv`; `match_status.csv` marks 50 more functions matching (54 total,
  13,992 B by function; 34,665 B by whole module). First real byte matches of the project. `docs/TOOLCHAIN.md` "Assembler".
- **Delink stage 2 PASSED (2026-11-16):** `scripts/delink.py` delinks one TU (code, data, BSS, startup entry) out of a linked exe; relinked with the other
  object and the libs it equals the original except 77 bytes ILINK32 leaves uninitialised (mask = 130 bytes, 0.22%; control-verified).
  `.venv/bin/python scripts/delink_test/run_stage2.py`. Findings (`DELINK.md`): type descriptors live in `.text` after the TU's code, `.reloc`
  order = fixup order, export dir stores the output name, import-table junk bytes. ILINK32 needs a response file.
- **M2 core PROVEN (2026-11-17): retail relinks from a delinked game object + the original libraries.** `.venv/bin/python scripts/delink_retail.py`
  builds one 3.56 MB object (game code/data/BSS, synthesised startup segments, game publics incl. its own `_malloc` family, communals), links it with
  `c0w32.obj` + `import32.lib cw32mt.lib` + a rebuilt `.res` as `xrBStarsiege.exe`: same size as retail, 0 bytes different outside the documented uninitialised set
  (540 bytes, 0.016%) and `.reloc` (identical 73,434 entries, different order = object processing order). Details and the 8 problems solved: `docs/DELINK.md` stage 3.
  New: `scripts/libsyms.py` (library module placement, symbols, communals), `scripts/rsrc_to_res.py`, `scripts/delink_retail.py`.
- **Next step:** stage 4: split the giant object into per-TU objects (the `.reloc` order gives the objects' processing order = file boundaries) so TUs can be swapped; the
  strict "runs" check needs a retail install (ask the owner). Also: ssdiff on assembly/Tribes TUs against the split; compile coverage; finish data split; 846 unpaired names.
- **Older open problems** (analysis, not matching): `HANDOFF.md` §6.
