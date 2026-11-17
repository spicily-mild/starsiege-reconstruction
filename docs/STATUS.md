# Status (keep this short; update at the end of every task)

- **Milestone:** M0 (toolchain) exit test met; M1/M2 next. Plan: `MATCHING_BUILD_PLAN.md`.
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
- **Split map stage A (2026-11-16):** `tables/split_map.csv`, `tables/link_order.txt`, `docs/SPLIT_MAP.md`. `.text` is 100%
  covered without overlap; libraries identified (c0w32.obj, CW32MT.LIB block 0x6a6684-0x6b301c, IMPORT32 thunks); engine/game
  anchored ranges = 23.8% of bytes, the rest (76%) are gaps, mostly Starsiege-only game code. Exit test not yet met.
- **Next step:** split the gaps (class groupings, string clusters, class timeline), then data sections (`SPLIT_MAP.md` "Next").
  Also pending: sync `function_names_master.csv` dtor names; pair the 846 unpaired verified names.
- **Older open problems** (analysis, not matching): `HANDOFF.md` §6.
