# Status (keep this short; update at the end of every task)

- **Milestone:** M0 (toolchain), not started. Plan: `MATCHING_BUILD_PLAN.md`.
- **Target:** retail 1.000 (`data/builds/Starsiege_1000_retail.exe`, sha256 `42569d34…`).
- **Last result (2026-11-16):** project moved from claude.ai to this repo; IDA v3 names applied on the
  Windows PC; plan updated with f3decomp methods.
- **Setup (2026-11-16):** BC5.02 (bcc32 5.2, tlink32 2.0.68) installed in `~/.wine-bc5/drive_c/BC5` (copied from the ISO's `BC5/`; CFGs repointed D:→C:); compile+link+run of a hello-world works. `tools/check_target` verifies exe hash, tribes commit and bcc32.
- **Waiting on:** nothing.
- **Next step:** read the Tribes makefiles for compiler flags; write `tools/calibrate.py` (compile a
  list of verified Tribes functions with a flag set, diff against retail with relocations masked,
  print one table); then sweep flag sets.
- **Older open problems** (analysis, not matching): `HANDOFF.md` §6.
