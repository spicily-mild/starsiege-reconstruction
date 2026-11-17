# Status (keep this short; update at the end of every task)

- **Milestone:** M0 (toolchain), not started. Plan: `MATCHING_BUILD_PLAN.md`.
- **Target:** retail 1.000 (`data/builds/Starsiege_1000_retail.exe`, sha256 `42569d34…`).
- **Last result (2026-11-16):** project moved from claude.ai to this repo; IDA v3 names applied on the
  Windows PC; plan updated with f3decomp methods.
- **Waiting on:** Borland C++ 5.02 installed under Wine (`tools/bcc32` prints its banner).
- **Next step:** read the Tribes makefiles for compiler flags; write `tools/calibrate.py` (compile a
  list of verified Tribes functions with a flag set, diff against retail with relocations masked,
  print one table); then sweep flag sets.
- **Older open problems** (analysis, not matching): `HANDOFF.md` §6.
